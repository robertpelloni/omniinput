# OmniInput — Arbitrator v0 Consensus Record

**Purpose.** `ARBITRATOR-DESIGN.md` held its API under a lock pending
multi-model consensus on open questions Q1–Q4 (plus test case T10,
which the design left undecided). This file records how the lock was
resolved for v0, with provenance for every ruling — including where a
ruling rests on the design draft's own defaults rather than on
external model votes.

## The consensus route, as it actually went

- **2026-12-18 (design draft):** the prescribed route — a Muse.ai
  side chat via Edge CDP `:9222` — was unavailable: no chat tab for
  this project existed in the browser target list. The lock held.
- **2026-12-29 (build day, under Robert's go-ahead of the same day):**
  the questions were put to external models through the fleet's API
  connectors. No usable rulings came back:
  - OpenAI `gpt-5.5` (direct connector): HTTP 200, but the reply's
    content was empty — the helper's 512-token completion cap was
    consumed entirely by reasoning tokens.
  - Google Gemini (direct connector): the call required a user
    approval that was not answered in time; not retried.
  - OpenRouter (two models): HTTP 402 — the account is out of
    credits.
  - NVIDIA NIM (nemotron reasoning model): HTTP 200, empty content,
    same token-budget failure as OpenAI.
- **Resolution adopted:** the v0 API locks on the design draft's own
  proposed defaults for Q1–Q4 — the only fully articulated positions
  in the project record — with T10 resolved by the implementing lane
  as recorded below. Robert's 2026-12-29 go-ahead ("omniinput go
  ahead approve", re-affirming the unexecuted 2026-12-16 approval)
  supplies the authority to build. If a working consensus route
  later disagrees with a ruling here, that is a v1 design question,
  decided on the record — not a silent change.

## Rulings locked for v0

- **Q1 — Qt seam: option (a).** The arbitrator core is toolkit-neutral
  value types (`std::string` ids, plain enums, a capability bitmask
  whose values match `BtkInputOwner::Capability`); Qt hosts convert
  through the thin adapters in `btkqtadapters.h`. The M0 sources are
  unmodified. (Draft assumption; also the only option under which the
  core builds and tests with no Qt present — verified 2026-12-29.)
- **Q2 — Surface chain: host-supplied ancestry.** `EventContext`
  carries the event surface's chain, innermost first, as
  `(level, surfaceId)` pairs. The arbitrator holds no surface
  registry in v0 (a registry is M4 lifecycle surface).
- **Q3 — Final tie-break: local owners first, then lexicographic
  tokenId.** Further deterministic fallbacks (ownerId, surfaceId)
  follow in the implementation so the order is total.
- **Q4 — No-winner policy: empty winner + full loss reasons.** No
  distinguished `Unclaimed` verdict in v0; hosts treat an empty
  winner as unclaimed.
- **T10 — Two SystemExclusive claims: Stage C decides among the
  SystemExclusive claimants only.** All non-SystemExclusive claims
  are `ExcludedByPolicy`; the losing SystemExclusive claims are
  `Outranked`, and the win reason is the Stage C rule that separated
  the top two. (Design option (ii); the draft left this open and the
  implementing lane resolved it for determinism without an
  invalid-input rejection a host cannot act on.)

## One design completion, flagged as such

The design's loss taxonomy (§3) names reasons for Stage A and Stage B
only. A claim that survives Stage B and loses Stage C still needs a
loss reason (test T22: every non-winner appears in `losses`). v0 adds
`LossReason::Outranked` for exactly that case; the deciding Stage C
rule is carried by the result's `winReason`. This is an addition to
the draft, recorded here rather than folded in silently.
