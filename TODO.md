# OmniInput — TODO

Immediate tasks and bug fixes. Long-horizon milestones live in `ROADMAP.md`.

## Tier 1 — Core / High-Urgency

- [ ] **Arbitrator v0** — resolve competing owners/tokens in an event-routing
  layer, host-toolkit-neutrally. This is the project's first real development
  task (README honest scope note). Operates on the existing vocabulary
  (`BtkInputOwner`, `BtkFocusToken`); does not rewrite it.
  - [ ] Design the arbitration interface first (inputs: owners + tokens +
        surface/priority/modality; output: winner / routing decision).
  - [ ] Run the design through multi-model consensus (builder prompt §2,
        Muse.ai side chat via Edge CDP `:9222`) before locking the API.
  - [ ] Implement against the settled design.
  - [ ] Unit tests for the decision table (priority ties, modality clashes,
        scope containment, inactive tokens, unknown owners).

## Tier 2 — Active Supporting

- [x] **Build scaffolding** — `CMakeLists.txt` + `tests/smoke.cpp` (2026-12-18).
  **Blocker:** Qt6/Qt5 Core is not installed on this machine, so `cmake`
  configure cannot complete and the smoke test cannot run yet. Install Qt
  (or point `CMAKE_PREFIX_PATH` at an existing Qt) then:
  `cmake -S . -B build && cmake --build build && ctest --test-dir build`.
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
