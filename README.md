# OmniInput

## Status — Dec 29, 2026

**ACTIVE — woken by Robert's ruling.** This project's fleet tab was one of the eight paused by declaration (Dec 2026); on Dec 29, 2026 Robert approved the BDK wakeups and, separately, the OmniInput arbitrator go-ahead. The extraction recorded below is complete and verified (Dec 16, 2026).
**The arbitrator is built.** The input arbitrator — the first real development task named below, approved Dec 16, 2026 and unbuilt since — was implemented on Dec 29, 2026: a toolkit-neutral core (`btkinputarbitrator.h/.cpp`) plus thin Qt adapters (`btkqtadapters.h/.cpp`), with the design's decision-table tests (T01–T23) passing with and without Qt present. The API-lock record, including how the consensus step actually went, is `CONSENSUS.md`. The honest scope note below has been updated to match.

Generic multi-user input ownership primitives: a vocabulary for local
and networked collaborative input — who owns which devices, with what
capabilities, and who holds focus on which surface.

Most UI toolkits assume one user, one keyboard, one focus. These types
model the general case: multiple owners (local or remote), each with
devices, capability flags, and priority, plus explicit owner-scoped
focus tokens with scope and modality policy.

## Origin

Split out of BTK (`robertpelloni/bcs`, `src/core/kernel/`) on
2026-12-16 under Robert's split-by-idea direction. This was the
clearest original design work in any of the three toolkit repos
(Phase A audit, 2026-12-08). The source remains in bcs; this repo is
where the idea develops as a standalone, minimal-assumption library.
Source state at split: bcs master @ `bc47926a`.

## Contents

- `btkinputowner.h/.cpp` — `BtkInputOwner`: owner id, session id,
  display name, device ids, capability flags (pointer / keyboard /
  touch / clipboard / window / collaboration / automation), priority,
  local/collaborative flags.
- `btkfocustoken.h/.cpp` — `BtkFocusToken`: token id, owner id,
  surface id, scope (Widget / Window / Application / Workspace /
  Global), modality policy (Shared / OwnerExclusive / WindowExclusive /
  ApplicationExclusive / SystemExclusive), priority, active flag.
- `btkinputarbitrator.h/.cpp` — `omniinput::InputArbitrator`: the
  M1 arbitrator. Toolkit-neutral (standard C++17, no Qt): given one
  event and a set of (owner, token) claims, it returns the winning
  claim, the rule that decided it, and a loss reason for every
  rejected candidate, per the decision table in
  `ARBITRATOR-DESIGN.md` §3.
- `btkqtadapters.h/.cpp` — thin conversions from the two Qt types
  above to the arbitrator's neutral value types.
- `tests/arbitrator_tests.cpp` — the design's decision-table matrix
  (T01–T23) as executable checks; `tests/smoke.cpp` covers the
  vocabulary.

The two vocabulary types depend only on QtCore basics (QString,
QStringList, QFlags) as extracted. The arbitrator core does not
depend on Qt at all; in the CMake build Qt is optional — without it,
the vocabulary library and adapters are skipped and the arbitrator
core and its tests still build. Porting the vocabulary itself to a
Qt-free form (ROADMAP M3) is ordinary future work, not done here.

## Honest scope note

Arbitration — resolving competing owners/tokens — exists as code in
this repo as of Dec 29, 2026 (the arbitrator above), host-toolkit-
neutrally, against this vocabulary. What does **not** exist yet:
wiring into a real event-routing layer. bcs wires owner-scoped
modality and focus diagnostics through its QApplication layer, which
is toolkit-specific and stayed in bcs; connecting bcs (or any host)
to this arbitrator is ROADMAP M5 adapter work, not done. The
arbitrator's own lifecycle surface stops at the single-event decision:
no owner registry, no join/leave, no network transport (M4).
