/***********************************************************************
*
* OmniInput — input claim arbitrator (M1, v0). Implementation of the
* decision table in ARBITRATOR-DESIGN.md §3. See btkinputarbitrator.h
* for the interface and CONSENSUS.md for the Q1–Q4 / T10 rulings.
*
***********************************************************************/

#include "btkinputarbitrator.h"

#include <algorithm>

namespace omniinput {
namespace {

// Stage A4 — scope containment (design §4). A token covers the event
// iff the host-supplied chain carries an entry at the token's own
// scope level whose surfaceId matches the token's exactly (no string
// prefixes), or the token is Global. A token narrower than the event
// surface finds no entry at its level and fails, as does a token for
// a sibling surface at the same level.
bool scopeCovers(const EventContext &event, const TokenInfo &token)
{
   if (token.scope == Scope::Global)
      return true;
   for (const SurfaceRef &ref : event.surfaceChain) {
      if (ref.level == token.scope)
         return ref.surfaceId == token.surfaceId;
   }
   return false;
}

// Stage A in binding order; returns the loss reason for the first
// failed rule, or std::nullopt when the claim is eligible.
std::optional<LossReason> eligibilityFailure(const EventContext &event, const Claim &claim)
{
   if (! claim.token.active)                                            // A1
      return LossReason::InactiveToken;
   if (! claim.owner.valid() || claim.token.ownerId != claim.owner.id)  // A2
      return LossReason::UnknownOwner;
   if (event.requiredCapability != NoCapability &&                     // A3
       ! claim.owner.hasCapability(event.requiredCapability))
      return LossReason::MissingCapability;
   if (! scopeCovers(event, claim.token))                               // A4
      return LossReason::ScopeMismatch;
   return std::nullopt;
}

// Stage B policy strength: broader exclusivity outranks narrower.
int policyStrength(ModalityPolicy policy)
{
   switch (policy) {
      case ModalityPolicy::SystemExclusive:      return 4;
      case ModalityPolicy::ApplicationExclusive: return 3;
      case ModalityPolicy::WindowExclusive:      return 2;
      case ModalityPolicy::OwnerExclusive:       return 1;
      case ModalityPolicy::Shared:               return 0;
   }
   return 0;
}

// The tournament order (design §3 Stage B/C): policy strength first,
// then the Stage C ranking ladder C1–C4, with id fallbacks so the
// order is total and the result deterministic for any input set.
bool ranksBefore(const Claim &a, const Claim &b)
{
   const int pa = policyStrength(a.token.modalityPolicy);
   const int pb = policyStrength(b.token.modalityPolicy);
   if (pa != pb) return pa > pb;
   if (a.token.priority != b.token.priority) return a.token.priority > b.token.priority;   // C1
   if (a.token.scope != b.token.scope) return a.token.scope < b.token.scope;               // C2: narrower first
   if (a.owner.priority != b.owner.priority) return a.owner.priority > b.owner.priority;   // C3
   if (a.owner.local != b.owner.local) return a.owner.local;                               // C4: local first
   if (a.token.id != b.token.id) return a.token.id < b.token.id;                           // C4: lexicographic tokenId
   if (a.owner.id != b.owner.id) return a.owner.id < b.owner.id;
   return a.token.surfaceId < b.token.surfaceId;
}

// The Stage C rule that separates a winner from the best other
// survivor (both already in tournament order, winner first).
WinReason separationRule(const Claim &winner, const Claim &rival)
{
   if (winner.token.priority != rival.token.priority) return WinReason::C1TokenPriority;
   if (winner.token.scope != rival.token.scope) return WinReason::C2ScopeNarrowness;
   if (winner.owner.priority != rival.owner.priority) return WinReason::C3OwnerPriority;
   return WinReason::C4TieBreak;
}

// Stage B2 domain test. Every eligible claim covers the same event,
// so window/application domains coincide for all survivors (a claim
// for a different window already failed A4 — design test T12); only
// the owner domain discriminates within one arbitration.
bool inExclusionDomain(const Claim &exclusive, const Claim &rival)
{
   switch (exclusive.token.modalityPolicy) {
      case ModalityPolicy::OwnerExclusive:
         return rival.owner.id == exclusive.owner.id;
      case ModalityPolicy::WindowExclusive:
      case ModalityPolicy::ApplicationExclusive:
      case ModalityPolicy::SystemExclusive:
         return true;
      case ModalityPolicy::Shared:
         return false;
   }
   return false;
}

} // namespace

ArbitrationResult InputArbitrator::arbitrate(const EventContext &event,
                                             const std::vector<Claim> &candidates) const
{
   ArbitrationResult result;
   const std::size_t n = candidates.size();
   std::vector<std::optional<LossReason>> loss(n);   // per-candidate, emitted in candidate order
   std::vector<std::size_t> survivors;               // indices that passed Stage A

   for (std::size_t i = 0; i < n; ++i) {
      if (auto failure = eligibilityFailure(event, candidates[i]))
         loss[i] = *failure;
      else
         survivors.push_back(i);
   }
   if (survivors.empty()) {
      for (std::size_t i = 0; i < n; ++i)
         if (loss[i]) result.losses.push_back({candidates[i].token.id, *loss[i]});
      return result;  // winner empty, winReason None (CONSENSUS Q4)
   }

   // Tournament order over the survivors.
   std::vector<std::size_t> order = survivors;
   std::sort(order.begin(), order.end(),
             [&](std::size_t a, std::size_t b) { return ranksBefore(candidates[a], candidates[b]); });

   std::size_t winnerIdx = order.front();
   std::vector<char> excluded(n, 0);

   const std::size_t systemExclusiveCount = static_cast<std::size_t>(std::count_if(
       survivors.begin(), survivors.end(), [&](std::size_t i) {
          return candidates[i].token.modalityPolicy == ModalityPolicy::SystemExclusive;
       }));

   if (systemExclusiveCount == 1) {
      // B1: the single SystemExclusive claim wins immediately.
      result.winReason = WinReason::B1SystemExclusive;
      for (std::size_t i : survivors)
         if (i != winnerIdx) loss[i] = LossReason::ExcludedByPolicy;
   } else if (systemExclusiveCount >= 2) {
      // T10 (CONSENSUS ruling): Stage C decides among the
      // SystemExclusive claimants only; everyone else is excluded.
      for (std::size_t i : survivors) {
         if (candidates[i].token.modalityPolicy != ModalityPolicy::SystemExclusive)
            loss[i] = LossReason::ExcludedByPolicy;
         else if (i != winnerIdx)
            loss[i] = LossReason::Outranked;
      }
      std::size_t runnerUp = order[1];
      result.winReason = separationRule(candidates[winnerIdx], candidates[runnerUp]);
   } else {
      // Stage B2: walk in tournament order; a surviving exclusive
      // claim excludes every lower-ordered rival in its domain.
      // Stage C: the first non-excluded claim wins.
      for (std::size_t oi = 0; oi < order.size(); ++oi) {
         const std::size_t xi = order[oi];
         if (excluded[xi]) continue;
         if (candidates[xi].token.modalityPolicy == ModalityPolicy::Shared) continue;
         for (std::size_t oj = oi + 1; oj < order.size(); ++oj) {
            const std::size_t yi = order[oj];
            if (! excluded[yi] && inExclusionDomain(candidates[xi], candidates[yi]))
               excluded[yi] = 1;
         }
      }
      for (std::size_t i : order) {
         if (! excluded[i]) { winnerIdx = i; break; }
      }
      std::vector<std::size_t> bSurvivors;
      for (std::size_t i : order)
         if (! excluded[i]) bSurvivors.push_back(i);
      for (std::size_t i : survivors)
         if (excluded[i]) loss[i] = LossReason::ExcludedByPolicy;
      for (std::size_t k = 1; k < bSurvivors.size(); ++k)
         loss[bSurvivors[k]] = LossReason::Outranked;
      if (survivors.size() == 1)
         result.winReason = WinReason::SoleCandidate;
      else if (bSurvivors.size() == 1)
         result.winReason = WinReason::B2PolicyExclusion;
      else
         result.winReason = separationRule(candidates[winnerIdx], candidates[bSurvivors[1]]);
   }

   if (systemExclusiveCount == 1 && survivors.size() == 1)
      result.winReason = WinReason::SoleCandidate;

   result.winner = candidates[winnerIdx];
   for (std::size_t i = 0; i < n; ++i)
      if (loss[i]) result.losses.push_back({candidates[i].token.id, *loss[i]});
   return result;
}

} // namespace omniinput
