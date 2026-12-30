# OmniInput — ROADMAP

Long-term milestones. Immediate work lives in `TODO.md`.

## Vision

Generic multi-user input ownership primitives: a vocabulary for local and
networked collaborative input — who owns which devices, with what
capabilities, and who holds focus on which surface — plus the arbitration
layer that resolves competing claims. Host-toolkit-neutral.

## Milestones

### M0 — Vocabulary (DONE, 2026-12-16)
`BtkInputOwner` + `BtkFocusToken` extracted byte-identical from bcs.
Qt-dependent as extracted. No arbitration.

### M1 — Arbitrator v0 (DONE, 2026-12-29)
Host-toolkit-neutral arbitration over the M0 vocabulary. Decision table
covering priority, scope containment, modality policy, token activity.
Unit-tested (T01–T23). No toolkit types in the interface. API-lock
record: `CONSENSUS.md`.

### M2 — Buildable library
CMake (or equivalent), tests wired to CI-able commands, `VERSION.md`
canonical versioning. The library can be consumed by a second host without
hand-copying sources.

### M3 — Toolkit-free vocabulary
Port the two types off QtCore (QString/QStringList/QFlags) so the whole
library is standard C++. Keep the Qt form as a thin adapter if bcs still
needs it.

### M4 — Collaborative lifecycle
Owner join/leave, session handoff, remote-owner registration against the
vocabulary + arbitrator. Still no GUI toolkit dependency.

### M5 — Host integrations
Adapters for real event-routing layers (bcs QApplication wiring is the
known first consumer; others as needed). Adapters live at the edge, not in
the core.

## Non-goals (for now)

- Full GUI toolkit or widget set.
- Rewriting bcs's event delivery stack in place (bcs keeps its stack; this
  repo is the neutral vocabulary + arbitrator it can adopt).
- Network transport. M4 is the lifecycle model, not a protocol.
