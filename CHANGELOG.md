# Changelog

All notable changes to this project are documented here.

## [0.1.0] — 2026-12-18

### Added
- `CMakeLists.txt` — static library target for the extracted vocabulary
  (requires Qt6 or Qt5 Core) plus a CTest smoke test.
- `tests/smoke.cpp` — owner/token construction, validity, capability,
  ownership, scope, modality, and active-flag checks.
- `VISION.md`, `CHANGELOG.md`, `VERSION.md` (builder prompt §5 core docs).
- `BUILDER-PROMPT.md` / `prompts.txt` — canonical builder prompt v2
  (13,170 bytes, SHA-256 `eadb1ac0…3c14e04`).
- `ARBITRATOR-DESIGN.md` — offline arbitrator v0 design draft (API unlocked
  pending multi-model consensus).

### Notes
- M0 sources (`btkinputowner.*`, `btkfocustoken.*`) remain byte-identical
  bcs extracts @ `bc47926a`.
