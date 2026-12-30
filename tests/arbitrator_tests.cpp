/***********************************************************************
*
* OmniInput — arbitrator decision-table tests (M1, v0).
*
* Implements the test matrix in ARBITRATOR-DESIGN.md §8 (T01–T23)
* against the locked v0 API. T10 follows the CONSENSUS.md ruling
* (Stage C decides among the SystemExclusive claimants). Exit code is
* the number of failed checks; CTest treats non-zero as failure.
*
***********************************************************************/

#include "btkinputarbitrator.h"

#include <iostream>
#include <string>

using namespace omniinput;

static int failures = 0;
static std::string currentCase;

#define CASE(name) do { currentCase = name; } while (0)
#define CHECK(cond) do { if (! (cond)) { ++failures; \
   std::cerr << "FAIL " << currentCase << ": " << #cond << " (line " << __LINE__ << ")\n"; } } while (0)

static OwnerInfo owner(const std::string &id, std::uint32_t caps = PointerCapability | KeyboardCapability,
                       int pri = 0, bool local = true)
{
   OwnerInfo o; o.id = id; o.capabilities = caps; o.priority = pri; o.local = local; return o;
}

static TokenInfo token(const std::string &id, const std::string &ownerId, const std::string &surfaceId,
                       Scope scope, ModalityPolicy policy = ModalityPolicy::Shared, int pri = 0, bool active = true)
{
   TokenInfo t; t.id = id; t.ownerId = ownerId; t.surfaceId = surfaceId; t.scope = scope;
   t.modalityPolicy = policy; t.priority = pri; t.active = active; return t;
}

// Standard event: a widget inside window w1 inside application app1.
static EventContext stdEvent()
{
   EventContext e;
   e.surfaceChain = {{Scope::Widget, "wgt1"}, {Scope::Window, "w1"}, {Scope::Application, "app1"}, {Scope::Workspace, "ws1"}};
   e.requiredCapability = KeyboardCapability;
   return e;
}

static const Loss *lossFor(const ArbitrationResult &r, const std::string &tokenId)
{
   for (const Loss &l : r.losses) if (l.tokenId == tokenId) return &l;
   return nullptr;
}
static bool lostWith(const ArbitrationResult &r, const std::string &tokenId, LossReason reason)
{
   const Loss *l = lossFor(r, tokenId);
   return l && l->reason == reason;
}
static bool won(const ArbitrationResult &r, const std::string &tokenId)
{
   return r.winner && r.winner->token.id == tokenId;
}

