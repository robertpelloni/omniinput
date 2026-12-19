# Changelog

All notable changes to this project are documented here.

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
