# Restoration status

Current checkpoint: boundary adjustment
(2026-12-03, Europe/Belgrade). Restoration is active.

## Measured coverage

| Category | Code-bearing bytes |
| --- | ---: |
| Compiler-generated C, lower bound | 163,853 |
| Guarded instruction replacements, upper bound | 54,679 |
| Verified inline assembly | 3,502 |
| Inline-containing code not yet classified | 56 |
| Assembly source, upper bound | 2,612 |
| Pinned engine/library code not yet attributed | 289,218 |
| Whole denominator | 513,920 |

Remaining assembly **<=68.1171%**, including inline, guards and unattributed
objects. The denominator excludes 2,229 verified C data bytes but can still
include embedded data/alignment. Registered pinned-object replacements total
32,727 bytes; registration as C does not make guarded bytes compiler-generated.

Acceptance commands and attribution definitions are in [EXACT-BUILD.md](EXACT-BUILD.md);
image layout and hashes are in [RDH.md](RDH.md).

## Resume points

- Continue ENGINE/A and pinned library restoration; their remaining code
  dominates coverage. Use the pinned NBlood/Redneck-Rampage-RE reference.
- Reduce existing guards and inline primitives as well as adding new C spans.
  High-cost candidates include runtime interpreter, overhead map, player/actor
  movement, handle-tree deletion, cache transfers and allocation.
- Small shared-frame remnants need context-aware compilation, not independent
  function replacements: `mc_log_detail`, `mc_slow_active`, `mc_tree_first`.
- Boundary adjustment uses wrapped 32-bit products; preserve cached clip-line
  geometry when output pointers alias it.

Local evidence: `work/engine-keepaway-probe/` (ignored).

## Estimate checkpoints

Time is active goal seconds, excluding requested pauses.

| Checkpoint | Active seconds | Compiler bytes | Projected hours remaining |
| --- | ---: | ---: | ---: |
| Reaudited baseline | 134 | 1,993 | - |
| `8617c67` point rotation | 108,111 | 163,784 | 64.9 |
| Boundary adjustment | 108,916 | 163,853 | 65.4 |

Projection: `(513920 - C) * (seconds - 134) / (C - 1993) / 3600`.
It extrapolates the cumulative measured rate through the entire remaining scope;
irreducible assembly and harder routines make it approximate. Recompute after
accepted code changes; documentation edits do not change coverage.
