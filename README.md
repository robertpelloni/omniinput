# OmniInput

## Status — Dec 29, 2026

**PAUSED — paused by declaration.** This project's fleet tab is one of the eight paused by declaration (Dec 2026). The extraction recorded below is complete and verified (Dec 16, 2026); the project is not under active development. Paused is a declared state, not abandonment.
**Open item, stated plainly:** the input arbitrator — the first real development task named below — was approved on Dec 16, 2026 and has not been built; its go-ahead is still Robert's to give. Until then this repository holds the ownership/focus vocabulary only, exactly as the honest scope note below describes.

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

The two types depend only on QtCore basics (QString, QStringList,
QFlags) as extracted. Porting the vocabulary to a Qt-free or other
toolkit form is ordinary future work for this repo, not done at split.

## Honest scope note

Arbitration — actually resolving competing owners/tokens in an event
routing layer — does **not** exist as code yet, here or in bcs. The
focus-token header states the design intent ("owner-scoped focus
tokens that can later drive arbitration in the GUI event routing
layer"); bcs additionally wires owner-scoped modality and focus
diagnostics through its QApplication layer, which is toolkit-specific
and stayed in bcs. What split out is the vocabulary the arbitration
would operate on. Building the arbitrator against this vocabulary,
host-toolkit-neutrally, is this project's first real development task.
