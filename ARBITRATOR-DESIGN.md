# OmniInput — Arbitrator v0 Design (DRAFT)

**Status: DRAFT — API LOCK HELD.**
Multi-model consensus (builder prompt §2) has not run: Edge CDP `:9222` is
listening, but no Muse.ai chat tab for this project exists in the target
list (checked 2026-12-18). Do not implement against this draft and do not
treat the signatures below as settled. Open questions are listed at the
end and must go through consensus before the API is locked.

Scope: M1 on `ROADMAP.md` — host-toolkit-neutral arbitration over the M0
vocabulary (`BtkInputOwner`, `BtkFocusToken`). Does not rewrite the
vocabulary; does not touch bcs event delivery.

---

## 1. Problem

Given one input event and a set of candidate claims (owner + focus token)
on it, decide:

1. which claim wins (if any), and
2. why every other claim lost,

deterministically, with no GUI-toolkit types in the arbitrator interface.

## 2. Inputs the arbitrator sees

Derived from the M0 vocabulary, without leaking Qt into the interface:

| Field | Source | Notes |
|---|---|---|
| `ownerId`, `priority`, capabilities | `BtkInputOwner` | Unknown/invalid owners are ineligible |
| `tokenId`, `ownerId`, `surfaceId` | `BtkFocusToken` | `ownerId` must resolve to a candidate owner |
| `scope` | `BtkFocusToken::Scope` | Widget < Window < Application < Workspace < Global |
| `modalityPolicy` | `BtkFocusToken::ModalityPolicy` | Shared / OwnerExclusive / WindowExclusive / ApplicationExclusive / SystemExclusive |
| `active` | `BtkFocusToken` | Inactive tokens are ineligible |
| event surface + modality | host event | surfaceId chain + which capability the event needs |

## 3. Decision table (proposed evaluation order)

Filters first, then ranking. First surviving rule at each stage is binding;
the stage list is the whole algorithm.

### Stage A — Eligibility (hard filters)

| # | Rule | Loser gets |
|---|---|---|
| A1 | Token is active | `InactiveToken` |
| A2 | Token's `ownerId` resolves to a known, valid owner | `UnknownOwner` |
| A3 | Owner holds the capability the event's modality requires | `MissingCapability` |
| A4 | Token scope covers the event surface (scope containment; see §4) | `ScopeMismatch` |

### Stage B — Exclusion by modality policy

| # | Rule | Loser gets |
|---|---|---|
| B1 | A single `SystemExclusive` token, if present, defeats all others and wins immediately | `ExcludedByPolicy` |
| B2 | `ApplicationExclusive` / `WindowExclusive` / `OwnerExclusive` tokens exclude rival claims within their exclusion domain (same application / same window / same owner respectively) | `ExcludedByPolicy` |
| B3 | `Shared` tokens never exclude anyone | — |

### Stage C — Ranking (among survivors)

| # | Rule | Tie moves to |
|---|---|---|
| C1 | Higher token `priority` wins | C2 |
| C2 | Narrower scope wins (Widget beats Window beats Application beats Workspace beats Global) | C3 |
| C3 | Higher owner `priority` wins | C4 |
| C4 | **Tie-break — open question Q3** (candidates: local owners first; then lexicographic `tokenId`) | — |

### Output

```
ArbitrationResult {
  winner: optional (tokenId, ownerId)   // empty = no eligible claim
  reason: WinReason                     // which rule decided the win
  losses: [(tokenId, LossReason)]       // every rejected candidate
}
```

`losses` is required: the whole point of the vocabulary is inspectable
ownership, so a black-box winner is a defective answer.

## 4. Scope containment

A token with scope `S` covers event surface `E` iff `S` is at or above the
hierarchy level of `E` in:

```
Widget ⊂ Window ⊂ Application ⊂ Workspace ⊂ Global
```

`surfaceId` matching is exact at the token's own level (a token for window
`w1` does not cover window `w2`); parent-level scopes cover by hierarchy,
not by string prefix. The host supplies the surface's ancestry chain —
the arbitrator does not walk widget trees.

## 5. Interface sketch (NOT locked)

Toolkit-neutral naming; concrete type spellings depend on Q1/Q2 below.

```cpp
// Arbitrates competing input claims. No GUI-toolkit types here.
class BtkInputArbitrator {
public:
  // candidates: (owner, token) pairs the host considers live for this event
  ArbitrationResult arbitrate(const EventContext& event,
                              std::span<const Claim> candidates) const;
};

struct EventContext {
  SurfaceChain surfaces;   // event surface + ancestors, outermost last
  Modality     modality;   // which capability this event needs
};
```

Planned unit tests (per TODO): priority ties, modality clashes, scope
containment (exact + ancestor), inactive tokens, unknown owners, empty
candidate set, all-ineligible set.

## 6. Open questions for consensus (must resolve before lock)

- **Q1 — Qt seam.** M0 types are Qt-typed (`QString`, `QFlags`). M1 says
  "no toolkit types in the interface", M3 says port the vocabulary later.
  Options: (a) arbitrator takes neutral id/value types + thin adapters
  from `BtkInputOwner`/`BtkFocusToken`; (b) arbitrator takes the M0 types
  directly and "neutral" means only "no QWidget/QEvent"; (c) do M3-lite
  first (neutral string aliases) and land M1 on top. Draft above assumes
  (a) without committing.
- **Q2 — Surface chain shape.** Host-supplied ancestry (draft) vs.
  arbitrator-held registry that resolves `surfaceId` parentage itself.
  Registry adds lifecycle surface (M4); ancestry keeps M1 small.
- **Q3 — Final tie-break.** Deterministic rule when token priority, scope,
  and owner priority all tie. Draft proposes local-first then
  lexicographic `tokenId`; alternatives: most-recently-active,
  registration order, explicit host preference callback.
- **Q4 — No-winner policy.** Empty result vs. a fallback "unclaimed"
  route. Draft returns empty winner with loss reasons; does the host
  need a distinguished `Unclaimed` verdict?

## 7. Non-goals for v0

- Network/remote-owner lifecycle (M4).
- Adapters into bcs `QApplication` wiring (M5).
- Rewriting `BtkInputOwner` / `BtkFocusToken` in place — they stay
  byte-identical reference vocabulary.
