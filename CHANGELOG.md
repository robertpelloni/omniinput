# Changelog

All notable changes to this project are documented here.

## [0.2.0] — 2026-12-29

### Added
- **Arbitrator v0 (M1)** — `btkinputarbitrator.h/.cpp`: toolkit-neutral
  arbitration over the M0 vocabulary implementing the
  `ARBITRATOR-DESIGN.md` §3 decision table (Stage A eligibility,
  Stage B modality-policy exclusion, Stage C ranking), with a win
  reason and a loss reason for every rejected candidate. Standard
  C++17 only; no Qt in the core.
- `btkqtadapters.h/.cpp` — thin conversions from the Qt-typed M0
  types to the arbitrator's neutral value types.
- `tests/arbitrator_tests.cpp` — the design's §8 decision-table
  matrix T01–T23 as executable checks, wired into CTest.
- `CONSENSUS.md` — the v0 API-lock record: consensus-route history
  (four API providers attempted 2026-12-29, no usable rulings),
  the Q1–Q4 rulings adopted from the design draft's defaults, the
  T10 resolution, and the flagged `Outranked` design completion.

### Changed
- `CMakeLists.txt` — Qt is now optional. With Qt: vocabulary library,
  adapters, and smoke test build as before. Without Qt: the
  arbitrator core and its tests still build and pass (verified both
  configurations, 2026-12-29).
- `ARBITRATOR-DESIGN.md` — status DRAFT / API LOCK HELD → LOCKED
  for v0; T10 row resolved. The draft text is kept as the record.

### Notes
- Built under Robert's go-ahead of 2026-12-29 ("omniinput go ahead
  approve"), re-affirming the 2026-12-16 approval that was never
  executed. M0 sources remain byte-identical bcs extracts.

## [0.1.0] — 2026-12-18

### Added
- `CMakeLists.txt` — static library target for the extracted vocabulary
  (requires Qt6 or Qt5 Core) plus a CTest smoke test.
- `tests/smoke.cpp` — owner/token construction, validity, capability,
  ownership, scope, modality, and active-flag checks.
- `VISION.md`, `CHANGELOG.md`, `VERSION.md` (builder prompt §5 core docs).
- `BUILDER-PROMPT.md` / `prompts.txt` — canonical builder prompt, adopted
  lineage v1 → v2 → **v3** (One UI by Default, 13,446 bytes,
  SHA-256 `33c2adec…f2340`).
- `ARBITRATOR-DESIGN.md` — offline arbitrator v0 design draft (API unlocked
  pending multi-model consensus).

### Notes
- M0 sources (`btkinputowner.*`, `btkfocustoken.*`) remain byte-identical
  bcs extracts @ `bc47926a`.
