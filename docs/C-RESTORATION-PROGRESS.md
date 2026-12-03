# Restoration status

Current checkpoint: 2D line/text rendering
(2026-12-03, Europe/Belgrade). Restoration is active.

## Measured coverage

| Category | Code-bearing bytes |
| --- | ---: |
| Compiler-generated C, lower bound | 161,698 |
| Guarded instruction replacements, upper bound | 48,032 |
| Verified inline assembly | 3,131 |
| Inline-containing code not yet classified | 56 |
| Assembly source, upper bound | 2,612 |
| Pinned engine/library code not yet attributed | 298,391 |
| Whole denominator | 513,920 |

Remaining assembly **<=68.5364%**, including inline, guards and unattributed
objects. The denominator excludes 2,229 verified C data bytes but can still
include embedded data/alignment. Registered pinned-object replacements total
23,554 bytes; registration as C does not make guarded bytes compiler-generated.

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
- Latest sources: `drawline256` and `printext256`. Clipping, palette lookup,
  glyph placement and remaining guards are indexed in
  [C-REWRITE-ATTEMPTS.md](C-REWRITE-ATTEMPTS.md).

Scratch evidence is local and ignored: `work/engine-2d-draw-probe/` contains the
latest frozen rows, host checks, acceptance, attribution and CI receipt.
Earlier scratch directories are indexed in the research notes. Git history
before this documentation cleanup retains the full chronological logs.

## Estimate checkpoints

Keep only the baseline and recent comparable measurements. Time is active goal
seconds, excluding requested pauses; these are historical checkpoints, not
current elapsed wall time.

| Checkpoint | Active seconds | Compiler bytes | Projected hours remaining |
| --- | ---: | ---: | ---: |
| Reaudited baseline | 134 | 1,993 | - |
| `d2d6ba8` visibility/wall ordering | 94,115 | 161,636 | 57.6 |
| 2D line/text rendering | 95,868 | 161,698 | 58.6 |

Projection: `(513920 - C) * (seconds - 134) / (C - 1993) / 3600`.
It extrapolates the cumulative measured rate through the entire remaining scope;
irreducible assembly and harder routines make it approximate. Recompute after
accepted code changes; documentation edits do not change coverage.
