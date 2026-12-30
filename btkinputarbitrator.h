/***********************************************************************
*
* OmniInput — input claim arbitrator (M1, v0).
*
* Toolkit-neutral arbitration over the M0 ownership vocabulary
* (BtkInputOwner / BtkFocusToken). This header is standard C++17 only:
* no Qt, no GUI-toolkit types. Qt-typed hosts convert their vocabulary
* through the thin adapters in btkqtadapters.h.
*
* The decision procedure implements ARBITRATOR-DESIGN.md §3 exactly:
* Stage A eligibility filters, Stage B modality-policy exclusion,
* Stage C ranking — deterministic, with a recorded win reason and a
* loss reason for every rejected candidate. API locked for v0 on
* 2026-12-29 under Robert's go-ahead; open-question rulings Q1–Q4 and
* test case T10 are recorded in CONSENSUS.md.
*
***********************************************************************/

#ifndef OMNIINPUT_INPUT_ARBITRATOR_H
#define OMNIINPUT_INPUT_ARBITRATOR_H

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace omniinput {

// Mirrors BtkFocusToken::Scope. Order matters: narrower < broader.
enum class Scope { Widget = 0, Window = 1, Application = 2, Workspace = 3, Global = 4 };

// Mirrors BtkFocusToken::ModalityPolicy.
enum class ModalityPolicy { Shared, OwnerExclusive, WindowExclusive, ApplicationExclusive, SystemExclusive };

// Capability bits — values identical to BtkInputOwner::Capability so the
// Qt adapter is a plain cast of the QFlags value.
enum Capability : std::uint32_t {
   NoCapability            = 0x0000,
   PointerCapability       = 0x0001,
   KeyboardCapability      = 0x0002,
   TouchCapability         = 0x0004,
   ClipboardCapability     = 0x0008,
   WindowCapability        = 0x0010,
   CollaborationCapability = 0x0020,
   AutomationCapability    = 0x0040,
   AllCapabilities         = 0xFFFF
};

// Neutral value form of BtkInputOwner (see btkqtadapters.h).
struct OwnerInfo {
   std::string id;                    // empty id == invalid owner (A2)
   std::uint32_t capabilities = 0;    // Capability bitmask
   int priority = 0;
   bool local = true;

   bool valid() const { return ! id.empty(); }
   bool hasCapability(Capability c) const { return (capabilities & static_cast<std::uint32_t>(c)) != 0; }
};

// Neutral value form of BtkFocusToken (see btkqtadapters.h).
struct TokenInfo {
   std::string id;
   std::string ownerId;
   std::string surfaceId;
   Scope scope = Scope::Widget;
   ModalityPolicy modalityPolicy = ModalityPolicy::Shared;
   int priority = 0;
   bool active = true;
};

// One candidate claim on an event: an owner and one of its focus tokens.
struct Claim {
   OwnerInfo owner;
   TokenInfo token;
};

// One level of the event surface's ancestry. The host supplies the
// chain innermost-first: chain[0] is the event surface itself, followed
// by its window, application, workspace, ... (CONSENSUS Q2: host-supplied
// ancestry; the arbitrator holds no surface registry in v0.)
struct SurfaceRef {
   Scope level;
   std::string surfaceId;
};

struct EventContext {
   std::vector<SurfaceRef> surfaceChain;  // innermost first; may omit levels above the event surface
   Capability requiredCapability = NoCapability;  // capability the event's modality needs (A3)
};

enum class LossReason {
   InactiveToken,      // A1
   UnknownOwner,       // A2
   MissingCapability,  // A3
   ScopeMismatch,      // A4
   ExcludedByPolicy,   // B1 / B2
   Outranked           // survived Stage B, lost Stage C (the deciding rule is the result's winReason)
};

enum class WinReason {
   None,               // no winner
   SoleCandidate,      // exactly one eligible claim
   B1SystemExclusive,  // a single SystemExclusive claim won immediately
   B2PolicyExclusion,  // winner is the only claim left after Stage B exclusion
   C1TokenPriority,
   C2ScopeNarrowness,
   C3OwnerPriority,
   C4TieBreak          // local-first, then lexicographic tokenId (CONSENSUS Q3)
};

struct Loss {
   std::string tokenId;
   LossReason reason;
};

struct ArbitrationResult {
   std::optional<Claim> winner;       // empty == no eligible claim (CONSENSUS Q4: no Unclaimed verdict in v0)
   WinReason winReason = WinReason::None;
   std::vector<Loss> losses;          // every non-winning candidate, in candidate order
};

// Arbitrates competing input claims for one event. Stateless and
// deterministic: the same (event, candidates) always yields the same
// result, including loss ordering.
class InputArbitrator {
 public:
   ArbitrationResult arbitrate(const EventContext &event, const std::vector<Claim> &candidates) const;
};

} // namespace omniinput

#endif
