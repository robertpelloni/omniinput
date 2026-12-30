# OmniInput — Arbitrator v0 Design

**Status: LOCKED for v0 — 2026-12-29.** Implemented as
`btkinputarbitrator.h/.cpp` (+ `btkqtadapters.h/.cpp`), decision-table
tests T01–T23 passing. The open questions below were resolved as
recorded in `CONSENSUS.md`: the multi-model consensus route was
attempted on 2026-12-29 through four API providers and returned no
usable rulings (documented there, provider by provider); the lock
therefore rests on this draft's own proposed defaults for Q1–Q4, the
implementing lane's resolution of T10, and Robert's go-ahead of
2026-12-29. The text below is the design as drafted on 2026-12-18,
kept as the record; where the implementation completed the draft
(the `Outranked` loss reason), CONSENSUS.md says so explicitly.

**Original draft status (2026-12-18, superseded by the note above):**
DRAFT — API LOCK HELD. Multi-model consensus (builder prompt §2) has
not run: Edge CDP `:9222` is listening, but no Muse.ai chat tab for
this project exists in the target list (checked 2026-12-18). Do not
implement against this draft and do not treat the signatures below as
settled. Open questions are listed at the end and must go through
consensus before the API is locked.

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

---

## 8. Decision-table test matrix (design artifact — NOT an API lock)

Expected outcomes for the planned unit tests. Written while the API lock
is held; concrete type names depend on Q1–Q4. Each row is one case; the
`Rule` column is the binding stage/rule from §3.

Notation: `tok` = candidate token, `own` = its owner. Scope order used in
`narrower` comparisons: Widget < Window < Application < Workspace < Global.
`pri` = token priority unless said otherwise.

| Case | Setup | Rule | Expected |
|---|---|---|---|
| T01 empty set | no candidates | — | winner empty; `losses` empty |
| T02 all ineligible | active=0 on every tok | A1 | winner empty; every loss `InactiveToken` |
| T03 unknown owner | tok.ownerId not in owner set | A2 | that tok loses `UnknownOwner`; others proceed |
| T04 missing capability | own lacks event modality capability | A3 | that tok loses `MissingCapability` |
| T05 scope too narrow | tok scope Widget, event surface is a Window sibling | A4 | loss `ScopeMismatch` |
| T06 scope exact | tok scope Window, event surface that same window | A4 pass | remains eligible |
| T07 scope ancestor | tok scope Application, event surface is a widget under it | A4 pass | remains eligible |
| T08 scope parent string trap | tok for window `w1`, event on `w2` | A4 | loss `ScopeMismatch` (no string-prefix matching) |
| T09 SystemExclusive wins | one SystemExclusive + two Shared | B1 | SystemExclusive wins immediately; others `ExcludedByPolicy` |
| T10 two SystemExclusive | two SystemExclusive present | B1 | **Resolved 2026-12-29 (CONSENSUS.md):** fall to C among the SystemExclusive claimants; non-SystemExclusive claims are `ExcludedByPolicy`, losing SystemExclusive claims are `Outranked` |
| T11 ApplicationExclusive | AE tok + Shared tok, same application | B2 | Shared excluded `ExcludedByPolicy` |
| T12 WindowExclusive domain | WE tok for `w1` + Shared tok for `w2` | B2/B3 | Shared survives (different window domain) |
| T13 OwnerExclusive domain | OE tok on owner A + Shared tok on owner B | B2/B3 | Shared survives (different owner) |
| T14 Shared never excludes | two Shared, both eligible | B3 | both reach Stage C |
| T15 priority | two eligible, pri 10 vs pri 5 | C1 | pri 10 wins |
| T16 priority tie → scope | pri equal; scopes Widget vs Window | C2 | Widget (narrower) wins |
| T17 scope tie → owner pri | pri equal, scope equal; owner pri 3 vs 1 | C3 | owner pri 3 wins |
| T18 full tie | pri, scope, owner pri all equal | C4 | deterministic per Q3 (draft: local first, then lexicographic tokenId) |
| T19 inactive among eligible | one inactive + one active | A1 then C | active wins; inactive `InactiveToken` |
| T20 mixed losses | 3 cands: inactive, unknown owner, one valid | A1+A2+C | valid wins; other two get their A-rule reasons |
| T21 winner reason recorded | any winning case | output | `reason` names the binding rule (B1 / C1 / …) |
| T22 losses complete | any case with rejects | output | every non-winner appears in `losses` with a reason |
| T23 no eligible after filters | all fail A3 | A3 | winner empty; losses = all candidates |

These rows are the acceptance checklist for the arbitrator unit tests once
Q1–Q4 are locked. Do not implement them against the draft signatures.
