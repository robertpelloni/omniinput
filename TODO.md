# OmniInput — TODO

Immediate tasks and bug fixes. Long-horizon milestones live in `ROADMAP.md`.

## Tier 1 — Core / High-Urgency

- [x] **Arbitrator v0** — DONE 2026-12-29 under Robert's go-ahead of the
  same day (re-affirming the unexecuted 2026-12-16 approval). Resolves
  competing owners/tokens host-toolkit-neutrally over the existing
  vocabulary; the vocabulary is not rewritten.
  - [x] Design the arbitration interface first (inputs: owners + tokens +
        surface/priority/modality; output: winner / routing decision).
  - [x] Multi-model consensus (builder prompt §2) — the prescribed Edge
        CDP route was unavailable (2026-12-18) and four API providers
        returned no usable rulings on 2026-12-29; the API locked on
        the design draft's own defaults + the T10 resolution, all
        recorded with provenance in `CONSENSUS.md`.
  - [x] Implement against the settled design —
        `btkinputarbitrator.h/.cpp` (neutral core) +
        `btkqtadapters.h/.cpp` (thin Qt adapters).
  - [x] Unit tests for the decision table — `tests/arbitrator_tests.cpp`
        implements T01–T23 from the design's §8 matrix; passing
        (CTest, with and without Qt present).

## Tier 2 — Active Supporting

- [x] **Build scaffolding** — `CMakeLists.txt` + `tests/smoke.cpp` (2026-12-18).
  **Blocker resolved 2026-12-29:** Qt6 Core is installed on the build
  machine; the full build + smoke test pass. Since 0.2.0 Qt is optional
  in CMake: without it, the vocabulary target and adapters are skipped
  and the arbitrator core + its tests still build and pass (verified
  both configurations, 2026-12-29).
- [x] **Core docs** — `VISION.md`, `CHANGELOG.md`, `VERSION.md` written
  2026-12-18. Keep `README.md` as the human-facing overview.
- [ ] **Qt-free vocabulary port** — toolkit-neutral form of the two types
  (README flags this as ordinary future work; do it once the arbitrator
  interface is settled so the port serves a real consumer).

## Tier 3 — Long-Horizon (never starve)

- [ ] **Collaborative / networked owner registry** — local vs. remote owner
  lifecycle beyond the data model (join/leave, session handoff).
- [ ] **Capability negotiation** — owners claiming/releasing device
  capabilities at runtime.
- [ ] **Diagnostics surface** — focus/ownership state introspection (bcs has
  toolkit-specific wiring that stayed behind; a neutral form belongs here).

## Notes

- Sources extracted byte-identical from bcs @ `bc47926a`. Do not "clean up"
  the extracted files in place without a reason — they are the reference
  vocabulary. New work (arbitrator, build, tests) goes in new files.
- No UI surface exists yet. Builder-prompt UI/CDP/QA sections are N/A until
  a demo or test harness appears.
