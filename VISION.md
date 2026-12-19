# OmniInput — Vision

Generic multi-user input ownership primitives: a vocabulary for local and
networked collaborative input.

## Why

GUI toolkits assume one implicit focus owner. Collaborative and multi-device
input needs an explicit model of *who* owns *which* input capability on *which*
surface, with inspectable arbitration when claims compete.

## What this repo is

- **M0 (done):** `BtkInputOwner` and `BtkFocusToken` — owner vocabulary
  (identity, devices, capabilities, priority, local/collaborative) and
  owner-scoped focus tokens (surface scope, modality policy, priority,
  active flag). Extracted byte-identical from bcs `src/core/kernel/`.
- **M1 (next):** host-toolkit-neutral arbitrator that resolves competing
  owner/token claims into a routing decision with full loss reasons.
- **M3:** Qt-free port of the vocabulary once the arbitrator is the real
  consumer.

## Non-goals

- Rewriting the extracted M0 types in place (they are the reference vocabulary).
- Network/remote owner lifecycle (M4) and bcs event-delivery adapters (M5)
  until M1 is locked and shipped.