int main()
{
   const InputArbitrator arb;
   const EventContext ev = stdEvent();

   CASE("T01 empty set");
   {
      auto r = arb.arbitrate(ev, {});
      CHECK(! r.winner);
      CHECK(r.winReason == WinReason::None);
      CHECK(r.losses.empty());
   }

   CASE("T02 all ineligible");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "wgt1", Scope::Widget, ModalityPolicy::Shared, 0, false)},
         {owner("b"), token("t2", "b", "wgt1", Scope::Widget, ModalityPolicy::Shared, 0, false)}});
      CHECK(! r.winner);
      CHECK(r.losses.size() == 2);
      CHECK(lostWith(r, "t1", LossReason::InactiveToken));
      CHECK(lostWith(r, "t2", LossReason::InactiveToken));
   }

   CASE("T03 unknown owner");
   {
      auto r = arb.arbitrate(ev, {
         {owner("alice"), token("t1", "ghost", "wgt1", Scope::Widget)},
         {owner("alice"), token("t2", "alice", "wgt1", Scope::Widget)}});
      CHECK(won(r, "t2"));
      CHECK(lostWith(r, "t1", LossReason::UnknownOwner));
   }

   CASE("T04 missing capability");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a", PointerCapability), token("t1", "a", "wgt1", Scope::Widget)}});
      CHECK(! r.winner);
      CHECK(lostWith(r, "t1", LossReason::MissingCapability));
   }

   CASE("T05 scope too narrow");
   {
      EventContext windowEvent;
      windowEvent.surfaceChain = {{Scope::Window, "w1"}, {Scope::Application, "app1"}};
      windowEvent.requiredCapability = KeyboardCapability;
      auto r = arb.arbitrate(windowEvent, {
         {owner("a"), token("t1", "a", "wgt1", Scope::Widget)}});
      CHECK(! r.winner);
      CHECK(lostWith(r, "t1", LossReason::ScopeMismatch));
   }

   CASE("T06 scope exact");
   {
      auto r = arb.arbitrate(ev, {{owner("a"), token("t1", "a", "w1", Scope::Window)}});
      CHECK(won(r, "t1"));
      CHECK(r.winReason == WinReason::SoleCandidate);
      CHECK(r.losses.empty());
   }

   CASE("T07 scope ancestor");
   {
      auto r = arb.arbitrate(ev, {{owner("a"), token("t1", "a", "app1", Scope::Application)}});
      CHECK(won(r, "t1"));
   }

   CASE("T08 scope parent string trap");
   {
      EventContext other;
      other.surfaceChain = {{Scope::Widget, "wgt9"}, {Scope::Window, "w2"}, {Scope::Application, "app1"}};
      other.requiredCapability = KeyboardCapability;
      auto r = arb.arbitrate(other, {{owner("a"), token("t1", "a", "w1", Scope::Window)}});
      CHECK(! r.winner);
      CHECK(lostWith(r, "t1", LossReason::ScopeMismatch));
   }

   CASE("T09 SystemExclusive wins");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "wgt1", Scope::Widget)},
         {owner("b"), token("t2", "b", "w1", Scope::Window, ModalityPolicy::SystemExclusive)},
         {owner("c"), token("t3", "c", "wgt1", Scope::Widget)}});
      CHECK(won(r, "t2"));
      CHECK(r.winReason == WinReason::B1SystemExclusive);   // T21: reason names the binding rule
      CHECK(lostWith(r, "t1", LossReason::ExcludedByPolicy));
      CHECK(lostWith(r, "t3", LossReason::ExcludedByPolicy));
   }

   CASE("T10 two SystemExclusive");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "w1", Scope::Window, ModalityPolicy::SystemExclusive, 5)},
         {owner("b"), token("t2", "b", "w1", Scope::Window, ModalityPolicy::SystemExclusive, 9)},
         {owner("c"), token("t3", "c", "wgt1", Scope::Widget)}});
      CHECK(won(r, "t2"));
      CHECK(r.winReason == WinReason::C1TokenPriority);
      CHECK(lostWith(r, "t1", LossReason::Outranked));
      CHECK(lostWith(r, "t3", LossReason::ExcludedByPolicy));
   }

   CASE("T11 ApplicationExclusive");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "app1", Scope::Application, ModalityPolicy::ApplicationExclusive)},
         {owner("b"), token("t2", "b", "w1", Scope::Window)}});
      CHECK(won(r, "t1"));
      CHECK(r.winReason == WinReason::B2PolicyExclusion);
      CHECK(lostWith(r, "t2", LossReason::ExcludedByPolicy));
   }

   CASE("T12 WindowExclusive domain");
   {
      EventContext onW2;
      onW2.surfaceChain = {{Scope::Widget, "wgt9"}, {Scope::Window, "w2"}, {Scope::Application, "app1"}};
      onW2.requiredCapability = KeyboardCapability;
      auto r = arb.arbitrate(onW2, {
         {owner("a"), token("t1", "a", "w1", Scope::Window, ModalityPolicy::WindowExclusive)},
         {owner("b"), token("t2", "b", "w2", Scope::Window)}});
      CHECK(won(r, "t2"));
      CHECK(lostWith(r, "t1", LossReason::ScopeMismatch));  // out-of-scope exclusive excludes nobody
   }

   CASE("T13 OwnerExclusive domain");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t-oe", "a", "wgt1", Scope::Widget, ModalityPolicy::OwnerExclusive)},
         {owner("b"), token("t-sh", "b", "wgt1", Scope::Widget)}});
      CHECK(won(r, "t-oe"));
      CHECK(lostWith(r, "t-sh", LossReason::Outranked));     // different owner: NOT excluded
   }

   CASE("T14 Shared never excludes");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "wgt1", Scope::Widget, ModalityPolicy::Shared, 1)},
         {owner("b"), token("t2", "b", "wgt1", Scope::Widget, ModalityPolicy::Shared, 2)}});
      CHECK(won(r, "t2"));
      CHECK(lostWith(r, "t1", LossReason::Outranked));
   }

   CASE("T15 priority");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "wgt1", Scope::Widget, ModalityPolicy::Shared, 5)},
         {owner("b"), token("t2", "b", "wgt1", Scope::Widget, ModalityPolicy::Shared, 10)}});
      CHECK(won(r, "t2"));
      CHECK(r.winReason == WinReason::C1TokenPriority);     // T21
   }

   CASE("T16 priority tie -> scope");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "w1", Scope::Window, ModalityPolicy::Shared, 7)},
         {owner("b"), token("t2", "b", "wgt1", Scope::Widget, ModalityPolicy::Shared, 7)}});
      CHECK(won(r, "t2"));
      CHECK(r.winReason == WinReason::C2ScopeNarrowness);
   }

   CASE("T17 scope tie -> owner priority");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a", PointerCapability | KeyboardCapability, 1), token("t1", "a", "w1", Scope::Window)},
         {owner("b", PointerCapability | KeyboardCapability, 3), token("t2", "b", "w1", Scope::Window)}});
      CHECK(won(r, "t2"));
      CHECK(r.winReason == WinReason::C3OwnerPriority);
   }

   CASE("T18 full tie -> local first, then lexicographic");
   {
      auto r = arb.arbitrate(ev, {
         {owner("remote", PointerCapability | KeyboardCapability, 0, false), token("a-remote", "remote", "wgt1", Scope::Widget)},
         {owner("local", PointerCapability | KeyboardCapability, 0, true), token("z-local", "local", "wgt1", Scope::Widget)}});
      CHECK(won(r, "z-local"));
      CHECK(r.winReason == WinReason::C4TieBreak);
      auto r2 = arb.arbitrate(ev, {
         {owner("a"), token("b-tok", "a", "wgt1", Scope::Widget)},
         {owner("b"), token("a-tok", "b", "wgt1", Scope::Widget)}});
      CHECK(won(r2, "a-tok"));
      CHECK(r2.winReason == WinReason::C4TieBreak);
   }

   CASE("T19 inactive among eligible");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "wgt1", Scope::Widget, ModalityPolicy::Shared, 0, false)},
         {owner("b"), token("t2", "b", "wgt1", Scope::Widget)}});
      CHECK(won(r, "t2"));
      CHECK(lostWith(r, "t1", LossReason::InactiveToken));
   }

   CASE("T20 mixed losses");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a"), token("t1", "a", "wgt1", Scope::Widget, ModalityPolicy::Shared, 0, false)},
         {owner("x"), token("t2", "ghost", "wgt1", Scope::Widget)},
         {owner("c"), token("t3", "c", "wgt1", Scope::Widget)}});
      CHECK(won(r, "t3"));
      CHECK(r.losses.size() == 2);                          // T22: losses complete
      CHECK(lostWith(r, "t1", LossReason::InactiveToken));
      CHECK(lostWith(r, "t2", LossReason::UnknownOwner));
   }

   CASE("T23 no eligible after filters");
   {
      auto r = arb.arbitrate(ev, {
         {owner("a", PointerCapability), token("t1", "a", "wgt1", Scope::Widget)},
         {owner("b", TouchCapability), token("t2", "b", "wgt1", Scope::Widget)}});
      CHECK(! r.winner);
      CHECK(lostWith(r, "t1", LossReason::MissingCapability));
      CHECK(lostWith(r, "t2", LossReason::MissingCapability));
   }

   if (failures == 0)
      std::cout << "arbitrator_tests: all decision-table checks passed (T01-T23)\n";
   else
      std::cout << "arbitrator_tests: " << failures << " check(s) FAILED\n";
   return failures;
}
