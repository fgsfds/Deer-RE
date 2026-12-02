# C rewrite attempts and byte mismatches

This log records rejected translations and the evidence to carry into a retry.
Keep failed C candidates out of the build until their emitted bytes and
relocations match the pinned executable.

## `code_5d849` state update â€” resolved

The original span is 96 bytes. With `/of+`, Watcom emitted 88 bytes: the frame
layout matched, but optimization reduced the original `sete` / `movzx` / `test`
boolean sequence to a two-byte conditional branch. `/od` was not a solution;
it emitted 98 bytes and added saved registers and stack allocation. A raw byte
comparison also showed that the two Pascal parameters were assigned to the
opposite source variables than the initial C draft assumed.

The C source now expresses the state updates in the observed parameter order.
The build's code patches restore the original boolean sequence, branch
displacement, and `push 0` argument encoding. The compiled span then matched
all 96 target bytes and its relocation set, and the full executable hash
passed. See `src/code_5d849.c` and `tools/verify_control.py`.

## `code_5d8a9` wrapper â€” resolved

The 35-byte Pascal wrapper calls `code_5d849` and conditionally stores its
first argument. Watcom initially emitted 37 bytes: it loaded both stack
arguments into registers before pushing them, while the original pushes
directly from `[ebp+0x10]` and `[ebp+0x0c]`. `#pragma aux ... parm routine []`
did not remove those moves, so that trial was dropped. A narrow code patch
converts the two load/push pairs to the original memory pushes. The span then
matched the original, including its relative call and two data fixups; the
complete executable hash passed. See `src/code_5d8a9.c`.

## `code_88d83` diagnostic counter â€” resolved

The original 35-byte routine increments a counter and, on its first call,
invokes a variadic logger with a code-segment argument. The first C output was
40 bytes: Watcom saved `ECX` and `EDX`, and encoded the segment argument as
`push 0`. The verifier's narrow code patches remove those saves, adjust the
short branch, and change that push to `push cs`. The span now matches the
original bytes and fixups. Comparing the raw CODE section exposed both the
calling-convention difference and the required segment value; see
`src/code_88d83.c` and `tools/verify_control.py`.

## `code_5d8cc` variadic formatter â€” resolved

The first C output was 161 bytes and lacked the original EBP frame; even with
`/of+`, Watcom emitted 158 bytes, cached the first argument in `EDI`, used a
different local layout, and saved fewer registers. The target passes one
helper's arguments in `EAX`/`EDX`/`EBX`, while several other helpers use
Pascal stack arguments. A volatile variadic cursor preserved the target's
cursor store order. Small CODE patches then restored the saved-register order,
direct stack pushes, local offsets, result registers, and branch distances.
The patcher also needed explicit relocation-offset remaps for direct absolute
memory pushes. The final 167-byte span matched the target and its three data
fixups exactly. See `src/code_5d8cc.c` and `tools/verify_control.py`.

## `code_629c5` initializer â€” resolved

The original 152-byte range begins with a 16-byte repeated data pattern, so
that prefix stays in assembly while the 136-byte initializer is C. Watcom's
first output added three register saves, reordered two register loads, and
implemented the zero stores through registers. The original directly stores
immediates. Targeted patches restore the original instruction order and
stores; external symbols retain address fixups for the pointer arguments.
The C body then matched all 136 bytes and its 16 relocations, and the complete
executable hash passed. See `src/code_629c5.c` and `tools/verify_control.py`.

## `code_88e27` variadic log wrapper â€” resolved

The 40-byte wrapper uses two scope calls, a Pascal helper, a cdecl helper, and
the existing variadic logger. Watcom initially emitted 43 bytes because it
saved `ECX` and `EDX`, and it cleaned the cdecl helper's argument before the
logger call. The original lets the logger's 12-byte cleanup cover both sets
of arguments. Marking the wrapper's clobbered registers and removing that
intermediate cleanup reproduced the original 40 bytes and string relocation.
See `src/code_88e27.c` and `tools/verify_control.py`.

## `code_88da6` diagnostic-state wrapper â€” resolved

The first build draft declared the 16-bit return helper as `int` while asking
Watcom for `value [ax]`; it rejected that mismatch with E1121. Declaring its
return as `short` matched the helper's `movsx eax, ax` behavior. The compiler
then omitted the target's EBP frame until `/of+` was enabled. A compact
boolean expression evaluated the state bytes in a different order, so explicit
early branches were needed to preserve the target's short-circuit order.
Watcom also reused `BL` for both the active flag and the increment amount,
changing the flag store, counter increment, and comparison encodings. Narrow
patches restore those instructions and their relocation offsets. The final
129-byte span matched all target bytes and fixups; the first remaining byte
mismatch was the branch at span offset `0x27` (`0x4e` emitted, `0x4d`
expected). Correcting that displacement made the span exact. The full pinned
executable hash then passed. See `src/code_88da6.c` and
`tools/verify_control.py`.

## `code_75f93` heap-state check â€” resolved

The first C draft did not preserve the EBP frame and saved ESI instead of the
target's callee-saved EBX. `/of+` restored the frame; listing ESI as clobbered
while leaving EBX preserved made the register contract match. An early-goto
draft moved the `-1` return to the end of the routine and changed the initial
branch shape, so direct returns are needed to keep that path at the target's
early location.

Watcom zeroed the stack record through registers, while the target uses
immediate stores. It also materialized `address - 4` in temporary registers
inside the scan loop. Narrow code patches restore the immediate stores, form
the address in EBX before the loop, and replace the redundant load/LEA/compare
sequence with the target's direct memory compare. Returning DS as a C `uint16`
emitted `66 8c d8`; the target's `8c d8` writes the selector to EAX, so the
prefix is removed. The first C relocation for `nheapwal` also used the absolute
address as an object offset, adding `0x10000`; object 1 requires the
base-relative offset `0x76b0a` for address `0x86b0a`. After correcting that
binding, byte comparison isolated seven short-branch displacements and one
forward jump that differed. Patching those displacements yielded an exact
93-byte span and fixup set. See `src/code_75f93.c` and
`tools/verify_control.py`.

## Earlier rejected candidates â€” retry diagnostics incomplete

Direct C candidates for `setup_mouse` (712 bytes), `config_defaults` (148
bytes), and `read_save_names` (196 bytes) failed exact byte comparison and
were discarded; their candidate sources and first differing offsets were not
retained. The assembly remains authoritative. Do not treat the clues below as
confirmed causes for the original drafts; capture and record the first byte
and relocation mismatch on any further retry.

- `setup_mouse`: it uses lookup macros and several register-argument helpers.
  The target enters with the `EAX` argument copied to `EDI`, has a 0xa8-byte
  local frame, and makes calls with live values in `EAX`/`EBX`/`EDX`. The
  lookup macros also produce conditional branches into labels inside the
  function. Split out smaller helper-sized ranges first; verify register
  arguments, stack cleanup, and branch distances before attempting the whole
  function. The old draft's emitted bytes and first mismatch were not kept,
  so these are assembly-derived retry clues, not a diagnosis of that draft.
- `config_defaults`: it mixes word/dword setup with byte stores through `AH`.
  Preserve each store width and the initialization order; C integer promotions
  can change the encoding. A later instrumented retry with `/of+` emitted 143
  bytes including the three-byte padding, versus the 148-byte target. It saved
  only `EBX` and `EDX`; the original also saves `ECX` and `EDI` and keeps the
  `192`, `128`, and `8` values in registers, while the C draft used immediate
  stores. Register-qualified locals did not change that output. This is a
  code-generation mismatch, not yet a corrected translation.
- `read_save_names`: it calls helpers through registers and derives a slot
  index with a dword load from `[ebp-0x1a]`, arithmetic shift by 16, and
  multiply by 22. The dword load overlaps the 16-bit slot local and adjacent
  stack data; replacing it with a clean `uint16_t` load changes the machine
  code and potentially the observed calculation. Preserve that exact load
  width and slot calculation, plus the `EAX`/`ECX`/`EDX`/`EBX` helper argument
  assignments. The old draft's emitted bytes and first mismatch were not
  kept, so these are assembly-derived retry clues, not a diagnosis of that
  draft.

## `get_inc_angle` retry â€” resolved to C

The 84-byte routine at `0x19ff0` corresponds semantically to
`getincangle` in NBlood's `gamedef1.c`, but the first C draft declared a
16-bit return while requesting `value [eax]`. Watcom 10.5 rejected it with
E1121 (invalid return register). The assembly returns the final 32-bit EAX
value, so changing the C result type to `int` fixed that declaration error.

Using the repository's exact Watcom command (`/4r /s /or /of+ /bt=dos`),
short-argument drafts first emitted `and ah,7` where the target copies EAX to
EBX and masks BH. Changing both parameters to `int` emitted an immediate
mask (`and eax,0x7ff`) instead of the target's saved-register setup. These
trials show that the custom EAX/EDX arguments and narrow masks drive register
selection; changing C types alone does not reproduce the target's choices.

The accepted C implementation uses short arguments, an `int` return in EAX,
and ten documented codegen patches. The patches restore the target's EBX/BH
register path, comparison encodings, branch displacement, and final
arithmetic sequence. Watcom's unpatched function was 85 bytes, while the
patched code plus its one-byte NOP is exactly 84 bytes. The span has no
fixups. `verify_control.py` now verifies the C span at `0x19ff0`, and the
following assembly starts at `0x1a044`. See `src/get_inc_angle.c` and
`tools/verify_control.py`.

## `do_move_things` upstream transplant â€” rejected before code generation

The 1,412-byte Deer routine at `0x19650` resembles `domovethings` in
NBlood's `game9.c`, but a direct upstream-body transplant would not preserve
Deer's behavior. Deer calls `update_target_clock` before the body, toggles a
byte at `0x972e` instead of incrementing upstream's `everyothertime`, and
uses a single conditional call at `0x2a0f0` in the per-player loop where
upstream separates `cheatkeys`, `processinput`, and `checksectors`. Deer also
uses `CORRECT_PREDICTED_MOVEMENT`; upstream calls
`fakedomovethingscorrect`. The periodic update calls likewise do not line up
one-for-one. These observations come from comparing Deer assembly with the
upstream C source, not from a failed compiler run. Clue for a later attempt:
resolve the `0x2a0f0` call and the periodic helper equivalences first, then
port Deer control flow and absolute state accesses rather than copying the
upstream body. No candidate C was added.

## `get_global_z` C translation â€” rejected, byte comparison measured

The 648-byte routine at `0x1a0b8` matches upstream `getglobalz(short i)`
semantically, including its branch order and the `getzrange`, `badguy`, and
`ssp` register conventions. A standalone C draft used explicit Deer table
layouts and those helper pragmas. With `/4r /s /or /of+ /bt=dos`, Watcom
generated 484 bytes. The first byte mismatch was at span offset `0x0b`: the
target starts `89 c7 0f bf d8` (copy EAX to EDI, then sign-extend AX to EBX),
while the draft starts `50 6b c0 2c` (push EAX, then multiply the index by
44). Its 15 resolved absolute data fixups also fall at different sites from
the target's 17. The prologue and 16-byte local frame did match after `/of+`.

Retry clues: the target keeps the short input index in EDI and uses EBX to
form the 44-byte sprite stride; the draft spills the argument and uses an
immediate multiply. Declaring the input as either `short` or `int`, marking
it `register`, and changing `parm [eax]` to `parm nomemory [eax]` did not
change that allocation. The source's explicit table-field aliases also did
not reproduce all target relocation sites. The candidate C, table split, and
metadata edits were removed, so the original assembly remains authoritative.

## Recording the next failed attempt

Before discarding a candidate, record the function and source revision, exact
compiler options, generated length, first differing CODE offset (expected and
actual bytes), and relocation differences. Keep the unaccepted C source out of
the build, but preserve a small diff or diagnostic excerpt here. Then add
evidence-backed clues: whether the first mismatch is in the prologue, an
argument load, an immediate width, a branch displacement, a call fixup, or
stack cleanup. Mark inferences as hypotheses until confirmed by another
byte comparison. This prevents speculative ABI explanations from being
mistaken for measured causes.

## Upstream production flags on remaining large patched spans

A bounded /4r /s /or /of+ /5r /otexan /bt=dos trial did not remove these
patch sets. code_5d8cc emitted 158 bytes and its first relocation-set difference
was at 0x5d8e1, an extra data binding to object 3 offset 0xb71f.
get_inc_angle emitted 89 bytes against 84, differing from offset zero.
code_629c5 emitted 148 bytes and lacked the expected relocation at 0x629cd.
These trials do not justify changing their accepted flags. Next isolate the
specific frame or allocation difference for each routine before widening
compiler options again.

## Setup reader at 0x10e08 — resolved

The complete CONFIG_ReadSetup adaptation now matches 1,859 instruction bytes
and 230 LE fixups with /4r /s /or /of+ /5r /otexan /zp1 /bt=dos. The separate
NOP preserves alignment. The original 1,858-byte C body differed only in the
name-option argv setup after declaring LOAD_SCRIPT's actual EAX-only clobber
and expressing append-extension arguments in destination/source order.

A guarded 27-to-28-byte adjustment restores EDX index/EAX argv allocation,
the short branch length, and two operand sites. The compiler-generated
macro literal and six switch slots are guarded and bound to existing data;
slot targets include the one-byte adjustment. The full production image
passes exact verification. Source and probe history remain under ignored
work/read-setup-probe/.

## 3D sound panning at 0x2c1e8 — resolved with guarded allocation adjustment

The adapted upstream body with /4r /s /or /of+ /5r /otexan /zp1 /bt=dos
emits 767 bytes instead of 771. Its first meaningful allocation mismatch is
a missing EDX distance copy at offset 0x163, followed by ECX sprite traversal
where Deer uses EAX. The rest of the function matches after placement shifts.
Twelve divider input/clobber variants and eight angle/distance helper variants
did not remove the mismatch. An empty EDX identity also changed the frame and
broader allocation, so it was rejected.

One guarded 89-to-93-byte setup patch and four crossing-branch adjustments
preserve six operand identities and the exact 38 loader fixups. The complete
executable qualifies. Ten divscale14 inline bytes remain: both __int64 and
long long probes are rejected by pinned Watcom 10.5. A future attempt should
isolate the temporary distance lifetime before changing the accepted frame
or adding wider patches. Full probes are under work/sound-control-probe/.

## Non-positional playback at 0x2be3c — resolved with guarded pitch allocation

The first C draft with /4r /s /or /of+ /5r /otexan /zp1 /bt=dos emitted
565 bytes against 600. Its initial short subtraction was also semantically
wrong for endpoints more than 32,767 apart: the difference must be computed
and made absolute in 32 bits before narrowing. Correcting that expression
emitted 566 bytes. The upstream FX header's unsigned-long callback type then
changed allocation substantially; signed-int callback declarations are not
interchangeable for exact Watcom output despite identical physical width.

C abs/labs intrinsics, upstream inline klabs, local-name/type variants,
qualifiers, argument-order variants and ABI constraints were measured. The
accepted C-only body uses empty EDX endpoint/EAX difference identities and
emits 608 bytes. A guarded frame adjustment, 104-to-96-byte pitch replacement,
seven crossing branches and three stack-slot changes qualify all 600 bytes
and 25 fixups. Two pitch-array operands and two random-call operands follow
explicit remaps. No inline instructions were retained. Attribution credits
448 compiler bytes and counts 152 replacement bytes conservatively.

A future retry should reproduce the saved 32-bit pitch-start value before
the absolute difference and division without perturbing the loop-index slot.
The actual unsigned-long callback signature must remain. Full evidence is
under work/play-sound-probe/; the complete production executable qualifies.

## Positional playback at 0x2b7a4 — resolved with guarded frame/owner changes

The first complete C draft emitted 1,677 bytes against 1,662 instruction bytes
with /4r /s /or /of+ /5r /otexan /zp1 /bt=dos. The first frame mismatch was at
offset 0x7: 0x2c allocated versus 0x34 expected. Main mismatches were pitch
input/register allocation, packed local slots, and redundant owner-count loads.
Empty input-register identities, volatile pitch storage and cached owner
pointers were measured. Ordinary C variants required broader replacements.

The upstream klabs helper with an explicit EAX-only clobber produces the
correct frame size and a 1,670-byte body. Omitting that clobber adds GS saves.
A static C helper emits a separate 16-byte function; __inline and _inline are
rejected by the pinned compiler. The accepted body retains 16 helper bytes
including divscale14, and uses 163 guarded replacement bytes. Sixteen patches
preserve 79 LE fixups. The eight-byte owner contraction explicitly maps four
operands and removes one proven-identical duplicate count read.

A future retry should reproduce the EDX pitch-array index with AX start/DX
end loading, and the single owner-count read, while retaining the accepted
local lifetimes. Preserve cx reuse for pitch range before visibility and
angle calculations; correcting that apparent bug would change Deer behavior.
Full disassembly, ABI probes and patch qualification are under ignored
work/xyz-sound-probe/. The complete production image qualifies.

## Viewport and tile-cache helpers — resolved with guarded allocation/template changes

The nine neighboring helpers match directly with /4r /s /or /of+ /5r
/otexan /zp1 /bt=dos. The first viewport draft emitted 361 bytes against 363;
its first meaningful difference was in the screen-size maximum at offset
0x46. Twelve maximum/register-identity variants and three packed-settings
variants were measured. The selected premap.c maximum expression and measured
settings aggregate emit 363 bytes. Six guarded instruction groups, 58 bytes
total, preserve five moved operands and qualify all 20 fixups. Three scale
bodies retain twelve inline bytes. A later retry should reproduce EBX zero
and EDI x1 lifetime without caching the screen-size field in EDI.

The cache loop with intrinsic memset emits 117 bytes against 165. Its first
difference is xor AL versus xor EAX at offset 0x5c, followed by the shorter
compiler clear. A guarded 15-to-63-byte clear-template replacement preserves
the original 1,152-byte operation and has no internal relocations. All three
routine fixups remain unchanged. Full-image acceptance qualifies both spans.
Source and disassembly probes remain under work/level-helpers-probe/.

## 2026-12-01 player resets and reduced sprite caching

- Watcom 10.5 `/of+ /5r /otexan /zp1`: premap.c resetweapons and
  resetinventory adapt directly to Deer's measured packed player/settings
  fields. First probes match all 241/491 bytes and their 1/12 LE operands.
- Stat reset: explicit scalar stores initially emit 1,408 bytes instead of
  1,348, using immediate zero byte/dword stores. Chained assignments introduce
  aliased reloads. Empty AH/BL/ECX identities with zero-valued C locals restore
  the original size without inline instructions. Six guarded replacements
  (115 bytes) retain original scheduling, register allocation and all six
  operands within changed regions. Remaining 1,233 bytes are compiler output.
  Scratch: `work/player-reset-probe/` (stats, locals, constraint and qualify
  probes). Preserve Deer's measured current-weapon/kickback stores when
  comparing with the upstream conditional weapon check.
- Four-case sprite cache: ordinary bitwise C emits 259 bytes, with a redundant
  final BL-to-CL copy and resulting exit-branch deltas. An empty BL mask
  identity only on the last case restores 257 bytes and every original branch;
  one five-byte shift/address scheduling swap qualifies the final code. Applying
  the identity to every case needlessly changes all four scheduling sites.
- Six routines qualify at 2,361 bytes / 46 LE sites. Full production executable
  and fixups match the pinned hash; 20 regressions pass. No gameplay smoke.

## 2026-12-01 pre-level player reset

- Watcom 10.5 `/of+ /5r /otexan /zp1`: resetprestat adapted from premap.c
  emits 924 bytes versus 917. Measured types matter: constant visibility is
  at settings +271; animatecnt is 32-bit, while pause_on is 16-bit and
  parallaxtype is 8-bit. Keep the queue amount cached and reproduce both
  original writes around the reset calls.
- Global initialization is the main mismatch: clear ordering and register
  choices differ across independent globals, including redundant zeroing.
  Imposing six EAX/EBX/EDI/AH/BL empty constraints introduces spills and
  worsens allocation; the unconstrained candidate is preferable. Six unique
  guarded patterns qualify it with 241 replacement bytes and 26 absolute
  operand maps. Relative weapon/inventory calls link correctly after the
  six-byte global-clear contraction and one-byte multiplayer-load contraction.
- All 917 bytes and 43 LE sites match, with 676 compiler bytes and no inline
  instructions. Full production SHA/fixup gate and 20 regressions pass.
  Scratch and variant evidence: `work/prelevel-probe/`.

## 2026-12-01 main level initialization

- Watcom 10.5 `/of+ /5r /otexan /zp1`: premap.c prelevel adapts to Deer's
  stripped loops and measured packed records. First candidate keeps mode in
  EBX and perturbs the loop allocation. A volatile local puts mode at EBP-24,
  reproducing the original frame and nearly all loop instructions.
- Sprite records need six bytes between palette and sector, giving stride 44.
  Preserve the original signed high-word reads at camera, animation-count and
  mirror-sector bases rather than rebinding operands to nearby short symbols.
- An empty ESI identity for the player index eliminates the 33-byte prologue
  mismatch. A preserved EDI zero adds five bytes and changes global allocation;
  retain only the ESI identity, which emits no instructions.
- Intrinsic memset emits compact REP word/byte clears. Three guarded expansions
  retain the original aligned templates and adjacent initialization/loop setup.
  A fourth guard retains global clears around reset_pre_stats; maps include
  its relative operand 6 -> 12 with independent call-target validation. All
  four patches total 357 bytes, with 19 maps (18 absolute and one relative).
- Full 1,005-byte routine and 60 LE sites qualify; 648 compiler bytes, no inline
  instructions. Production executable/fixup SHA gate and 20 regressions pass.
  Evidence: `work/level-init-probe/`.

## 2026-12-01 new-game and palette remaps

- Watcom 10.5 `/of+ /5r /otexan /zp1`: newgame from premap.c adapts directly
  to measured player/settings fields: exact 373 bytes / 26 LE operands.
- Palette-remap first probe uses a volatile loop index and overly narrow
  helper clobbers, perturbing every table loop and removing repeated argument
  setup. Use ordinary int j; read_game_file clobbers EAX/EBX/EDX, make_lookup
  clobbers EAX/EBX/ECX/EDX. This reproduces all 816 bytes / 18 LE sites without
  patches, inline instructions or explicit stack constraints.
- Frag clear: original player frag loop is exact, intrinsic memset is shorter.
  One guarded 15-to-63-byte clear expansion qualifies the complete 123 bytes.
- Timer reset: AH=1 hoists before the seven zero stores. Empty AH identity has
  no effect; remove it. A unique zero-prefix contraction and a final-store
  expansion relocate that move with 22 replacement bytes and three explicit
  operand maps. All 62 bytes / 8 LE sites qualify. Both sound notices are exact.
- When splitting NASM spans, discard a next-function label preceding its first
  instruction and export aliases for calls to routines moved into other spans.
  Preserve the shared network exit at the existing 0x2d729 epilogue.
- Six routines, 1,410 bytes / 57 LE sites: 1,325 compiler bytes, 85 patch bytes,
  no inline. Full production executable/fixup SHA gate and 20 regressions pass.
  Evidence: `work/entry-helpers-probe/`.

## 2026-12-01 multiplayer wait and checksum

- Watcom 10.5 `/of+ /5r /otexan /zp1`: send_packet modifies EAX/EBX/EDX,
  preserving the connection iterator in ECX. Explicit entry-tested do loops
  recover the original shapes; packed-player volatile reloads retain the
  per-iteration comparison. Ready-byte volatility causes an extra read before
  the memory increment; use an ordinary byte array and an empty memory barrier
  after the increment instead. That barrier emits no instructions.
- Wait C emits 201 bytes. Three unique guards retain the original inline abort
  epilogue and two conditional exits to the shared 0x2d729 epilogue, qualifying
  all 203 bytes / 17 LE sites. The scratch qualifier decodes and checks both
  cross-span branch targets explicitly. Replacement attribution is 40 bytes.
- Checksum: an empty ECX identity retains the initial clock read. The remaining
  seven-byte guard encodes packet ID 9 as the original immediate memory store,
  with its absolute operand moved explicitly. All 202 bytes / 17 LE sites
  qualify. Relative send/get calls relink after the one-byte contraction.
- Full production executable/fixup SHA gate and 20 regressions pass. Combined
  gain is 358 compiler bytes, 47 guarded bytes and no inline instructions.
  Evidence: `work/network-level-probe/`.

## 2026-12-01 level tiles and loading screens

- Watcom 10.5 `/of+ /5r /otexan /zp1`: cacheit initially emits 408 versus
  426 bytes with macro-expanded tile arguments. An empty EAX-to-AX argument
  identity gives 430 bytes, introducing CWDE before each call. Use AX-to-AX
  instead: 426 bytes, with only EBX/EDX and EAX/EDX index choices differing.
  Two empty integer identities bind overlay/floor indices to EBX and the
  sector-list index to EAX. All 426 bytes / 30 LE sites then match, with no
  patches or inline instructions. Preserve the duplicated wall guard and its
  outer overlay-skipping behavior.
- dofrontscreens adapts directly using measured player palette and settings
  offsets, the Deer screen-drawing helper, five pinned messages and the 33-byte
  level-name stride. Exact 447 bytes / 23 LE sites on the first probe, without
  patches or inline instructions.
- Full production executable/fixup SHA gate and 20 regressions pass; combined
  gain 873 compiler bytes. Evidence: `work/level-cache-probe/`.

## 2026-12-01 main level-entry transition

- Watcom 10.5 `/of+ /5r /otexan /zp1`: the measured player/settings layouts,
  register helpers, Pascal debug-location call and cdecl formatter reproduce
  the first 479 bytes of enterlevel immediately. Preserve debug lines and the
  original normal-path *7 versus error-path *8 level-file index.
- A ternary for restart/demo mode introduces a different branch shape. Use
  the reference's explicit nested if/else: remaining non-clear code is almost
  entirely exact. Extra EDX/ESI/CL zero constraints perturb allocation broadly
  and are rejected. Retain only an empty EBX identity for the connection-list
  index, with the interpolation count correctly declared as int.
- Two intrinsic clears emit shorter templates. Three unique guarded patches
  retain those templates and final clock/ready ordering: 203 replacement bytes,
  eleven operand maps (ten absolute and one relative). The qualifier decodes
  the clear_frags relative call target before linking. All 1,514 bytes / 140 LE
  sites match; 1,311 compiler bytes and no inline instructions.
- Split clear_fifo and all trailing alignment/object padding into explicit
  registered spans. FIFO remains assembly for the next restoration pass.
- Full production executable/fixup SHA gate and 20 regressions pass.
  Evidence: `work/entry-state-probe/`.

## 2026-12-01 input FIFO reset and clear intrinsics

- Watcom 10.5 `/of+ /5r /otexan /zp1`: clearfifo state stores and signed
  connection-list traversal match directly. Six intrinsic memsets emit 283
  bytes versus the original 461, differing only in clear templates/count units.
- 386/486/Pentium /3r,/4r,/5r and /oi variants emit the identical word/byte
  clear. Compiler strings include internal .stosd symbols, but __STOSD and a
  .stosd external-name alias remain actual external calls; neither provides
  a usable intrinsic. A normal sixteen-word C loop emits scalar stores.
  Keep these probes as evidence before repeating clear-backend investigations.
- Five guarded expansions/contractions retain four aligned byte clears and
  both sixteen-dword kernels; the final two guards are combined because their
  unlinked single-buffer patterns are identical. All six affected absolute
  operands have explicit maps. Complete 461-byte body / 23 LE sites qualifies:
  147 compiler bytes, 314 retained replacement bytes, no inline instructions.
- Full production executable/fixup SHA gate and 20 regressions pass.
  Evidence: `work/fifo-probe/`.

## 2026-12-01 player-sprite reset

- Watcom 10.5 `/of+ /5r /otexan /zp1`: adapt premap.c resetpspritevars with
  player/status/sprite/origin/hit-state strides 1,571/116/44/16/71. The first
  candidate has the correct 1,369-byte length and differs only around player
  copying: the filename moves out of the loop and zero setup reorders.
- debug_copy must clobber ECX in addition to EAX/EBX/EDX. The wrapper's existing
  non-exact modify list allows its ECX argument register to change; describing
  only three exact clobbers incorrectly treats ECX as preserved. Correcting
  this gives an exact byte and relocation match without any other constraints.
- All cooperative seventeen-weapon snapshots, aim state, debug-copy line 0x335,
  spawn health/palette and position initialization qualify directly, including
  every frame slot. Removing unused reference-only temporaries leaves output
  unchanged in the final production build.
- Exact 1,369 bytes / 88 LE sites; all compiler generated, no patches or inline.
  Full production executable/fixup SHA gate and 20 regressions pass.
  Evidence: `work/player-spawn-probe/`.

## 2026-12-01 noise, fog and animation library

- Watcom 10.5 /of+ /5r /otexan /zp1: noise.c helpers and eleven ANIMLIB.C
  routines match directly after applying measured Deer layouts and ABI.
  Keep the packed 128-byte file header, six-byte page descriptors and
  animation-state offsets; preserve debug-copy lines 0x58/0x5a/0xf4/0x100.
- Fog initially emits 325 versus 331 bytes with plain-char RGB parameters.
  Watcom treats plain char as unsigned: signed char parameters reproduce
  the original dword loads and arithmetic shifts. Correct the same helper
  declaration in generate_sprite_remaps; existing constant colors are exact.
- All fourteen bodies total 1,580 compiler bytes, with no byte patches,
  register identities or inline instructions. Split 36 alignment bytes and
  retain the remaining 3,791-byte engine_bridge at 0x2f930. Full executable
  SHA/fixup gate and 20 regressions pass. Evidence: work/bridge-probe/.

## 2026-12-01 DPMI and multiplayer transport

- Watcom 10.5 /of+ /5r /otexan /zp1: MMULTI.C CRC, connection setup,
  packet send/retransmit/receive and timeout helpers all compile byte-exact
  on the first probe after applying Deer addresses and debug-copy metadata.
  The last double-packet copy uses capacity 576, not the common flags value 4.
- DPMI register union is 28 bytes, segment structure 12 bytes, memory-info
  structure 48 bytes. Direct __segment casts retain low pointer bits and
  are wrong for FP_SEG. Casting through a far pointer does not fix that.
  Consulted original Watcom i86.h: unsigned short FP_SEG(void __far *),
  with empty pragma aux = parm caller [eax dx] value [dx], supplies the
  correct compiler-generated DS reads and exact instruction scheduling.
  All nine DPMI routines qualify with no inline instruction bodies.
- Function-address bindings in dpmiInit are object 1 offsets 0x5012c,
  0x4fe60 and 0x51292, not those values minus 0x10000. The network delimiter
  initializer at 0x1fdf0 also belongs to object 1: matching raw operands
  alone misses this; complete relocation qualification catches it.
- Generic multifunction intrinsic memcpy emits 130 versus 103 bytes with
  different register setup and REPNE copy templates. The reference's
  two-byte REP MOVSD pragma gives all 103 bytes exactly. Account those two
  inline bytes separately; no byte patches. Total 27 bodies / 3,745 bytes /
  183 LE sites, with 3,743 compiler bytes and 46 retained padding bytes.
- Full production executable SHA/fixup gate and 20 regressions pass.
  Evidence: work/multi-probe/.

## 2026-12-01 text, timer and display routines

- Watcom 10.5 /of+ /5r /otexan /zp1: keep gametext and gametext2 in
  one compilation unit. All 635 bytes match, including the shared epilogue
  and one compiler-generated alignment byte. Splitting loses cross-function
  return sharing. Plain-char rotate_sprite shade parameters reproduce text
  zero extension; signed-char parameters add sign-extension instructions.
- A returned clock post-increment gives 24 bytes; a void callback with an
  ordinary clock gives 13. Declaring the clock volatile restores exactly
  18 bytes, including the original otherwise-unused read. All ten text/timer
  functions qualify directly with no patches or inline instructions.
- Display/quote layouts require cursectnum 0x29a and fta/ftq 0x2e4/0x2e6.
  Inventory returns short, not char: char narrows the return and gives 63
  versus 66 bytes. Display wrappers retain signed-char shades. Preserve
  __cdecl in the formatter pragma; otherwise its symbol/ABI changes.
- tics is exact except three independent print-argument setup instructions.
  /4r, /5r, /ot, /otexan, /oi, /otan and /otex retain the mismatch; /3r
  and /os also perturb division code. An empty comma-expression memory
  barrier has no effect. An empty EAX pointer identity perturbs division
  allocation and still fails to reorder the print setup. Keep a unique
  ten-byte guard: 8d45e46a01b9ebffffff -> b9ebffffff6a018d45e4. No fixup
  overlaps the guard. The other 32 display functions match directly.
- Full executable SHA/fixup gate and 20 regressions pass. Evidence:
  work/text-probe/ and work/display-probe/. Total compiler gain 3,560 bytes.

## 2026-12-01 sector lookup and camera/view

- Watcom 10.5 /of+ /5r /otexan /zp1: get_zs_of_slope's first argument
  must be int/long, not short. This restores all 341 update_sector_z bytes
  from an initial 365-byte candidate. Preserve the reference do/while wall
  traversal, including its original zero-wall behavior.
- Hit-state floorz/ceilingz are at 19/23 with a 71-byte stride. In room
  display, a direct min(max(ratio,0),65536) gives 1,072 versus 1,074 bytes.
  An empty fog-in-CX identity perturbs later interpolation allocation. An
  inner maximum-in-EDI identity fixes the compare but forces a redundant
  true-arm assignment; wrapping the result in an EDX identity retains it.
  Use an explicit ternary whose comparison alone binds EDI and whose true
  arm repeats the ordinary maximum expression; bind the final result EDX.
  The complete 1,074-byte body then matches without patches.
- C macro absolute values produce an 811-byte chase camera. Original
  PRAGMAS.H abs/mulscale/divscale helpers give 771 bytes, differing only in
  fifteen EBP-relative slot operands. int/long substitutions do not help.
  Moving the sprite declaration, reordering long/short declarations and
  moving nz initialization perturb other slots/code. An outer positive-sector
  branch gives 769 bytes and changes hit-wall scheduling. Empty identities
  for vx, vz, both, nz, sprite pointer and nz+sprite pointer give 762-777 bytes
  and fail. Retain the original negative-sector early return candidate.
- Fifteen ordered unique guards cover 67 bytes and change only fifteen
  displacement bytes. No OMF fixup or inline kernel overlaps them. Inline
  accounting verifies ten abs kernels, three mulscale16, two mulscale28 and
  one merged divscale16 in view (100 bytes); six mulscale16 in display_rooms
  (36); three scale kernels in draw_background (12). Compiler gain 2,166.
- Full executable SHA/fixup gate and 20 regressions pass. Evidence:
  work/view-probe/. Remaining stack-slot and inline reductions stay open.

## 2026-12-01 EGS and spawn

- Watcom 10.5 /of+ /5r /otexan /zp1: sprite/hit-state strides 44/71.
  EGS with short insert_sprite parameters/return and four clobbers gives
  603 versus 598 bytes. Preserving EBX gives 598 with swapped X/Z register
  allocation; preserving ECX as well gives 596. The correct explicit call
  is int insert_sprite(int,int), modify exact [eax ecx edx]: all 598 bytes
  and 36 LE sites match. A fully unprototyped declaration introduces a GS
  save/restore. Parameter or coordinate-use ESI/EDI identities add spills
  and fail. Keep the direct C implementation without those constraints.
- Spawn initially gives 2,121 versus 2,132 bytes. Engine status changes use
  default integer promotions; the game EGS prototype retains its thirteen
  measured parameters. Full-width EGS caller prototypes do not fix the
  allocation. /3r and /4r yield 1,802/1,945 bytes; /ot gives 2,146. int/long
  substitutions, register parameters, volatile cstat/palette variants and
  owner/index register identities all perturb other regions. Direct DI/DX
  status-bit constraints recover selected regions but upset global allocation.
- Copy the source parameter into local short j. This recovers the complete
  body with only tile/angle stack-slot permutation and prologue scheduling
  differences. Declaring j last in the original short-local list restores
  all stack slots. Moving it after all locals has the same result; changing
  the shell angle declaration order makes output worse. Reintroducing an
  SI identity or an explicit self ABI disturbs allocation. Retain ordinary
  local j=source and one six-byte prologue reorder guard:
  668955ec89c6 -> 89c6668955ec. No relocation overlaps it.
- Full production SHA/fixup gate and 20 regressions pass. Three routines,
  2,739 bytes, 141 LE sites, 2,733 compiler bytes, zero inline instructions.
  Evidence: work/spawn-probe/.

## 2026-12-01 sprite animation

- NBlood game5.c is the active template; retain only Deer-observed paths.
  Watcom 10.5 /of+ /5r /otexan /zp1. Initial 2,144 versus 2,164 bytes:
  the notice helper has two arguments, with ECX holding the hoisted loop
  counter. The first sign test is cstat bit 32768, not sprite Z. The shadow
  filter compares ceiling/floor slopes, not tile numbers.
- Reusing k for the hunting direction yields 2,158 bytes. A separate short
  daang recovers the original register allocation and all 2,164 bytes.
  Scoped/global locals and declaration-order probes leave only stack-slot
  permutations. Keeping bg first gives 46 differing displacement bytes.
  int/long substitutions and renamed locals are identical; int get_angle,
  register identities, volatile angle and expression/cast variants worsen
  output. No identities are retained in production.
- Retain 46 ordered unique operand guards, 207 conservative replacement
  bytes; two call operands keep explicit identity OMF maps. All changes are
  EBP displacements. No guard overlaps the six multiply/four absolute-value
  inline kernels (60 bytes). Seven compiler-generated dispatch words are
  separately checked and excluded from instruction attribution.
- Complete production SHA/fixup gate and 20 regressions pass. Unit has
  2,136 instruction bytes, 28 table bytes, 72 LE sites, 1,869 compiler bytes;
  12 trailing padding bytes remain separate. Evidence: work/animation-probe/.

## 2026-12-01 startup unit

- NBlood game7.c supplies printstr, compilecons, Startup and getnames.
  Watcom 10.5 /of+ /5r /otexan /zp1 matches eleven of thirteen bodies on
  the first probe. Deer-specific intro control flow matches all 586 bytes;
  get_names matches 427 bytes with a 1,571-byte player stride, aim offset
  0x55a, palette offset 0x56d, and seventeen-int weapon preference rows.
- set_game_defaults initially gives 83 versus 81 bytes: retain the original
  unused int argc/char **argv parameters so EDX is an argument register and
  does not acquire an extra save/restore pair. player_skill is 0xbffe7;
  m_player_skill is 0xbffd7. This recovers all bytes and nine LE sites.
- Startup initially gives 295 versus 297 bytes with CONTROL count/order
  differences. The 0x10 in ECX belongs to the later readiness memset, not
  a fourth CONTROL_Startup argument. Use the original three arguments,
  preserve ECX, and retain for(i=0;i<16;i++) player_ready[i]=0. Watcom emits
  __STOSB and hoists its count; all 297 bytes and 23 LE sites match. An
  invented two-argument clearing helper was discarded.
- All thirteen bodies qualify directly: 1,688 instruction bytes, 111 LE
  sites, no patches. The full-image gate caught zero-filled alignment that
  must instead retain LEA/NOP/MOV encodings; preserve the original 36-byte
  padding inventory. Complete production SHA/fixup gate and 20 regressions
  pass. Inline is REP STOSW (3) plus BIOS INT 10h (2); compiler gain 1,683.
  Evidence: work/startup-probe/.

## 2026-12-01 main loop

- NBlood game8.c is the main template. Watcom 10.5 /of+ /5r /otexan /zp1.
  All four Deer demo stubs match immediately. The main body initially gives
  1,708 versus 1,711 bytes, with title-position expression, player-mode
  register, smoothing expression and screenshot scheduling differences.
  Retain the reference todd/sixteen/trees assignment order for exact byte
  initialization scheduling.
- int/long locals and strlen return declarations do not improve output.
  Full-width or unprototyped text-writer arguments give 1,710; combining
  EOL/restart tests gives 1,681. Plain totalclock gives 1,679; making the old
  clock volatile gives 1,714. Retain volatile totalclock and the original
  min/max expression without extra volatility or expression guards.
- Volatile keyboard state recovers 1,711 bytes and all central differences.
  Use the real shared key_status array, Escape at 1 and F12 at 88. An empty
  ESI identity on argv recovers the original argc spill/argv lifetime and
  screenshot-filename hoist. All bytes and 136 main LE sites then match.
  Adding an EDI constraint for the screenshot worsens allocation and is not
  retained. No identity emits instructions and no byte patches are needed.
- Complete production SHA/fixup gate and 20 regressions pass. Five routines,
  1,781 instruction bytes, 140 LE sites, eleven retained padding bytes.
  BIOS INT 10h contributes two inline bytes; compiler gain 1,779. The strlen
  intrinsic is compiler-generated C. Evidence: work/main-probe/.

## 2026-12-01 playback and movement reconciliation

- NBlood game8.c supplies playback, moveloop and fakedomovethingscorrect.
  Watcom 10.5 /of+ /5r /otexan /zp1 matches the latter two bodies immediately:
  196/453 bytes, 18/35 LE sites. Use 1,571-byte player records and the
  observed position/view/jump/landing fields; FIFO inputs have ten bytes.
- Playback with foundemo=0 before RECHECK gives 578 versus 1,174 bytes:
  loop optimization eliminates demo branches. /ot gives 1,205; /od gives
  1,316; enabling /ol restores the shorter result. Other individual options,
  int/long declarations, explicit copy sizes and nominal pointer types do
  not recover the original. Volatile or opaque flag variants retain code
  but alter header scheduling and register allocation; none is retained.
- Move foundemo=0 inside RECHECK, after pub/pus initialization. Use the
  original copybufbyte instructions and legacy integer return interface,
  modify [ebx]. This includes EAX conservatively; a void/EAX-preserving
  interface changes source-pointer and loop-counter allocation. The result
  is 1,175 bytes with the FIFO-row address expression remaining different.
- An empty EDI identity on move_fifo_end[j]&255 restores all 1,174 bytes and
  72 LE sites. Constraining the complete destination pointer is worse;
  constraining the loop counter gives 1,169. Retain only the row constraint,
  which emits no instructions. No byte patches or flag helpers are needed.
- Complete production SHA/fixup gate and 20 regressions pass. Three routines,
  1,823 instruction bytes, 125 LE sites; 61 inline copy bytes leave 1,762
  compiler bytes. Five original padding bytes remain explicit. The 4,528-byte
  predictor stays in its own assembly span, with the original inventory.
  Evidence: work/playback-probe/.

## 2026-12-01 movement prediction

- NBlood game8.c/DUKE3D.H/PRAGMAS.H are the active references. Watcom 10.5
  /of+ /5r /otexan /zp1. The initial 4,530 versus 4,528 bytes differ in
  stack slots, slope/angle lifetimes, sign calculation and collision-call
  setup. Input layout is avel/horz bytes 0/1, fvel/svel words 2/4, bits at 6;
  player stride 1,571, on_crane 0x2f6, sprite index 0x2f8.
- Use the original sgn pragma (add/sbb/cmp/adc), and four clobbers for clip
  and push. This removes extra sign temporaries and restores parameter
  reloads. Engine floor/ceiling queries preserve ECX but may modify EAX,
  EBX and EDX; updatesector uses the same three-register set.
- int/long substitution, legacy parameter declarations and slope parameter
  widths do not recover allocation. A short get_angle return gives 4,529
  bytes and the correct body except entry registers/slots and a redundant
  CWDE. Unsigned/cast variants add more bytes. A zero-instruction AX-to-EAX
  identity retains the full engine angle (0..2047), giving 4,528 bytes.
- Place short locals before integer locals. This leaves six entry register
  bytes and eleven EBP displacement bytes. All 24 short-local permutations
  and an empty EBX player-index constraint fail to improve the result.
  Retain 17 unique guards, 70 replacement bytes; one unchanged data fixup
  keeps an identity OMF map. No guard overlaps an inline helper. The extra
  player-index constraint is discarded.
- Complete production SHA/fixup gate and 20 regressions pass. 4,528 bytes,
  277 LE sites, 4,368 compiler bytes. Inline is seven mulscale16 kernels
  (42), five absolute-value kernels (30), and two sign kernels (18).
  Corrected unused earlier input/player field metadata without changing
  playback or reconciliation code. Evidence: work/predict-probe/.

## 2026-12-01 game tick and controls

- NBlood game9.c is the active source reference, adapted to Deer control
  flow, hunting callbacks, wrappers and 1,571-byte player records. Watcom
  10.5 /of+ /5r /otexan /zp1. The earlier rejected direct transplant is
  resolved by translating the measured Deer body; process_input is 0x2a0f0.
- Sixteen helper candidates match immediately. The vglass notice stub needs
  its fifth stack argument to preserve RET 4. All 52 control registrations
  pass false. Calibration wrappers use Pascal source/line reporting and
  cdecl printf with EAX/EBX/ECX/EDX clobbers.
- The simulation's initial 1,408 versus 1,411 bytes differ around FIFO copying
  and player lifetimes. A void copy interface with exact EBX/ECX/ESI/EDI
  clobbers correctly preserves EAX and restores the length. Empty EDX
  identities for the FIFO index and local-save quote index, plus EDI
  identities for the departing-player and checksum indices, recover the
  original allocation without emitted instructions or byte guards.
- Extra source-pointer constraints, integer loop counters, narrower wrapper
  clobbers and an ESI checksum constraint do not improve the result and
  are discarded. The final 1,411-byte step has 106 matching LE sites.
- Complete production SHA/fixup gate and 20 regressions pass. Seventeen C
  functions, 2,419 body bytes, 126 LE sites; 61 verified inline copy bytes
  leave 2,358 compiler bytes. Forty-five original padding bytes are retained.
  Evidence: work/tick-probe/.

## 2026-12-01 vertical movement and script tokenization

- NBlood gamedef1.c supplies getglobalz/makeitfall and the four lexer helpers.
  Watcom 10.5 /of+ /5r /otexan /zp1. Production flags recover both vertical
  routines directly: 646 and 530 instruction bytes. The former 648-byte
  get_global_z record included two alignment bytes. Retain Deer's actual
  gravity checks and 5890/5891 picture adjustments. Sector base is 0x20a068,
  ceiling/floor at 4/8 and lotag at 34; hit-state stride is 71.
- keyword (131 bytes) and translate_word (586) match directly. The 147-keyword
  table and Pascal debug/cdecl printf wrappers retain all diagnostic sites.
  translate_number initially has 503 versus 502 bytes, differing around the
  first error's cursor reload and the symbol loop. Use long i,l as upstream:
  both locals change code selection even with Watcom's 32-bit int/long.
  The final 502 bytes and all 45 fixups match without patches.
- get_label's integer-valued whitespace expression gives 171 versus 160
  bytes. Explicit unsigned-char character/result locals recover the AL
  branches and most register lifetimes. Flattening the final pointer sum
  gives 160 bytes, with one differing ADD accumulator operand. Retain one
  unique six-byte guard: add EAX,EDI becomes add ECX,EDI before the same
  [EAX+ECX] terminator store. Both intermediate sums are dead afterward;
  no relocation is affected. All eight original LE sites match.
- Other expression associations, static helper definitions, pointer/index
  register identities and narrower wrapper clobbers do not recover the last
  operand and are discarded. No inline instructions are introduced.
- Complete production SHA/fixup gate and 20 regressions pass. Six routines,
  2,555 body bytes, 144 LE sites; six conservative guarded bytes leave 2,549
  compiler bytes. Twelve original padding bytes remain. Evidence:
  work/lexer-probe/.

## 2026-12-01 actor visibility and movement probes

- NBlood gamedef2.c is the active reference. Watcom 10.5 /of+ /5r /otexan
  /zp1. dodge requires Deer's trace call and random low-byte perturbation;
  separate angle addition and masking recover all 52 bytes. The reference
  projectile scan is absent. parse_if_else matches all 56 bytes directly.
- furthest_angle (289) and furthest_can_see_point (428) match with the six
  upstream absolute-value kernels, 36 inline bytes. Their EAX clobber is
  explicit. The sine table is 0x1bd568; optimized DWORD reads use base-2.
  Ordinary C absolute-value expressions give 291/432 bytes with different
  temporary allocation and are not retained.
- Steering remains 603 versus 600 bytes. First meaningful difference is
  offset 0x19: expected 0x50, candidate 0x78, selecting a different move
  pointer register. The candidate spills initial x velocity rather than the
  pointer. Explicit assignments, declaration orders, long locals, pointer/
  velocity register identities and broader angle-call clobbers do not match.
  An unsigned divide variant happens to have 600 bytes but changes negative
  velocity semantics and is rejected. Do not use it as a qualified candidate.
- Main movement includes Deer-specific wall/sector collision recovery and
  trace calls absent upstream, plus a ceiling-stat check on the rising clamp.
  Corrected player stride is 1,571, with sprite index at 0x2f8; g_i/g_p are
  words 0xc3374/0xc3376. Typed integer collision returns improve 3,274 to
  3,272 versus 3,240 bytes. Remaining differences include early shade
  temporaries, signed flag lifetime, movement-result storage and the shared
  collision trace tail. No broad byte substitutions are accepted.
- Inline helper contracts must name every modified register: sign changes
  EAX/EBX; variable-shift multiply changes EAX/EDX. An empty modify set
  permits invalid instruction scheduling and is not retained. The corrected
  exploratory sources are preserved for the next pass.
- Complete production SHA/fixup gate and 20 regressions pass. Four accepted
  routines, 825 body bytes, 15 LE sites, 789 compiler bytes. No byte
  patches. Two original bodies (3,840 bytes) remain registered separately;
  three original padding bytes remain explicit. Evidence:
  work/actor-move-probe/.

## 2026-12-01 actor steering qualification

- Watcom 10.5 /of+ /5r /otexan /zp1, active reference gamedef2.c. The initial
  signed steering candidate was 603 versus 600 bytes. Alternate optimization
  flags and division temporaries do not qualify. Explicit velocity copies
  and register identities recover some allocations but perturb others; none
  is retained. Unsigned division remains rejected because it changes behavior.
- The reference declares WindDir as long. Correcting the earlier short
  declaration recovers the first 125 bytes exactly and gives 592 bytes.
  Named coordinate differences evaluated X then Y prevent an eight-byte
  common-tail reduction and recover the full 600-byte size. C equivalent
  orderings, volatile reads and register constraints do not recover the last
  operand/evaluation choices without other changes.
- Retain two unique guarded regions: 16 wind-assignment bytes swap the
  EAX/EDX roles; 41 bytes preserve the original remembered-coordinate load,
  evaluation and argument-register order. All four affected data operands
  retain identity, with explicit maps for moved OMF offsets. No inline
  kernel is covered by either guard. The 12 absolute-value bytes remain
  independently verified and conservatively counted as assembly.
- Complete production SHA/fixup gate and 20 regressions pass. 600 body bytes,
  25 LE sites, 57 guarded bytes, 12 inline bytes and 531 compiler bytes.
  The source needs no register identities or volatile reads. Evidence:
  work/actor-move-probe/qualified-steering.pkl and steering-attribution.json.
- Main movement remains exploratory: collision return and j/assignment forms
  give 3,272, 3,224 or 3,229 versus 3,240 bytes, with larger register/control
  differences. A forced shared trace tail gives 3,205. Keeping the actor
  classification in EDI gives 3,227 but changes other allocations. These
  sources remain under work/ and are not accepted; retain the original
  3,240-byte move_actor assembly body for the next pass.

## 2026-12-01 diagnostics and collision helpers

- Watcom 10.5 /of+ /5r /otexan /zp1. Twenty direct C matches and the
  player display qualify: 21 bodies, 1,775 bytes. The display differs only
  in the third row's independent argument loads. A unique 31-byte guard
  reorders 12 bytes and retains three fixed data operands with identity
  OMF maps. Repeated unanchored 12-byte patterns are deliberately rejected.
- clear_sprites originally gives 109 bytes with a for loop or 100 with a
  do loop, versus 105. An accurate zero-byte EAX identity on the initial
  base retains the runtime end pointer and all 105 bytes. Explicit stores
  preserve sectnum/statnum. No added inline instructions.
- wall_normal remains 87 versus 85; snapshotting coordinates gives 79.
  Original ESI holds the next wall's X coordinate while ECX holds current
  X. random_spot gives 184, or 178 with an int RNG result, versus 182;
  splitting offset subtraction does not recover the original ESI/EDI
  allocation or LEA-before-IMUL. find_new_spot gives 351 versus 353, with
  the index in ECX rather than EDI. Do not repair the original pointer
  comparisons or sector-as-Z call while matching these routines.
- Main movement follow-up: reusing long collision state gives 3,227,
  chained assignment 3,264 and a short cast 3,267 versus 3,240. All 24
  short-local declaration permutations remain 3,272. Volatile coordinate/
  friction variants and register constraints disturb other allocations.
  ABI audit confirms collision/trace helpers preserve their advertised
  registers. badguy returns AX only; upper EAX can retain pointer bits, so
  a full-register boolean identity would be incorrect. No such contract
  or movement probe is accepted. Evidence: work/actor-move-probe/.
- Full image SHA/LE gate and 20 regressions pass for the integrated helpers.
  Remaining diagnostic bodies and padding are split and independently
  registered. No gameplay smoke. Evidence: work/diagnostics-probe/.

## 2026-12-01 remaining collision helper qualification

- Watcom 10.5 /of+ /5r /otexan /zp1. wall_normal matches all 85 bytes
  directly when current X/Y are snapshotted, the index replaced by point2,
  and next X then Y snapshotted before the call. Reversing next-coordinate
  reads gives 83 bytes; pointer-based forms give 77-81. No guard needed.
- random_spot initially gives 178 versus 182. Zero-byte ESI/EDI identities
  on each random value plus one recover the two LEA/IMUL sequences. Declaring
  py before px recovers every instruction except six frame-slot operands.
  Argument permutations and alternate local orders do not recover the
  original slot assignment. Retain two guards (9 and 13 bytes) that rename
  all stores/loads of the three parameter slots consistently. The slots are
  distinct and do not overlap the iteration counter. No fixup overlaps.
  Only eleven masked RNG bits are used, so upper return bits are irrelevant.
- find_new_spot with an EDI identity alone gives 352-356 versus 353 and
  different sprite/sector allocations; a short result needs DI, not EDI.
  An accurate zero-byte ECX identity on the initial sprite pointer instead
  recovers the entire body except the position of LEA EBX,[EBP-0x18]. Its
  frame-address calculation is independent of ADD ECX,EAX, MOV EDX,context,
  and MOV EAX,ECX; LEA changes no flags. Retain the 12-byte guard and map
  the context operand from offset 6 to 3. The original pointer comparisons
  and sector-index Z argument remain untouched.
- Full image SHA/LE gate and 20 regressions pass. Three bodies, 620 bytes,
  16 LE sites, 34 conservatively guarded bytes and 586 compiler bytes.
  No added inline instructions. All 24 former diagnostic bodies are now C;
  57 padding bytes remain explicit assembly. Evidence:
  work/diagnostics-probe/qualified-remaining.pkl and remaining-attribution.json.

## 2026-12-01 hunting audio qualification

- Watcom 10.5 /of+ /5r /otexan /zp1. Map all 26 bodies and dispatch tables
  before splitting. Existing play_sound/sprite_sound sources refer to NBlood
  SOUNDS.C; raw callee instructions confirm EAX-only and EAX/EDX clobbers.
  Hunting logic comes from Deer. Sound records are packed 13 bytes, with
  count at offset 9; player records are 1,571 bytes, sprite index at 0x2f8.
- Twelve wrappers/classifiers match directly. random_ambient_call gives 96
  versus 99 when retaining the adjusted number; keeping the remainder and
  adding 60 at both uses recovers all 99 bytes. The gunfire switch deliberately
  falls through later animal cases. Preserve that behavior.
- player_made_sound and hunt_player_sound match with accurate zero-byte
  short identities in AX and DX. The argument registers must be AX/DX, not
  EAX/EDX; full-width parameter constraints introduce redundant extensions.
  ambient_loop additionally uses a BX unsigned-short identity and matches
  all 122 bytes, including its original >500 bound.
- footstep_sound initially gives 1,292 versus 1,324; caching a player pointer
  gives 1,332. Direct indexed access with the original absolute-value
  kernels recovers 1,324. player_touched_sprite similarly recovers 178.
  The four six-byte kernels remain explicitly counted as inline assembly.
  Compiler intrinsic abs gives 1,322/176 and does not qualify.
- ambient_loop_poll includes a 24-byte table before its 103-byte body.
  Reuse one number temporary for the initial mask and later remainder to
  recover all allocations. Two guarded LEA EBX,[EDX+imm8] instructions
  become ADD EBX,imm8 (six bytes total). EBX equals EDX before the dispatch;
  neither case changes it before the addition. Flags are dead before the
  subsequent call. Register identities here give 124-131 rather than 127.
- Retained assembly table labels must use each DD's address from the NASM
  listing. A listing parser that skipped bracketed fixup bytes accidentally
  bound five table names to the following function. The full SHA gate caught
  this; all five definitions are corrected, and all retained assembly spans
  now match independently before the successful full gate.
- Nineteen accepted spans: 2,566 instruction bytes, 24 dispatch data bytes,
  24 inline bytes, six guarded bytes and 2,536 compiler bytes. Full image
  SHA/LE gate and 20 regressions pass. Seven original bodies and layout/table
  spans remain for continued restoration. Evidence: work/hunt-audio-probe/.

## 2026-12-01 animal calls and population limiter

- Watcom 10.5 /of+ /5r /otexan /zp1. animal_call_sound matches its full
  259 bytes, including four dispatch entries, directly with the existing
  accurate AX short identity. All validation calls and sound-count checks
  are retained; no new instruction kernel or guard.
- limit_sprite_count initially gives 192 versus 198. Passing the known
  0..4095 deletion index as int removes an unnecessary preserved short
  temporary and gives 190. Explicit direction assignments recover 198;
  spelling the descending/ascending choice as if/else recovers all bytes.
  Preserve the signed remainder test and unsigned count comparison.
- configure_hunt_level remains exploratory at 599 versus 596; an AX
  number identity gives 597. First meaningful register difference is the
  initial list pointer in ECX rather than ESI. Pointer constraints give
  599-612, loop-index constraints 594/597, and top-level number declarations
  remain 599. Correcting the log wrapper's conservative clobber declaration
  to EAX-only changes neither result. No broad register patch is accepted.
- The key-sequence handler draft is 349 versus 331, with differing byte
  zeroing registers and redundant step copies. Keep the original 307-byte
  body and 24-byte table; it is not a qualified replacement.
- Full image SHA/LE gate and 20 regressions pass. Two accepted spans,
  441 instruction bytes, 16 dispatch data bytes, 24 LE sites, no new guards
  or inline instructions. Five hunting bodies remain for continued work.
  Evidence: work/hunt-audio-probe/qualified-second.pkl and second-attribution.json.

## 2026-12-01 player footstep qualification

- Watcom 10.5 /of+ /5r /otexan /zp1. The first explicit-switch draft is
  951 versus 953 including 48 table bytes. Static classifier helpers remain
  separate even with /oe=100 and give 1,020-1,026; do not retain them.
- A BX player identity and DX sector-tag identity recover the main sound
  dispatch allocations. Separate player aliases, with a conservative ECX
  output clobber on the zero-byte identity, retain the ECX sprite-index
  reads in the special-sector cases without extra moves.
- Explicit default assignments plus an EAX boolean identity preserve both
  classifier results. A volatile next index recovers the original stack
  slot instead of occupying EDI through the loop. Moving sprite-address
  assignment before the next-index load recovers the original address
  calculation order. An ESI sector-index identity recovers the head read.
- The rustle distance uses an EDX result identity and ESI Y-coordinate
  identity to recover its four remaining register choices. The EDX output
  clobber is conservative: the empty helper itself changes no instruction
  or value. Four six-byte absolute-value kernels remain independently
  verified inline assembly. No inline kernel is hidden in a guard.
- One guarded 17-byte sequence moves MOV EDX,context ahead of an independent
  SAR EAX, ADD EBX, and stack store. EDX is unused by the intervening
  instructions; MOV changes no flags. The ADD remains the last flags writer.
  Both data operands retain identity, with old-to-new offsets 5->10 and
  13->1. The source/target pointers and saved next index remain unchanged.
- Full image SHA/LE gate and 20 regressions pass: 905 instruction bytes,
  48 table bytes, 28 LE sites, 24 inline bytes, 17 guarded bytes and 864
  compiler bytes. Four original hunting bodies remain. Evidence:
  work/hunt-audio-probe/qualified-step.pkl and step-attribution.json.

## 2026-12-01 sound loader and key-sequence qualification

- Watcom 10.5 /of+ /5r /otexan /zp1. Pointer-initialization identities and
  conservative output clobbers alone retain 599/597 versus 596 bytes.
  Assigning count before list in each case gives 596 with the AX number
  identity. The remaining differences are list/index allocation and which
  18-count case uses a direct stack store. Register hints do not change it;
  volatile count stores give 588 and are not retained.
- Updating list as list_si(list)+1 recovers all 596 bytes directly, including
  both switch tables. The no-clobber ESI identity is sufficient. Keep the
  accurate EAX-only log-wrapper contract. No volatile count or guard needed.
- The key handler's initial draft is 349 versus 331 including its table.
  Fixed BH/CH zero-value stores and EDX step updates recover 329: all body
  logic matches, but the switch uses EDX directly rather than copying to
  EAX. An EAX selector identity with no clobber recovers all 331 bytes.
  A conservative EAX output clobber changes one comparison operand and is
  not retained. Raw action callees confirm their advertised preservation.
- The inventory name randomize_hunt_population is historical; the accepted
  source explicitly identifies the hidden key-sequence/action behavior.
  Sound-99 accounting deliberately reads sound_sizes[98], as in the binary.
- Full image SHA/LE gate and 20 regressions pass: 867 instruction bytes,
  60 dispatch data bytes, 80 LE sites, no new guards or inline instructions.
  Two original hunting bodies remain. Evidence:
  work/hunt-audio-probe/qualified-loader-keys.pkl and loader-keys-attribution.json.

## 2026-12-01 hunting key input and initialization probes

- Watcom 10.5 /of+ /5r /otexan /zp1. hunt_key_input matches the first
  786-byte C draft, including its three five-way tables. Control input is
  six ints (24 bytes). Player newowner/gm/mode offsets are 0x2d4/0x53c/0x61f
  with the original 1,571-byte stride. The requested-menu short at 0xa2fc
  uses Watcom's optimized DWORD read from two bytes earlier. Explicit byte
  identities give 816 rather than 786 and are rejected.
- initialize_hunt_sprites is now drafted across all original phases: sprite
  validation/classification, population limiting, animal scales/status,
  wall flag clearing, loaded tile accounting and setup calls. The initial
  body is 1,426 versus 1,450. A DX classifier result recovers sector lifetime
  and gives 1,432; additional SI constraints alone do not qualify.
- Tile width identities in DX/AX recover original short-load forms. An AL
  repeat identity recovers the original zero-extension choice; volatile
  repeat temporaries recover the two stack-based argument preparations.
  Together these give 1,454, with long matching instruction regions.
  Sharing the byte temporary or constraining zero stores does not eliminate
  the last four bytes. Remaining differences include first-pass zero-store
  scheduling/registers, deletion clears and tile-width argument order.
  No broad replacement is accepted. Keep all 1,450 assembly bytes.
- Proposed initialization inline kernels declare their actual EAX/EDX
  clobbers. The scratch draft has one absolute-value and four signed
  multiply/shift kernels; none is integrated or credited as C progress.
- Full image SHA/LE gate and 20 regressions pass for accepted key input:
  726 instruction bytes, 60 dispatch data bytes, 70 LE sites, no guards or
  inline instructions. Only sprite initialization remains from this unit.
  Evidence: work/hunt-audio-probe/qualified-input.pkl and input-attribution.json.

## 2026-12-01 hunting sprite initializer qualification

- Watcom 10.5 /of+ /5r /otexan /zp1. Preserving the deletion zero value
  across delete_sprite, volatile footstep-flag stores, and the original
  volatile tile-width stack slot resolve the initial length mismatch.
  DX/CX/SI/DI identities retain tile-accounting lifetimes. The qualified
  cstat_dx identity conservatively declares its EDX output modified.
- The second-pass actor-status invariant forced at every loop head grows
  to 1,488 bytes; pre-loop status constraints give 1,463, while forcing the
  100-percent argument into ESI gives 1,463/1,471. Direct status constants
  recover exactly 1,450. Removing nomemory on the empty identities does
  not improve scheduling. Wrapping the tile product in an SI identity
  fixes that product but worsens global constant allocation; not retained.
- Retain twelve narrow unique guards (272 bytes total): first-pass
  independent zero stores/sector load; deletion-zero setup; the second-pass
  EDI constant (257 versus 1) and its four complete CSTAT/status uses; two
  width/repeat extension orders; two byte-temporary/pic-index preparations;
  and tile-product register/order. Changing the EDI pool and all its uses
  together preserves semantics. Each guard spans 4..34 bytes; additional
  context only distinguishes repeated compiler patterns.
- Zeroing EDX after the sector log is valid because that wrapper preserves
  EDX and the argument equals ESI. Initial stores target distinct sprite
  fields; tile repeat/index loads and stores target distinct fields or a
  stack temporary. Width/repeat normalization instructions are independent.
  The tile multiplication uses the same low 32 bits with swapped operands;
  its final accumulator receives the correspondingly renamed register.
- All moved data operands have explicit OMF offset maps, including
  unchanged operand offsets inside a guard. The full linker verifies all
  87 LE site/class/target identities. No guard overlaps any inline kernel.
- Inline attribution checks both quoted bodies, helper-call counts, and
  one/four exact machine-code occurrences. Negative scratch probes reject
  altered absolute/scale kernels and an extra scale call. Count 30 bytes
  inline, 272 guarded, and 1,148 compiler-origin bytes.
- Full image size/SHA/LE gate and 20 regressions pass. All 26 hunting
  bodies are now in C; separate 53-byte layout spans remain assembly.
  Evidence: work/hunt-audio-probe/qualified-initialize.pkl,
  init_cstat_clobber.c, check-initialize-attribution.py and
  initialize-attribution.json.

## 2026-12-01 shutdown/text/overlay unit qualification

- Watcom 10.5 /of+ /5r /otexan /zp1. The pinned NBlood game2.c/game3.c
  supplies gameexit, strget and displayrest control-flow templates. Keep
  Deer's diagnostic hooks, exit text handling and reduced overlay paths.
- Shutdown's first draft is 370 bytes but holds text in ECX. A conservative
  EAX/EBX/ECX/EDX printf contract gives the original ESI lifetime at 372;
  a volatile final error-text read recovers the exact 370-byte body.
  An explicit ESI identity alone still changes saved registers and does
  not qualify. The raw set_game_mode routine preserves ECX but clobbers
  EAX/EBX/EDX; its accurate contract retains the exact body.
- Text entry first gives 359 versus 357 bytes. A no-instruction SI identity
  keeps x in the original register. The discarded clock phase uses a
  no-instruction EAX input identity on totalclock<<4, retaining the full
  volatile int read and shift. Keyboard state is volatile, which restores
  the original final Enter-clear/return-value order. The keypad Enter index
  is 104, not 156. All 357 bytes then match without patches.
- Overlay first gives 221 versus 226 bytes. Pointer constraints and invented
  call clobbers produce 223..230, not a qualification. The raw 0x29948
  consumer is display_weapon(short), consuming AX. Supplying view_player
  recovers all 226 bytes with ordinary C and no pointer identities.
  Map-view and menu-text declarations conservatively allow all four caller
  registers; map angle is short. No algorithm/register patch is needed.
- Typing notice (17) and tick-rate toggle (14) match their initial C drafts.
  Splitting five bodies and five layout spans retains all 1,008 registered
  bytes, 48 LE sites, and all original entry addresses. The 24 layout bytes
  are still counted as assembly; the only inline body is one int 10h (2).
- Full size/SHA/LE gate and 20 regressions pass. Credit 982 compiler bytes,
  zero guarded bytes and two inline bytes. Evidence:
  work/exit-overlay-probe/qualified.pkl, exit_mode_abi.c,
  text_keys_volatile.c, overlay_final_abi.c and attribution.json.

## 2026-12-01 packet and synchronization restoration

- Watcom 10.5 /of+ /5r /otexan /zp1. Preserve the shared register restore at
  0x11fa5: it belongs to quit_wait and is reached by both get_packets and
  sample_and_send_input. Do not replace the packet unit with a C function
  that moves that entry, even if isolated source output otherwise matches.
- The complete two-function receiver draft follows pinned NBlood game1.c,
  removes Deer-disabled audio, retains the no-op case 7, and inserts the
  original capacity-80 quote copy and packet-warning debug line. The first
  candidate gives 4,020 versus 4,056 bytes. Conservatively allowing EAX to
  be modified by the inline byte-copy helper gives 4,056 but still differs;
  adding the missing debug line gives 4,058. The generic non-exact copy
  pragma introduces a GS save and 4,081 bytes; it is not retained.
- Using the packed upstream user_defs layout at 0xbf570 and explicit no-op
  case 7 gives 4,061; a conservative full debug-wrapper clobber gives 4,062.
  Renaming packet length, retaining an unused FILE pointer, changing int to
  long, and equivalent char declarations do not improve it. Volatile l,
  paired short locals, and volatile packet length give 4,082/4,118/4,068.
  Register allocation, frame-slot layout and copy setup still differ. Keep
  the 3,915-byte receiver in assembly. No broad replacement is accepted.
- Standalone quit wait is 139 bytes but pools the packet pointer in EDI.
  A zero-byte one_di identity selects the original constant instead; a
  local_ax identity keeps the original index load. A conservative EBX
  packet-call clobber retains ECX as the polling deadline. Explicit clock
  identities change loop rotation or add copies and do not qualify.
  One 15-byte initialization-order guard remains, moving its one OMF data
  operand from relative offset 11 to 6. The store and zero/one setup are
  independent; flags are subsequently overwritten before any use. The
  10-byte shared restore at offset 0x81 is unchanged. Credit 124 C bytes.
- check_sync's first complete C draft has the exact 2,238-byte length and
  matching control/data flow, but diagnostic call preparation is reordered.
  Long/const/routine-parameter/return-type and local-name probes do not help.
  The actual sprintf wrapper at 0x5d8cc saves and restores all non-result
  registers. Its EAX-only contract recovers every byte directly; retain
  the conservative four-register debug-location and print-text contracts.
  Credit all 2,238 bytes as compiler-origin, with no guards or inline.
- Inventory and full image size/SHA/LE verification pass; 20 regressions
  pass. Negative guard probes reject missing and duplicated bytes. The two
  packet NOPs and two checker layout bytes remain separate assembly spans.
  Evidence: work/packet-probe/qualified-network.pkl, wait_call_clobber.c,
  sync_sprintf_abi.c, packets_ud_debugabi.c and network-attribution.json.

## 2026-12-01 receiver debug-option probes and menu qualification

- Receiver: the upstream copy pragma with implicit declaration or a void
  declaration gives 4,084 bytes. Empty value[] is invalid for this Watcom
  intrinsic. /d1 leaves the closest 4,062-byte candidate unchanged. /d2
  emits a non-CODE debug fixup and grows the code to 4,719; it does not
  explain Deer's frame layout. A scratch-only compiler clone filtered
  debug relocations solely to inspect that code; production verification
  remains strict. Keep the complete receiver draft and 3,915 assembly bytes.
- Menus: Watcom 10.5 /of+ /5r /otexan /zp1. The reference is pinned NBlood
  menus1.c, adapted against the complete original Deer menu helper unit.
  menu_text first gives 680 versus 681: narrowing palette/shade to bytes
  produces different loads. Promoting the signed-short inputs to int at
  the draw call gives every original byte directly, including frame slots.
- Bar initially gives 590 versus 561. Deer removes all four slider sounds;
  promoted shade/palette arguments and removal give exactly 561 bytes.
  Volatile keys restore the four key-reset/value-update orderings without
  patches. Keep normal upper limit 63 and reversed upper limit 64.
- Five diagnostic notice bodies match initial C drafts: end-level text,
  alternate menu text, names display, filename enumeration (returns zero),
  and filename sorting. The two text entries retain the ret-4 ABI.
- Reset's combined/separate assignment drafts give 70/68 versus 76 bytes.
  Zero-byte DX/CX/BX/DI identities recover all original clear registers.
  Initializing those values in the original order gives all 76 bytes.
  Conservatively declared output clobbers are safe for the empty helpers.
- Probe first gives 1,470 versus 1,462. Preserve Deer's disabled Page Up/
  Page Down and accept/cancel sounds, eight numeric choices, and inlined
  Escape-release state transition. Volatile keys match the input/reset
  ordering. Promoted integer sprite arguments avoid dynamic tile narrowing
  (1,451 bytes); volatile totalclock prevents hoisting across cursor cases
  and recovers 1,462. Clip-register hints instead give 1,473/1,463/1,468.
- Retain four guards (13/27/4/7 bytes) for paired clip EAX/EDX renaming,
  matching stack pushes, and independent setup. The two data-bearing guards
  map OMF operands explicitly: {2:1,7:7} and {3:5,16:18}. Bounds remain in
  the original width/height argument positions along every rendered path.
  All four guards reject modified or duplicated input. No inline code.
- Preserve punctuation character literals and line comments when integrating
  qualified C. The generic whitespace formatter damaged those in text/bar;
  their qualified bodies are now retained verbatim. The corrected production
  sources individually match all nine spans and the complete image passes.
- Full size/SHA/LE gate and 20 regressions pass. All nine bodies are C;
  29 layout bytes remain assembly. Credit 2,824 compiler-origin bytes and
  51 guarded bytes, with no new inline bytes. Evidence:
  work/menu-helper-probe/qualified-menu.pkl, check-production.py,
  probe_promoted_clock.c, menu_text_wide.c, bar_volatile_keys.c,
  reset_regs_order.c and attribution.json.

## 2026-12-01 main-menu animation/support qualification

- Watcom 10.5 /of+ /5r /otexan /zp1. The first complete animation C draft
  is 902 versus 928 bytes including its 16-byte state table. Direct short
  stores narrow random masks into byte arithmetic and alter register use.
  Whole-expression DX hints give 912, clock hints 912, and combined hints
  933. Flat state globals instead of the packed struct give 929.
- Put DX identities around both the raw random value and complete angle/
  tile expressions. The full-width boundary prevents unwanted byte-mask
  narrowing before short stores. Nested X-mask constraints retain the
  original EAX constant/EDX random-value subtraction. Clock-value constraints
  retain the original EDX differences. Conservative modified-output
  declarations are safe for these empty helpers.
- Explicit BX lifetime for the trigger clock and rise offset, DI for the
  next rise position, SI/DI zero/one setup, and CX for the exit decrement
  recover the original state lifetimes. Removing the unused SI draw hint
  retains 928; removing the AX scale-delta hint grows to 929. Keep the AX
  identity for the first draw expression. Other states need no draw hints.
- The final 928-byte candidate retains only two independent order guards:
  draw setup at 0x187..0x1ba (51 bytes), mapping relative OMF operands
  {17:27,28:14,34:43,43:22}; and decrement/store at 0x308..0x310 (8),
  mapping {1:4}. Draw argument stack order and all referenced fields remain
  identical. Arithmetic and clock store are independent; final flags match.
  The draw guard includes all moved operands rather than splitting across
  a locally matching instruction. Both guards reject changed/duplicate input.
- Preserve the actual predicate: 0x51b68 returns the result of an ambient
  sound call. Production names it random_ambient_call and calls the 0x99c0
  field trigger_clock. Treating it as a key predicate would misdescribe the
  animation, even though an opaque call happened to generate identical code.
- The 65-byte menu backdrop and 12-byte current-menu query match initial
  C drafts directly. Their names now describe the observed behavior rather
  than the old update_view_size/menu_entry_helper assembly labels.
- The four animation state-table words remain exact C-generated data.
  Split inventory retains all 5,556 bytes and 341 LE sites: restored spans,
  backdrop padding, the 84-byte dispatcher table plus 4,457-byte body, and
  final padding. No broad replacement of the dispatcher is accepted.
- Full size/SHA/LE gate and 20 regressions pass. Credit 930 compiler bytes,
  59 guarded bytes and 16 declared C data bytes; no new inline instructions.
  Evidence: work/menu-main-probe/qualified-support.pkl,
  options_draw_no_height.c and support-attribution.json.

## 2026-12-01 complete menu dispatcher qualification

- Watcom 10.5 /of+ /5r /otexan /zp1; active reference pinned menus2.c.
  The complete first candidate gives 4,529 versus 4,541 bytes. The reference
  user_defs field names do not describe every Deer menu field correctly:
  retain measured binding addresses rather than importing unrelated behavior.
  Dynamic artwork tiles are full-width ints; only the angle is narrowed.
- Explicit original clear order gives 4,534. Independent AX/BX/CX/DX/DI
  empty identities reproduce the six reset cases; preserving the original
  XOR clear expressions gives 4,541 before the other allocation differences
  are resolved. Shared tile/angle locals give different frame placements.
  Keep the per-case lifetimes rather than forcing one broad shared local.
- Tile and angle register hints give 4,546; selection and previous-menu
  constraints give 4,538. Reading previous_menu through its original short
  alias and retaining the DX clock-step lifetime gives the final 4,540-byte
  compiler candidate. Short-return angle helpers and int-angle/short-cast
  variants give 4,538 but worsen artwork register placement. Preserve all
  bounded candidates and their complete OMF rows in scratch.
- Qualified clock_previous.c against all 4,541 bytes and 259 LE identities.
  Twenty-eight instruction guards cover 494 bytes: independent clear/setup
  order and equivalent registers, consistently mapped frame slots, the
  selection-row store order, and local branch encodings after those changes.
  The largest instruction guard is 60 bytes. The 84-byte prefix guard adjusts
  the four compiler switch tables and retains all 21 local target offsets.
  Every moved operand has an explicit OMF map. Guard matching was tested
  in production order: short preimages can become ambiguous after an earlier
  rewrite, so retain enough complete-instruction context to remain unique.
- Integrated menus.c retains the qualified body verbatim and adds comments
  only. All ten states remain C; only separately registered layout bytes
  remain standalone assembly in this menu unit. No new inline instructions.
  All 58 changed/duplicate guard probes reject. The table attribution verifies
  image bytes, raw local offsets and all 21 identity operand maps before
  excluding data. Both length/map metadata mutations reject.
- Complete size/SHA/LE acceptance and all 20 regressions pass. Credit 3,963
  compiler-origin bytes, 494 guarded instruction bytes and 84 C data bytes.
  Evidence: work/menus-probe/qualified-clock_previous.pkl, clock_previous.c,
  settings_registers.c, angle-lifetime.py, negative-probes.txt and attribution.json.

## 2026-12-01 exact input timer and shared optimizer epilogue

- Watcom 10.5 /of+ /5r /otexan /zp1. The active reference is pinned
  game1.c faketimerhandler. Keep the original packed ten-byte input,
  sixteen-player/256-frame FIFO, measured player vehicle fields and
  source call clobbers. The standalone pure-C candidate is 3,885 versus
  3,875 instruction bytes; restoring the original copy pragma gives 3,936.
- The earliest original returns reach quit_wait's identical restore at
  0x11fa5. An isolated compilation chooses different local return blocks.
  A preceding C function saving the same registers exposes Watcom /or's
  cross-function restore sharing. With only its 32-byte prefix, the first
  four branches become short and the timer body is 3,920 bytes.
- Add 64 volatile C stores in a separate discarded function to retain near
  branches: the complete context is 680 bytes, body 3,936. Restore the
  reference klabs/ksgn pragmas: body becomes exactly 3,875 bytes. No other
  source or ABI changes are needed; every instruction and all 277 LE
  identities match after rebinding the nine shared-return operands.
- split_input_timer_context rejects an unexpected context SHA, any changed
  public placement or body size, and any changed prefix relocation site,
  symbol, width, class, frame or addend. It removes exactly 680 bytes and
  65 prefix fixups. The body may retain only external OMF targets. Each of
  the nine near conditional branches must retain its exact opcode, target
  the verified context restore, and have no overlapping fixup. Their
  operands become explicit relative bindings to timer_restore_ at 0x11fa5.
  The ordinary linker resolves them without adding LE relocations. None
  of the discarded context code/data is present in the production image.
- No guards or broad instruction replacements. Count all 101 inline bytes:
  copybufbyte 61 x 1, klabs 6 x 4, ksgn (adc al,0) 8 x 2. Validate quoted
  instructions, call counts and exact image occurrences before attribution.
  The trailing one-byte NOP remains standalone assembly.
- Complete size/SHA/LE acceptance and all 24 regressions pass. Four new
  context tests cover resolved destinations and malformed metadata/branches.
  Credit 3,774 compiler-origin bytes and retain all 101 inline bytes as
  assembly. Evidence: work/input-timer-probe/timer_context_pragmas.pkl,
  timer_plain.c, timer_copy.c, timer_prefix.c, extraction.pkl and attribution.json.

## 2026-12-01 packet receiver frame and instruction qualification

- Reused the complete packets_ud_debugabi.c draft under Watcom 10.5
  /of+ /5r /otexan /zp1, with the safe four-register debug-line contract.
  Its 140-byte preceding quit-wait context and 3,922-byte receiver preserve
  the original shared short returns. Freeze the context hash, public
  placements, all 12 prefix fixups and both exact return conditions/targets
  before discarding it. Body references must remain external OMF targets.
- Bounded frame probes: a two-short array or short/int union for other
  leaves the full candidate at 4,062 bytes, moves other to -0x54 and restores
  packet length to -0x18. Volatile other restores the first two original
  frame slots but grows to 4,126, adding repeated loads; do not retain it.
  Explicit final-sync counter/store order gives 4,065, an ESI slot hint
  gives 4,075, and both give 4,078. None improves the final encoding.
- The original nonvolatile draft follows the complete receiver algorithm.
  A first guarded qualification needs 1,721 guarded bytes, mostly because
  identical frame operands require long unique context. Instead capture
  uniform complete frame-instruction preimages with exact occurrence counts.
  Fifty-four patterns cover 106 instances/334 bytes. Match every preimage
  before applying any changes, allowing slot swaps without cascading.
  Each rule changes only a negative EBP displacement in a supported complete
  instruction; opcode/register/immediate/width changes and overlaps reject.
- After the explicit frame permutation, 28 remaining guards cover 732 bytes
  (largest 115): register and independent setup/store choices, resulting
  local branches and a redundant final sync-head read. The final guard maps
  its removed duplicate operand to an identical retained OMF anchor. Compare
  complete frame/class/target/addend identities; a matching target alone is
  insufficient. Moved operands have explicit maps, including swaps across
  locally matching instructions. The complete 3,915 bytes and 215 LE sites
  qualify after the production transforms, without a whole-body replacement.
- Seven 61-byte copy expansions remain inline. Credit only 2,422 compiler
  bytes after counting all 334 frame bytes, 732 guard bytes and 427 inline
  bytes conservatively, including any overlap. Future minimization can
  target these known scheduling/frame choices rather than redrafting logic.
- Full size/SHA/LE acceptance and all 30 regressions pass. All 108 frame
  count and 56 instruction-guard negative probes reject. Evidence:
  work/receiver-final-probe/full-row.pkl, frame-patches.pkl,
  qualified-receiver_frames.pkl, negative-probes.txt and attribution.json.

## 2026-12-01 direct C restoration of script loading support

- Watcom 10.5 /of+ /5r /otexan /zp1; pinned gamedef1.c is the active
  reference. Split the three complete support bodies from the larger
  parser unit while retaining the command tables, parser entry and padding.
  Exact boundaries: parse_command 0x1ad94, pass_one 0x1ca5c/51,
  copy_default_scripts 0x1ca90/228, load_scripts 0x1cb74/861. Initial manual
  copy/load boundary estimates were eight bytes early; comparing emitted
  bytes exposes the complete copy epilogue. Freeze actual spans before
  qualifying or changing the production inventory.
- All three initial C algorithms match directly with the corrected
  boundaries and bindings. Pascal helper symbols are emitted uppercase
  (DEBUG_LINE/SPRINTF_LINE), while cdecl printf/sprintf use leading
  underscores. Retain exact file/read/close and debug-wrapper contracts;
  the script loader keeps ECX's file size live across read/close calls.
- Inject the original debug-line/file wrappers at their measured source
  lines. The copy loop retains the RRRA handle tests. The loader omits
  the reference's final Code Size printf, matching Deer. Keep the warning
  prompt's while(KeyWaiting()) and error prompt's while(!KeyWaiting())
  separately; they have different polling polarity in the original.
- The standalone clearbuf is two inline bytes; clearbufbyte is 61 bytes.
  Its conservative EAX modification retains Deer's independent EDX zero
  initialization. Attribute exactly 63 inline bytes after checking quoted
  bodies, call counts and both rep-stosd occurrences. Remove unused clear
  declarations from the other support sources, whose bodies contain no
  inline instructions. Production compilation still matches all bytes.
- Inventory retains all 9,252 bytes and 795 LE sites, without gaps or
  overlaps. Keep existing compact relocation-comprehension formatting to
  avoid unrelated review churn. The remaining parser assembly dispatch
  contains 148 entries and 31 distinct handlers; command-handlers.json
  records their actual targets and source keyword numbers.
- Complete size/SHA/LE acceptance and all 30 regressions pass. Credit
  1,077 compiler-origin bytes, 63 inline bytes and no instruction guards.
  Evidence: work/script-parser-probe/pass_one.pkl, copy_default_scripts.pkl,
  load_scripts.pkl, command-handlers.json and attribution.json.

## 2026-12-01 complete command parser qualification

- Watcom 10.5 /of+ /5r /otexan /zp1. Start from the complete gamedef1.c
  parsecommand, selecting RRRA's 147-keyword/34-startup-setting branches.
  Retain Deer's no-op 122. Map all 32 diagnostic formats and debug-line
  constants in emitted handler order. Use measured arrays: 33-byte metadata
  names, 128-byte map filenames, 13-byte music names, 14-byte sound names,
  short pitch/volume fields and byte priority/flag fields.
- The first full candidate is exactly 8,094 bytes, including the 728-byte
  switch-table prefix, with 7,080 bytes equal before qualification. Inspect
  the actual cdecl printf wrapper rather than assuming four call clobbers:
  0x5ac04 saves EBX/EDX and calls 0x62aa0, whose prologue/epilogue save
  ECX/ESI/EDI/EBP. EAX-only and conservative EAX/ECX declarations both
  recover 8,057 matching bytes. Keep the accurate EAX-only contract.
- All remaining differences are the startup loop's register permutation:
  original ESI step, EDI cursor/index and CX lower clamp versus generated
  ECX step, ESI cursor/index and DI lower clamp. Empty CX-bound and ESI-step
  identities perturb allocation and loop code: 8,086/8,098/8,083 bytes.
  Preserving their parameter registers gives 8,084/8,099/8,083 and does not
  improve it. Retain the unhinted complete C body and the measured ABI.
- Thirty-two unique complete-instruction guards, totaling 195 bytes with
  maximum nine bytes, preserve that equivalent register permutation.
  There are no moved operands; every overlapped OMF field is explicitly
  identity-mapped. All 64 changed/duplicate preimage probes reject. All
  8,094 bytes and 726 LE sites qualify, including the two compiler tables.
  Keep the final mov-eax,eax alignment in its own two-byte assembly span.
- No inline instructions or frame rewrites are used. Independently verify
  the complete 728-byte dispatch data hash and that every target lies in
  the parser body before excluding it from instruction attribution.
  Credit 7,171 compiler-origin bytes and 195 guarded bytes.
- Full size/SHA/LE acceptance and all 30 regressions pass. Evidence:
  work/command-parser-probe/qualified.pkl, printf_eax.pkl, parser.diff,
  diagnostics.pkl, negative-probes.txt and attribution.json. The accurate
  printf preservation contract is also useful evidence for future guard
  minimization in previously restored diagnostic callers.

## 2026-12-01 direct C actor script execution wrapper

- Watcom 10.5 /of+ /5r /otexan /zp1; NBlood gamedef2.c execute is the
  active source. Freeze the exact NASM boundary 0x23b2c and split its
  580-byte body from the remaining 23,056-byte runtime interpreter unit.
  All 580 bytes and 28 LE sites match on the first compiled candidate.
- Remove Redneck's complete statnum-1 actor sleep branch, retaining Deer's
  early return and statnum-6 prop switch. Preserve all other source logic.
  The packed player stride is 0x623; base 0x8be10, actorsqu at 0x30e,
  actors_killed at 0x57d. Bind g_i/g_p at 0xc3374/0xc3376: Watcom widens
  short loads from two bytes before these addresses, then shifts by 16.
- badguy returns short AX, not EAX. parse preserves everything except EAX.
  deletesprite's result is EAX; move and changespritestat use conservative
  four-register clobbers. No guard or stack-slot rewrite is necessary.
  Two klabs expansions contribute 12 verified inline bytes; credit 568
  compiler bytes. Full exact acceptance and all 30 regressions pass.
  Evidence: work/runtime-execute-probe/execute_scripts.c/.pkl, bindings.pkl,
  original.lst, acceptance.log and attribution.json. Next: the complete
  runtime opcode interpreter, whose conditional helper is inlined.

## 2026-12-01T21:42:33.829310+00:00 complete runtime interpreter candidate

- Production remains the verified assembly at 0x1e11c/23,056 bytes: 716
  bytes of dispatch data, 22,338 instructions and two alignment bytes;
  1,592 LE sites. The actor execution wrapper is already C in 49302ba.
  This checkpoint records compiler evidence, not additional C coverage.
- Prepared all 131 runtime handler groups from pinned NBlood gamedef2.c,
  revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353, selecting RRRA.
  Match Deer-specific hit detection, pause, movement and sound callbacks;
  replace opcodes 111/116/123/124/132; retain no-op 13, the two separate
  pointer increments in 88 and the common 5120 spawn in 136. Keep the
  individual 136 case bodies so Watcom retains the four-entry C table.
- The reference player structure ends at 0x60f. Deer appends 20 bytes,
  producing the measured 0x623 stride, including a long at 0x60f tested
  by opcode 51. Earlier player fields match: posx 0x214, i 0x2f8,
  actorsqu 0x30e and actors_killed 0x57d. Opcode 51 uses hunt callbacks
  for the original touching, footsteps and firing tests. Opcode 5 uses
  a facing dot product and two random-height cansee arguments, with no
  Redneck furthest-point fallback. Sector tests 43/44 use hitag 2003;
  64 uses hitag 2000. Remove PIG from the falling actor OR and CHEERBOAT
  from its water-height switch. Retain Deer's debug location 0x555.
- Bindings follow original fixups and per-handler call sequences. Inspect
  actual callee saves: spawn, hitasprite and the three lotsof helpers
  preserve EBX/ECX and modify EAX/EDX; guts and EGS modify all four.
  getincangle and changespritesect modify EAX/EDX; updatesector modifies
  EAX/EBX/EDX. Hunt sound wrapper modifies EAX/EDX. Keep the cdecl printf
  EAX-only contract. The obsolete Build header function examples occur
  inside comments; do not treat them as actual prototypes. Default
  integer argument promotions for changespritesect and neartag remove
  unwanted narrowing and the final char-argument materialization.
- Watcom 10.5 /of+ /5r /otexan /zp1: runtime_parser_hitag.c emits 23,114
  CODE bytes, including a separate 56-byte parseifelse function followed
  by the 716-byte C dispatch prefix. Removing only that unused preceding
  helper leaves 23,058 bytes versus the original 23,054 body/tables,
  four bytes larger. It has 1,591 non-relative body operands versus 1,592
  original LE sites. Function entry is at emitted offset 772; intended
  registered entry remains 0x1e3e8 after removing the helper. All opcode
  group call counts and targets match, but byte/fixup acceptance is not
  established. Thirty groups still differ in instructions/frame placement.
- Per-handler operand counters identify removed original g_sp/g_t/insptr
  loads and extra generated loads in other branches. The existing guard
  mapper can remove identical duplicate OMF operands but cannot create a
  second relocation from a retained load. Do not balance a missing operand
  against an unrelated handler and thereby enlarge a guard across handlers.
  The next useful hypothesis is explicit, guarded OMF operand duplication
  for compiler common-subexpression elimination, with complete identity,
  encoded addend, output-site and negative-input checks. Retain assembly
  until complete bytes and original LE identities both qualify.
- Bounded probes: a dot-product accumulator worsens allocation; static
  globals plus the real execute writer produce the same parser bytes as
  extern declarations. Pointer volatile casts can disable conditional
  helper inlining globally when insptr's address escapes; /oe=100 does not
  recover it. Isolating volatile g_t leaves inlining but emits seven extra
  g_t operands and misses two insptr operands. Empty register identities
  do not recover the required operand set. Explicit aliases of pointer
  storage recover some loads but move deficits among unrelated handlers;
  prefer the unhinted source baseline over further allocation guessing.
- Scratch evidence: work/runtime-execute-probe/runtime_parser_hitag.c/.pkl,
  runtime_parser_hitag.diff, runtime-handlers.json, parser-binding-proposals.pkl,
  operand_counts.py and parser-*.log. Compiler processes exited; no gameplay
  smoke ran. The accepted production image and coverage remain unchanged:
  88,212 compiler-origin bytes out of 515,040; assembly upper bound including
  inline and pinned objects 82.872787%.
  Cumulative measured-rate ETA at this actual checkpoint is approximately
  58 hours, from the 09:54:53 UTC / 1,993-byte baseline. Previous
  completed checkpoint was 21:11:55.105855 UTC / 88,212 bytes, about 56 hours.

## 2026-12-01 complete runtime interpreter qualification

- Watcom 10.5 /of+ /5r /otexan /zp1; the unhinted complete Deer-adapted
  runtime_parser_hitag source is the baseline. Removing 1,888 unused
  macros produces runtime_parser_clean with identical CODE, fixups and
  externals. Keep the actual algorithm and measured ABIs; neither volatile
  pointer casts nor alternative aliases are needed in production.
- The 56-byte standalone parseifelse emitted before six switch tables is
  identical across these candidates. Verify its frozen SHA/publics/five
  OMF fields, remove it and rebase all 185 internal CODE operands once.
  Keep the already registered parse_if_else span at 0x1e0e4. Validate every
  internal target: 179 case entries point into the body, six table operands
  point to measured table bases. Reject changed frame, width, kind,
  displacement, placement and out-of-range targets.
- Extend guarded relocation mapping with explicit output copies of retained
  absolute external operands. A copy preserves the complete input Fixup
  identity and the encoded addend at both retained and copied output sites.
  Reject relative calls, internal targets, missing/ambiguous/unmapped input
  anchors, out-of-guard anchors/outputs and overlapping output operands.
  Fixes beginning exactly at a guard boundary must be explicitly mapped.
  Unit tests cover output placement, following-operand shifts, identity
  preservation and malformed copy metadata; existing folds still require
  identical input OMF identities/addends.
- Match complete instructions within each opcode handler before balancing
  operands. Do not expand a missing load into another handler's unrelated
  load. A minimum eight-byte unique preimage avoids duplicate small guards
  introduced by preceding replacements. Preserve all control displacements
  after instruction sizes and register choices change.
- The 716-byte compiler table guard maps all 179 operands explicitly and
  retains original placement targets. Independently verify its original
  hash/ranges/raw offsets before excluding it from assembly attribution.
  Instruction guards: 201 / 4,007 bytes, maximum 486 for the player respawn
  stores; seven copied load operands and six identical folded operands.
  Differences retain register permutations, equivalent address arithmetic,
  local frame placement, redundant loads and independent store scheduling.
- All 23,054 bytes and 1,592 LE sites qualify; preserve final mov-eax,eax
  alignment separately. Three six-byte abs and two eight-byte sign kernels
  are checked independently: 34 inline bytes. Credit 18,297 compiler bytes.
  Full exact size/SHA/LE acceptance and all 42 regressions pass, as do 404
  changed/duplicate guard-preimage probes. An obsolete commented printf
  example polluted the attribution pragma scanner; remove only that comment
  and recompile to prove CODE/fixups/externals are unchanged.
- Evidence: work/runtime-execute-probe/qualify_parser.py,
  parser-normalized.pkl, qualified-parser.pkl, qualify-parser.log,
  parser-negative-probes.txt, parser-acceptance.log and parser-attribution.json.

## 2026-12-01 main actor movement qualification

- Watcom 10.5 /of+ /5r /otexan /zp1; resume the complete Deer-adapted
  gamedef2.c draft. Freeze 0x1d43c/3,240 bytes/170 LE sites. The initial
  int-return move_sprite draft still emits 3,272 bytes and two separate
  sector trace calls; preserve the original single shared trace tail with
  explicit C sector offset/tag variables and goto. The shared candidate
  emits 3,205 and qualifies with 1,322 guarded bytes, maximum 133.
- Bounded classification lifetime probe: short identity with parm DI,
  result DI emits 3,220 and qualifies with 1,217 guarded bytes. Parm EDI,
  result DI emits 3,223 and requires 1,224. Keep DI/DI, modify exact [],
  nomemory; there are no instructions. This retains the actual 16-bit
  badguy result and never treats upper EAX garbage as a boolean value.
  The earlier full-register boolean warning remains applicable.
- Forty-six guards retain complete original instructions and every OMF
  operand explicitly. One copied absolute external operand restores a
  compiler-eliminated load, preserving full identity/addend; no operands
  are folded. A small final guard becomes ambiguous after an earlier
  replacement. Extend it through one preceding complete instruction;
  uniqueness must hold sequentially after earlier replacements as well
  as against the original compiler payload. Final maximum remains 133.
- Remove the unused inline abs declaration and prove that CODE/fixups/
  externals remain identical. The remaining two sign kernels are eight
  bytes each, and two CL multiply/shift kernels are five bytes each.
  Verify all quoted bodies, calls and sequences: 26 inline bytes. The
  classification identity's exact empty pragma is independently checked.
  Credit 1,997 compiler bytes; all 1,217 guarded bytes remain assembly
  attribution. Span addresses/size/LE inventory do not change.
- All 3,240 bytes and 170 LE sites qualify. Full size/SHA/LE acceptance,
  all 42 regressions and 92 changed/duplicate guard-preimage probes pass.
  Compiler exited; gameplay smoke skipped. Evidence:
  work/actor-move-final/move_class_di.c/.pkl, qualified-move_class_di.pkl,
  qualification-move_class_di.log, negative-probes.txt and acceptance.log.

## 2026-12-01 direct C sprite/sector actor helpers

- Watcom 10.5 /of+ /5r /otexan /zp1; use the complete pinned actors1.c
  bodies, selecting RRRA and leaving RANDCORRECT disabled. Freeze the
  original NASM listing and all prologue/return boundaries before splitting.
  Eleven direct matches: move_sprite_engine 0x24024/985,
  move_sprite_velocity 0x24400/126, insert_sprite_queue 0x24480/153,
  spawn_money 0x2451c/125, spawn_mail 0x2459c/125, spawn_paper 0x2461c/125,
  spawn_guts 0x2469c/400, spawn_guts_directed 0x2482c/232,
  set_sector_interpolation 0x24914/204,
  clear_sector_interpolation 0x249e0/169 and the original radius notice
  0x24010/19. Retain the six-argument register/stack convention of the
  diagnostic-only radius helper; it returns with ret 8.
- Sprite movement preserves char badguy classification, statnum-5/small
  actor fast paths, clipping radii, rollback/stayput rules, random turn,
  sector changes, vertical clamps and collision codes. Velocity placement
  and queue reset/index/modulo behavior match directly. Both debris loops
  retain RRRA's palette handling and actual random call order. No inline
  instructions are needed for any of the twelve bodies.
- move_sector_walls initially emits 312 versus 317 bytes. Correct the
  rotation helper to parm EAX/EDX/ECX/EBX and a promoted 32-bit stack angle;
  it becomes 317 with only the order of two independent loads differing.
  A fully typed long/long-pointer declaration preserves CODE/fixups/
  externals. One unique 19-byte guard preserves the original scheduling
  and explicitly swaps the two OMF operand positions. Both mutated and
  duplicate guard-preimage probes reject. Nine LE sites qualify.
- Split the unit at real boundaries: all 2,980 C body bytes and 84 LE
  sites qualify; preserve 27 separate alignment bytes. Remaining assembly
  begins at move_cyclers 0x24bcc, 3,240 bytes / 139 LE sites. Define the
  removed helper entry addresses for calls in the remaining assembly.
  Check complete inventory continuity and retain all 6,247 bytes / 223 sites.
- Credit 2,961 compiler bytes, 19 guard bytes and no inline bytes. Full
  size/SHA/LE acceptance and all 42 regressions pass; compiler exited,
  gameplay smoke skipped. Evidence: work/actor-update-probe/first-compile.log,
  walls-qualification.log, integrated-spans.pkl and acceptance.log.
  Next: the remaining actor movers and diagnostic entries in this unit.


## 2026-12-01 direct C remaining actor movers

- Freeze actor_updates 0x24bcc/3,240/139 LE. Watcom 10.5 /of+ /5r
  /otexan /zp1. Pinned actors2.c movedummyplayers, moveplayers and
  movefallers, selecting RRRA and disabling RANDCORRECT, match directly
  at 0x24c58/461/36 LE, 0x24e28/924/29 LE and 0x251d8/820/21 LE.
  Retain the Deer player stride 0x623 and full user-def layout. The faller
  hit helper is Deer's diagnostic at 0x24c30, not the hunt-hit replacement.
- Reconstruct move_actors 0x25550/296/18 LE using the matching actors4.c
  countdown and reduced actor loop. The first candidate has the same size
  but schedules the xrepeat load first, keeps nexti in SI rather than DI,
  and reloads sectnum after the first test. Give sectnum a short local
  before the tests, as in the reference: every instruction matches, with
  no register hints, inline kernels or byte patches.
- The marker finder, menus1.c menu selector (menu 110 selects zero in Deer),
  Escape-release latch, empty updates and diagnostic entries all match
  directly. Preserve load_player_header's five-argument ABI and ret 4.
  Source signatures retain the register/stack declarations needed by callers.
- All 30 bodies / 3,141 bytes / 139 LE sites qualify. Preserve 99 separate
  original layout bytes, complete range continuity and relocation identities.
  Remove the exhausted actor_updates.asm. No inline, guards, copied or
  folded operands are introduced. All 42 regressions and the full original
  size/SHA/LE acceptance gate pass. Compiler exited; gameplay smoke skipped.
  Evidence: work/actor-movers-probe/qualification.log, original.bin/.lst,
  per-function .c/.pkl and linked binaries, integrated-spans.pkl,
  acceptance.log and attribution.json.


## 2026-12-01 direct C map/sector helpers and overhead-map research

- Freeze map_sector 0x27980/7,980/301 LE. Watcom 10.5 /of+ /5r
  /otexan /zp1. The pinned sector1.c checkcursectnums, ldist, dist,
  findplayer, findotherplayer, doanimations, getanimationgoal, setanimation,
  animatecamsprite and operaterespawns match directly with the full 0x623
  Deer player structure. Keep Deer's myconnectindex at 0xcf65e and
  screenpeek at 0xbf562 distinct. Animation queue updates, carried players,
  sprite z/history, interpolation and sound calls retain their exact order.
- player1.c forceplayerangle, hits, hitasprite and hitawall match directly.
  The reduced setpal retains the original palette-address check and notice
  fallback. menus3.c palto matches with its original retrace kernel.
  Recover diagnostic names from the pinned executable's actual notice text;
  preserve AL versus EAX zero returns and stack pops 8/12 where present.
- The nearest-player queries require six and three six-byte klabs kernels.
  Intrinsic abs candidates emit 311 versus 306 and 212 versus 209 bytes;
  keep the measured branch/neg kernels. The palette wait is 14 bytes.
  Verify bodies, source calls and executable sequences; three mutated
  quoted-body probes reject. No guards are introduced in the integrated C.
- Initial RRRA drawoverheadmap emits 3,741 versus 4,191 bytes. Deer adds a
  status-1 marker loop before the connected-player loop. Reconstruct its
  extra next-sprite short and preserve the measured unusual use of picnum
  as the subsequent sprite-array index for size/shade/palette/cstat.
  Candidate becomes 4,108 bytes. /ot, /otex, /otexn and /ol or /ol+ do not
  solve the mismatch. Stack/register choices remain, including 0x10c versus
  0x118 frame allocation. All original call targets are now represented.
- Complete-instruction qualification can reproduce all 4,191 bytes and
  121 LE sites with 79 guards / 3,404 guarded bytes (maximum 178), but it
  is not integrated. Keep the drawing body in assembly and retain this
  candidate for a narrower context/layout probe; do not count it as C.
  Next: resolve local allocation around the added marker loop before
  qualifying the drawing body again.
- Integrate the 49 exact bodies / 3,647 bytes / 180 LE sites; preserve
  142 layout bytes and the 4,191-byte drawing assembly with 121 LE sites.
  Verify full original range continuity and all 301 relocation identities.
  Credit 3,579 compiler bytes and 68 inline bytes. The full original
  size/SHA/LE gate and all 42 regressions pass. Compiler exited; gameplay
  smoke skipped. Evidence: work/map-sector-probe/direct-compile.log,
  qualification.log, overhead-qualification.log, qualified-draw_overhead_map.pkl,
  original.bin/.lst, per-function .c/.pkl and linked binaries,
  integrated-spans.pkl, negative-inline-probes.log and acceptance.log.


## 2026-12-01 C overhead-map layout qualification

- Continue the frozen 0x27a60/4,191/121 LE renderer. Watcom 10.5 /of+
  /5r /otexan /zp1. Local renaming does not affect CODE, but declaration
  order does: nextp first yields 4,154 versus the baseline 4,108 bytes;
  moving it after the sprite pointer yields 4,157; a long nextp yields
  4,093. Keeping nextp in the added loop's block yields 4,091. Changing
  long to int or using K&R/register parameters does not solve the layout.
  Dead address-taking expressions for parameters/vectors have no effect.
- The drawing calls use promoted 32-bit arguments. Correct the candidate's
  rotatesprite declaration to twelve long values; it matches the untyped
  experiment exactly. Angle/flag narrowing in the original probe added
  unwanted extensions and altered the register graph. The promoted scalar
  candidate emits 4,057 bytes but still requires 3,462 guarded output bytes.
- Compare grouped persistent coordinates and vectors without adding inline
  code or fake data. A three-long coordinate struct plus promoted drawing
  arguments emits 4,070 bytes and reduces complete-instruction guards to
  3,130 bytes, from 3,404 in the prior baseline. Other groupings and local
  layouts do not improve this measured bound. Integrate this qualified
  candidate as an intermediate C restoration; leave further guard reduction
  within the active goal rather than claiming a pure-C renderer.
- All 92 guards are unique against both raw compiler input and sequential
  replacement state. Every region follows complete instruction boundaries;
  maximum output is 143 bytes. All relocation identities/addends are retained,
  with no operand copies/folds. All 4,191 bytes / 121 LE sites qualify.
  Every changed and duplicate guard preimage rejects: 184 negative probes.
- There are 416 inline bytes: mulscale 10x5, mulscale16 6x6,
  dmulscale16 18x18 and klabs 1x6. Verify the quoted instruction bodies,
  source call counts and executable kernels independently. Four changed
  body probes reject. Conservative compiler credit is 645 bytes after
  subtracting all guard and inline bytes, including overlaps.
- Replace draw_overhead_map.asm with C; keep its one-byte layout entry.
  Complete original size/SHA/LE acceptance and all 42 regressions pass.
  The compiler exited; gameplay smoke skipped. Evidence:
  work/map-sector-probe/qualification-overhead_struct_coords_promoted.log,
  overhead_struct_coords_promoted.c/.pkl, overhead-final/draw_overhead_map.c/.pkl,
  qualified.pkl, negative-guard-probes.log, negative-inline-probes.log,
  acceptance.log and attribution.json. Next: reduce persistent-value
  register/stack layout differences, or restore remaining player/hunt units
  while retaining this candidate and measured guard baseline.


## 2026-12-01 C player input collection and weapon dispatch

- Freeze player_input 0x298ac/7,076/226 LE. Adapt pinned player3.c getinput
  to Deer: different button positions, three speed levels, forward/backward
  handling, sector hitag 2003, constant mouse aiming, movement/activity
  fields at player offsets 0x60f/0x613/0x617 and periodic hunt-key polling.
  Preserve full 0x623 player stride and the packed ten-byte input layout.
- A KB_KeyPressed-style explicit nonzero comparison retains the original
  SETE/AND sequence. Keep clear_sneaking and get_sneaking before the main
  definition: Watcom retains their 0/24 entries and expands the latter in
  get_player_input, public offset 84. A separate jumping temporary preserves
  the original delayed loc.bits write. A volatile sneak local declared
  before the other booleans retains the original stack-resident value.
- Initial long/long mulscale9 declaration emits widened sine loads at
  sintable-2; qualification correctly rejects the changed LE targets.
  A long/short declaration matches the unprototyped experiment's CODE,
  fixups and externals, preserving short word loads and explicit signed
  extension into EDX. Use the typed declaration. The best input candidate
  emits 1,793 versus 1,786 bytes. Twenty-one unique complete-instruction
  guards retain original scheduling, stack slots and branch encoding:
  376 output bytes, maximum 55. No copied/folded operands. Every changed
  and duplicate preimage rejects: 42 negative probes.
- Both hunt weapon dispatchers match directly, including their five-entry
  tables and trace/error paths. Eight empty/zero/notice helpers also match
  directly. The input C span includes all three helper/main definitions.
  All 2,117 bytes / 165 LE sites qualify. Preserve 52 standalone alignment
  bytes and process_player_input 0x2a0f0/4,907/61 LE in assembly; define
  the removed shoot entry address for its remaining call.
- Count four six-byte mulscale9 kernels (24 inline bytes), 376 guard bytes
  and 40 verified jump-table data bytes separately. Credit 1,677 compiler
  bytes. Verify both tables against pinned code targets and verify all
  quoted inline bodies/calls/sequences. Three modified-body/data probes
  reject. Full original size/SHA/LE acceptance and all 42 regressions pass.
  Compiler exited; gameplay smoke skipped. Evidence:
  work/player-input-probe/qualification-input_vol_sneak_first_short.log,
  input_vol_sneak_first_short.c/.pkl, final/get_player_input.c/.pkl,
  qualified.pkl, integrated-spans.pkl, qualification.log,
  negative-guard-probes.log, negative-attribution-probes.log and acceptance.log.
  Next: reconstruct the remaining movement routine using player4.c and
  Deer's already restored prediction path as references.


## 2026-12-01 C main player movement

- Freeze process_player_input 0x2a0f0/4,907/61 LE. Adapt the pinned
  player4.c common movement path using the already restored prediction
  code and original instructions. Preserve Deer's removed vehicle/water
  branches, forced health 32/shield zero, gravity/landing callbacks,
  768 jump-counter threshold, tagged sectors, activity/footstep handling,
  smaller view adjustments, recoil and 250/-90 clamps. Retain both original
  sector checks and trace calls. Check wide word loads carefully: a DWORD
  load followed by SAR 16 references the field two bytes after its operand.
- Review each state field against the instructions, including loogcnt at
  0x210 and scuba_on at 0x555; do not substitute unrelated timers/counters.
  Compile-time checks confirm player size 0x623, OnMotorcycle 0x5ad,
  NotOnWater 0x5d5 and recoil/at59b 0x5a9. Watcom 10.5 /of+ /5r
  /otexan /zp1 emits 4,888 raw code bytes.
- The initial long ksgn formal emits a widened signed-byte read with a
  different sync LE target. Balancing against a later read inflates one
  region to 1,417 bytes and requires a copy/fold. Correct the formal to
  signed char, matching the original byte load/sign extension. This removes
  the copy/fold and reduces total guards from 2,412 to 1,440 bytes.
- Explicit square temporaries do not improve the bound (1,457 guarded
  bytes); integer trace-index formals and restoring extra upstream local
  declarations leave the 1,440-byte bound unchanged. Keep the simpler
  reviewed baseline. Seventy-five unique complete-instruction guards have
  maximum output 115. All 4,907 bytes and 61 LE sites qualify; every
  changed/duplicate preimage rejects (150 negative probes). No operand
  copies/folds remain.
- Keep klabs 6x6, ksgn 1x8, sgn 2x9 and mulscale 2x5: 72 inline bytes.
  Compiler intrinsic abs emits the original CDQ/XOR/SUB comparisons.
  Verify all quoted bodies, call counts and executable sequences; four
  changed-body probes reject. Credit 3,395 compiler bytes conservatively.
- Remove the exhausted process_player_input.asm; its CODE inventory row
  is unchanged and its one-byte alignment remains separate. Together with
  the previous input/weapon restoration, all 7,076 original unit bytes and
  226 LE sites remain registered and contiguous. Full size/SHA/LE acceptance
  and all 42 regressions pass. Compiler exited; gameplay smoke skipped.
  Evidence: work/player-move-probe/process_player_input.c/.pkl, original.bin/.lst,
  qualification.log, qualified-process_player_input.pkl,
  negative-guard-probes.log, negative-inline-probes.log and acceptance.log.

## Trophy recording, score files and rankings: qualified C

- Restore ten routines, 2,093 bytes / 134 LE sites, from the original Deer
  instructions using /4r /s /or /of+ /5r /otexan /zp1. Six match directly;
  four retain 18 guarded instruction regions totaling 351 output bytes
  (maximum 77), with no operand copies/folds. Credit 1,742 compiler bytes.
- Direct sprite indexing retains absolute sprite-field relocation identities.
  A cached sprite pointer lost those references; reject it rather than hiding
  that mismatch. Read/write ABI clobbers include EAX/EBX/EDX. The record-copy
  helper writes only four score bytes plus three initials, but ranking slots
  and stack temporaries retain the original 15-byte structure size.
- Preserve unsigned high-score comparisons, the 91-byte persistence block,
  existing error paths, the 20-hit limit, per-tile eligibility and arithmetic,
  score counters and notices. Keep species names tied to tile IDs.
- Keep 10 alignment bytes separate and remaining trophy_render.asm at 0x53e37;
  all 7,044 aggregate bytes and LE identities remain contiguous/registered.
  Mutated/duplicate guard preimages reject (36 probes). Full original size,
  SHA-256 and relocation acceptance passes, as do all 42 regressions.
  Compiler exited; gameplay smoke skipped. Evidence: work/trophy-probe/
  original.bin/.lst, qualification.log, negative-guard-probes.log,
  integrated-spans.pkl, remaining.bin, acceptance.log and attribution.json.

## Trophy display, initials and scope: qualified C

- Restore all remaining trophy_render instructions as nine C spans, 4,907
  bytes / 403 LE sites, with /4r /s /or /of+ /5r /otexan /zp1. Six match
  directly; three retain 28 guarded regions totaling 565 output bytes,
  maximum 51. Five unchanged external operands are copied; no folds.
- The 2,145-byte initials editor matches directly with its five-target table
  after delaying local initialization to the original lifetimes and using
  the drawing-call clobbers. The 657-byte key translator matches directly
  only when last_scan is volatile; signedness or removing its own pragma
  did not repair the read/clear scheduling. A separate local promoted sector
  index restores the original widened sprite/sector reads and all LE targets.
- Preserve the summary's independent early returns. A nested else-if chain
  merged two drawing calls and was rejected before integration. Its remaining
  differences are register allocation and scheduling. Scope preparation keeps
  the checked dimensions, centering arithmetic, tile copy and transparency
  mask; scope drawing preserves its pixel loops and three sprite passes.
- Exclude only the two verified dispatch tables (160 bytes) from coverage.
  Both wrong-table probes reject; all 56 mutated/duplicate guard probes reject.
  Credit 4,182 compiler bytes, no new inline instructions. Keep 34 layout
  bytes separate. The entire former trophy unit preserves 7,044 bytes and
  537 LE sites across 19 C spans plus 44 alignment bytes; remove exhausted ASM.
- Full original size/SHA/LE acceptance and all 42 regressions pass. Compiler
  exited; gameplay smoke skipped. Evidence: work/trophy-display-probe/
  qualification.log, integrated-spans.pkl, negative-guard-probes.log,
  negative-data-probes.log, acceptance.log and attribution.json.

## Water animation and shotgun/rifle controls: qualified C

- Restore 19 routines, 2,987 bytes / 197 LE sites, using Watcom 10.5
  /4r /s /or /of+ /5r /otexan /zp1. Fourteen match directly. Five retain
  36 complete-instruction guards, 842 output bytes, maximum 174, two
  unchanged external operand copies, no duplicate folds. Credit 2,065
  compiler bytes after excluding 80 verified state-table data bytes.
- Reload logic writes frame.next (offset 16), not frame.duration. The first
  candidate differed at precisely the two field operands; correcting that
  field yields direct matches for both reload routines. A local short rifle
  angle preserves the original word add/mask/sign-extension sequence.
- Preserve unsigned rifle ceiling backup/restore loops around hitscan,
  shared Build sine-vector conventions, original checks, notices, trophy
  recording and damage. Water animation and both ammo-switch controls
  match directly. Explicit shotgun x/y temporaries reduce its guard output
  from 128 to 110 bytes. Volatile rifle parameters worsen allocation to
  near-whole-span guards; keep ordinary parameters and locals.
- All 72 mutated/duplicate guard probes and both wrong-table probes reject.
  Preserve 38 separate layout bytes and exact remaining shotgun/tail ASM;
  all 8,764 aggregate bytes and original relocation identities stay registered
  and contiguous. Full size/SHA/LE acceptance and all 42 regressions pass.
  Compiler exited; gameplay smoke skipped. Evidence: work/hunt-actions-probe/
  qualification.log, integrated-spans.pkl, *-remaining.bin,
  negative-guard-probes.log, negative-data-probes.log, acceptance.log and
  attribution.json.

## Shotgun firing, pistol and bow: qualified C

- Restore 17 C routines, 3,959 bytes / 204 LE sites, with Watcom 10.5
  /4r /s /or /of+ /5r /otexan /zp1. Twelve match directly; five retain
  52 instruction guards totaling 1,366 output bytes (maximum 119), plus
  one guarded 36-byte dispatch-data adjustment. No operand copies/folds.
  Credit 2,557 compiler bytes, no new inline instructions.
- Keep all nine shotgun pellet cases, ammo spread, signed sector backup /
  restore loops and hit processing. Compiler case labels move; validate its
  36-byte prefix, unique case targets, public entry and local OMF contracts,
  then guard/remap the table's raw addends to the original case entries.
  All original LE site/class/target identities pass after linking. Each of
  nine independently changed table targets rejects, as do all 106 changed /
  duplicate guard preimages. Attribution verifies the exact table-patch
  operands and mapping before excluding it as data; four negative probes pass.
- Preserve pistol vertical RNG mask 0x2000 literally in the second branch.
  The bow state machine matches directly with an explicit equal-state return.
  Both ammo selectors match directly when loaded count is assigned zero,
  avoiding an unnecessary old-state local. Combined-angle and short-spread
  shotgun variants had larger guards; retain the baseline.
- Keep 34 new layout bytes and exact 1,746-byte hunting-action remainder at
  0x56cee; remove the exhausted shotgun_fire.asm. All 5,739 bytes across both
  original groups retain placement and relocation identities. Full original
  size/SHA/LE acceptance and all 42 regressions pass. Compiler exited;
  gameplay smoke skipped. Evidence: work/hunt-weapons-probe/qualification.log,
  integrated-spans.pkl, *-remaining.bin, negative-guard-probes.log,
  negative-data-probes.log, acceptance.log and attribution.json.

## Snow and animal tracks: qualified C

- Restore nine C routines, 1,723 bytes / 66 LE sites, using Watcom 10.5
  /4r /s /or /of+ /5r /otexan /zp1. Four match directly; five retain
  19 guarded instruction regions totaling 340 output bytes, maximum 62.
  No operand copies/folds or new inline instructions. Credit 1,383 compiler
  bytes. All 38 mutated/duplicate guard preimages reject.
- The widened snow head-list read at 0x2175cc refers to the short at
  0x2175ce: status 801. The index-800 candidate failed relocation balancing
  and was corrected before integration. Explicit sector/position locals and
  materialized validation reduce the snow guard to 190 bytes. A combined
  helper-context probe retained an unwanted call and was not integrated.
- Preserve statuses 802/804, short track ages, capacity/reuse and original
  error paths, z-range placement, field initialization and level-dependent
  tiles. Volatile destination stores preserve original initialization order,
  reducing each creation guard from 80 to 42 bytes. Keep the smaller void
  aging-loop form; explicit returns and post-increment loops were worse.
- Keep 23 layout bytes; remove exhausted hunt_actions.asm. Together with the
  prior weapon restorations all 8,764 original bytes and 467 LE identities
  remain registered across 45 C spans plus 95 layout bytes. Full original
  size/SHA/LE acceptance and all 42 regressions pass. Compiler exited;
  gameplay smoke skipped. Evidence: work/hunt-tracks-probe/qualification.log,
  integrated-spans.pkl, negative-guard-probes.log, acceptance.log and
  attribution.json.


## 2026-12-02T00:41:30.370194+00:00 hunting-world setup and timing

- Restore twenty C routines, 2,927 bytes / 156 LE sites, with Watcom 10.5
  /4r /s /or /of+ /5r /otexan /zp1. Fourteen match directly; six need
  33 complete-instruction guards / 705 bytes, maximum 114. Credit 2,222
  compiler bytes. One identical absolute counter operand copy; no folds
  or new inline instructions. All 66 negative guard probes reject.
- Explicit long index locals retain address calculations. Intrinsic abs
  and long wind-angle arithmetic reduce guards to 54 upwind bytes and
  151 bytes per track/drop dispatcher. Wide-formal/pointer variants change
  original word/DWORD LE targets and are rejected; alternate hunt-clock
  ordering increases the guard to 140 bytes and is rejected.
- Preserve the unwrapped wind-angle test, unsigned timers, original range
  states, target status/sizes, map bit fills and constant boar tile with
  its redundant level comparison. Keep droppings insertion's observed
  callsite register contract and verify its complete compiled context.
- Split residual source into draw_hunt_map (1,146), move_range_targets
  (378), hunt_projectiles (1,730), plus 27 layout bytes. NASM reproduces
  every residual byte; the original 6,208-byte unit remains contiguous.
- Full pinned size/SHA/LE acceptance and all 42 tests pass. Compiler exited;
  gameplay smoke skipped. See work/hunt-world-probe/qualification-final.log,
  integrated-spans.pkl, negative-guard-probes.log, acceptance.log,
  attribution.json and checkpoint.json. Remaining whole assembly upper
  bound: 73.141469%; projected remaining time: 40.8 hours.


## 2026-12-02T00:47:30.369670+00:00 range targets, arrows and score

- Restore five C routines, 1,510 bytes / 34 LE sites, with Watcom 10.5
  /4r /s /or /of+ /5r /otexan /zp1. Score display matches directly.
  Four routines retain 27 complete-instruction guards / 458 bytes, maximum
  57; credit 1,052 compiler bytes. No operand copies/folds or new inline
  assembly. All 54 changed/duplicate preimage probes reject.
- Preserve statuses 808/809, signed sprite lists, position/sector rollback,
  collision and trophy callbacks, velocity direction, target cstat updates,
  arrow initialization, unsigned score rollover and five-digit rendering.
  Widened target operands pick xvel at +0x20, yvel at +0x22 and sine1536.
- Nonvolatile arrow stores reduce guards to 167 bytes; stepwise unsigned
  score addition reduces them to 32. Volatile score/target variants are
  worse. Reject the initial arrow-notice binding at 0x59304 via relative
  call identity balancing; the original target is 0x5a250.
- Preserve all 2,108 original bytes across C, four separate layout bytes
  and 594 bytes of residual hit-target dispatch assembly. Full pinned
  executable size/SHA/LE acceptance and all 42 tests pass. Compiler exited;
  gameplay smoke skipped. Evidence: work/hunt-projectiles-probe/
  qualification-final.log, negative-guard-probes.log, acceptance.log,
  attribution.json and checkpoint.json. Whole assembly upper bound is
  72.936803%; projected remaining time is 40.7 hours.


## 2026-12-02T00:57:13.876935+00:00 hunting map and target-hit dispatch

- Restore two C spans, 1,718 bytes / 68 LE sites, with Watcom 10.5
  /4r /s /or /of+ /5r /otexan /zp1. Map guards: 623 instruction bytes,
  19 regions, maximum 106. Target-hit guards: 149 instruction bytes,
  five regions, maximum 47, plus one 40-byte dispatch-data guard.
  Credit 743 compiler bytes after conservative attribution. Preserve 22
  separate alignment bytes. Remove both exhausted assembly sources.
- Map fixed-origin locals remain materialized only for icons/player;
  direct wall coordinates reduce guards from 902 to 623. Pointer-loop
  variants change original LE targets and fail balancing. Retain the
  previously attributed NBlood menus3.c/PRAGMAS.H source/license notice.
  Preserve two six-byte mulscale16 and eight eighteen-byte dmulscale16
  kernels, 156 inline bytes total.
- Indexed sprite accesses, volatile hit counters and separate flag writes
  reduce target-hit guards from 487 to 149 bytes. Three identical absolute
  operand copies, no folds. Keep signed-short abs with CWDE to preserve
  -32768; the ordinary-C volatile-read alternative increases body guards
  to 233. Its seven-byte inline kernel is counted as assembly.
- Verify all ten original dispatch targets and exact first data guard
  before excluding 40 table bytes from instruction attribution. All 50
  negative guard probes and 17 independent table/inline probes reject.
- Full pinned executable size/SHA/LE acceptance and all 42 tests pass.
  Compiler exited; gameplay smoke skipped. Evidence: work/hunt-map-hit-probe/
  qualification-final.log, negative-guard-probes.log,
  negative-attribution-data-probes.log, acceptance.log, attribution.json
  and checkpoint.json. Whole assembly upper bound:
  72.790135%; projected remaining time: 40.8 hours.


## 2026-12-02T01:06:43.516901+00:00 hunt statistics and feedback

- Restore thirteen C routines, 2,119 bytes / 104 LE sites, with Watcom 10.5
  /4r /s /or /of+ /5r /otexan /zp1. Eight match directly. Five retain
  nineteen complete-instruction guards / 475 bytes, maximum 67; one identical
  absolute operand copy, no folds or new inline. All 38 negative probes
  reject. Credit 1,644 compiler bytes.
- Use ordinary short kill_icon only in draw_kill_info: its original promoted
  read is a DWORD at 0xab0e plus SAR16. Volatile reads target 0xab10 and fail
  balancing. The corrected renderer matches all 554 bytes directly.
  Registration retains volatile dead icon reads. Explicit flag/aggregate
  locals and alternate reset forms do not improve the accepted guards.
- Preserve feedback call topology with seven distinct helper declarations,
  all bound to 0x59fbc. Three source paths share their original common call.
  The initial single-declaration form merges two original calls and fails
  relative-call balancing; nine independent aliases add two unwanted calls
  and also fail. Nine source calls must emit the original seven calls.
- Preserve kill mappings/digits, status bits, decoys, unwrapped wind checks,
  game-mode byte 0x53c, signed elapsed clocks, speech probability and event
  priority. All 7,024 original bytes / 320 LE identities remain registered
  across C, four residual source units and 24 separate alignment bytes.
- Full pinned executable size/SHA/LE acceptance and all 42 tests pass;
  compiler exited and gameplay smoke skipped. See work/hunt-status-probe/
  qualification.log, negative-guard-probes.log, acceptance.log,
  attribution.json and checkpoint.json. Whole assembly upper bound:
  72.470271%; projected remaining time: 40.6 hours.


## 2026-12-02T01:15:49.368257+00:00 status, bait and mirror setup

- Restore seven C spans, 2,990 bytes / 141 LE sites, with Watcom 10.5
  /4r /s /or /of+ /5r /otexan /zp1. Ammo/pickup match directly; five spans
  use 52 complete-instruction guards / 1,147 bytes, maximum 86. No operand
  copies/folds. All 104 guard mutations/duplicate probes reject.
- Keep the wind local in memory and mask its high byte: status-renderer
  guards fall from 469 to 362. Stage bait-distance sums and initialization:
  nearest-bait guards fall from 375 to 273. Preserve all three paths and
  the original wind/RNG calls; six absolute-value kernels total 36 inline
  bytes. Reordered mirror-count/sector locals reduce guards to 124.
- Verify all five ammo table targets, including the duplicate rifle target,
  before excluding 20 data bytes. All five changed LE targets and two
  inline body/call mutations reject. Credit 1,787 compiler bytes.
- Preserve status811/810 heads (widened operands +2), zvel-indexed water bob,
  lifetime, landing/gravity, original invalid-sector deletion/decay path,
  throw/pickup gates, quotes, sounds and redraw clocks. Mirror setup uses
  floor tile7059 as measured in Deer; pinned NBlood premap.c uses wall
  mirrors and must not be transplanted unchanged.
- All 3,715 original bytes / 171 LE identities remain contiguous across C,
  twenty alignment bytes and 705 bytes of residual mirror rendering.
  Full pinned executable size/SHA/LE acceptance and all 42 tests pass;
  compiler exited and gameplay smoke skipped. Evidence: work/hunt-bait-probe/
  qualification-final.log, negative-guard-probes.log,
  negative-data-inline-probes.log, acceptance.log, attribution.json and checkpoint.json.
  Whole assembly upper bound: 72.121499%; projected remaining time: 40.3 hours.


## 2026-12-02T15:50:19.657589+00:00 mirror and CD/DPMI helpers

- Restore twelve C routines, 1,821 bytes / 75 LE sites. Nine match directly;
  three need nineteen complete-instruction guards / 561 bytes, maximum 117.
  Preserve 50 alignment bytes. No copies/folds; all 38 negative guards pass.
  Credit 1,220 compiler bytes. Full pinned executable size/SHA/LE acceptance
  and all 42 tests pass. Compiler exited; gameplay smoke skipped.
- Default per-file flags /of+ /5r /otexan /zp1; cd_error_handler omits /of+
  and marks game_exit aborting, yielding its exact 20-byte tail-jump body.
  The callback object offset 0x4a2f0 means logical 0x5a2f0, not 0x4a2f0.
- Reuse attributed NBlood dpmi.c register layouts, retaining Deer's different
  size+16 rounding, far-pointer/segment globals and EDX free-selector field.
  MSCDEX takes drive in request ECX and version in EBX. Audit source field
  semantics independently of byte-guard qualification; fix initial wrong
  ECX/EDX and EAX/EBX hypotheses before integration.
- Declare int386 preserving ECX, segment read preserving EDX, and the empty
  pointer-segment pragma modifying no registers. This removes unnecessary
  ECX/GS saves and makes allocation/free exact. Callback-install clobbers
  and game-CD return clobbers restore direct output. Correct request-store
  order and unsigned-byte version comparison make detection exact.
- Mirror explicit pointer reads remove a copied operand and reduce the
  largest guard from 258 to 117; keep 514 guarded bytes plus six abs and one
  scale kernels (40 inline bytes). All four changed inline body/call probes
  reject. Preserve floor-plane draw, shade mapping and animated row swap.
- Evidence: work/hunt-mirror-cd-probe/qualification-final.log,
  negative-guard-probes.log, negative-inline-probes.log, acceptance.log,
  attribution.json and checkpoint.json. Whole assembly upper bound:
  71.884121%; projected remaining time: 40.5 active hours,
  excluding the approximately 14.3-hour requested pause.


## 2026-12-02T16:11:25.637447+00:00 runtime handle store

- Restore sixteen C entries, 1,524 bytes / 43 LE sites; credit 685 compiler
  bytes. Five match directly; eleven need 33 guards / 839 bytes, maximum 82.
  Seven guards fold repeated references; one copies a preserved reference.
  All 66 preimage probes and the wrong context-target probe reject.
  No new inline. Complete executable size/SHA/LE acceptance and 42 tests pass.
- Distinguish tree stores from file handles. Packed layouts are 300/252/6
  bytes. Bind active_handle to DATA 0x14d44; declare save-context at 0x8a19c
  preserving all but EAX and nonreturning restore at 0x8a1d1 with EAX/EDX.
  Preserve original callback and allocation clobbers.
- Use /zp1 throughout, /of+ except the one-byte empty entry; select /os,
  base /4r /s /or, or /5r /otexan per function. Bounded /4r speed and /ox /os
  variants did not improve selected output. Retain last-entry's one-time
  negative-slot gate and shared cross-span epilogues. Only E8 direct calls
  contribute relative call identities; recognize only the known restore
  context jump as a nonreturning call equivalent.
- Exhaust setup; retain mutation/search/storage assembly totaling 4,492 bytes,
  each reassembled against its frozen original. Update CODE registration.
- Evidence: work/handle-runtime-probe/qualification-final.log,
  negative-guard-probes.log, negative-context-target.log, acceptance.log,
  attribution.json and checkpoint.json. Whole assembly upper bound:
  71.750839%; projected remaining time: 41.1 active hours.


## 2026-12-02T16:22:19.138895+00:00 runtime handle search and storage

- Restore seventeen C entries / 2,356 bytes / 47 LE identities, retaining
  one alignment byte. Credit 795 compiler bytes; no new inline. All 48 guards
  account for 1,561 instruction bytes, maximum 272 in search. Eleven guards
  fold repeated references; no copies. All 96 preimage and two wrong shared
  error target probes reject. Full pinned size/SHA/LE acceptance and 42 tests
  pass; compiler exited, gameplay smoke skipped.
- Select per-function /os, base, or /5r /otexan with /of+ /zp1. Int-wide search
  locals with explicit short comparisons increase output/guards; revert.
  Explicit store caching worsens node lookup; revert. Keep qualified profile
  objects separate. Current search C still needs 395 guarded bytes out of 419.
- Preserve packed 2,048-byte blocks, node owner at 240/free link at 8, cyclic
  links and sorted record-block insertion, 2024/record_size capacity, eight
  nodes per block and reserved-block flags 0x400/0x800. Preserve negative
  search child slots and predecessor state on leaf misses.
- Bind shared abort tail 0x8a3f9 to a context pointer and 0x8a98e to a store
  pointer. Recognize only known unconditional jumps in the bounded qualifier;
  reject conditional-tail speed/base variants instead of relaxing identities.
  Original instructions remain authoritative; focused pinned NBlood source
  search found no matching private pool implementation.
- Exhaust search/storage assembly and update CODE inventory. Mutation remains
  2,135 bytes. Evidence: work/handle-storage-probe/profiles.log,
  qualification-final.log, negative-guard-probes.log,
  negative-context-targets.log, acceptance.log, attribution.json, checkpoint.json.
  Whole assembly upper bound: 71.596154%; projected remaining time:
  41.3 active hours, excluding the requested pause.


## 2026-12-02T16:31:21.027140+00:00 runtime handle tree mutations

- Restore nine C entries, all 2,135 bytes / 42 LE sites. Erase wrapper matches
  directly; eight retain 48 guards / 1,490 bytes, maximum 145. Three guards
  fold repeated references; no copies. Credit 645 compiler bytes, no new
  inline. All 96 guard and two shifted-target negative probes reject. Full
  pinned executable size/SHA/LE acceptance and 42 tests pass; compiler exited,
  gameplay smoke skipped.
- Select /4r /otexan for insertion, /5r /otexan for node deletion, /os for
  the rest, retaining /of+ /zp1. Base, /5r /os and /4r speed profiles are
  bounded alternatives. Caching path pointers with int counters and short
  indexing reduces path-shift guard bytes from 60 to 48.
- Preserve split thresholds 54 and 24/30, leaf/internal widths 2/3, root depth
  limit/error 5, 228-byte root copies, flags and generation/status updates.
  Audit both borrowing directions and parent merge propagation against the
  original instructions; preserve the left-merge parent-slot restoration,
  right-sibling preference and early exits. Main deletion still needs 859
  guarded bytes; do not credit its complete span as compiler-generated C.
- Exhaust the mutation ASM unit and update CODE inventory; shared epilogues
  retain original addresses. Evidence: work/handle-mutation-probe/profile
  logs, shift-refine.log, qualification-final.log, negative-guard-probes.log,
  negative-targets.log, acceptance.log, attribution.json and checkpoint.json.
  Whole assembly upper bound: 71.470655%; projected remaining time:
  41.4 active hours, excluding the requested pause.


## 2026-12-02T16:46:14.278674+00:00 MemCheck settings and logging

- Restore ten C entries / 2,131 bytes / 160 LE sites. Credit 1,544 compiler
  bytes, no new inline. Two direct matches; eight retain 25 guards / 587 bytes,
  maximum 91. No folds/copies. All 50 preimage and two shifted-target probes
  reject. Final pinned executable size/SHA/LE acceptance and 42 tests pass;
  compiler exited and gameplay smoke skipped.
- Preserve Pascal ABI via #pragma aux (__pascal). A bare aux declaration
  silently resets linkage/calling convention. /os produces the best reporter;
  speed/base variants guard substantially more. Log open uses the base profile;
  the three-byte empty entry omits /of+. Byte bitfield spelling generates the
  same code; revert it. Keep the variadic formatter cursor and cleanup store.
- Independently decode formatter argument order: 0x878f takes Search Heap
  from DATA 0xd430 and Permit Code Writes from 0x14860. Correct initially
  reversed descriptive bindings; the correction removes 49 guard bytes.
  Settings now credits 1,188 of 1,462 bytes. Guard qualification alone cannot
  prove a draft's semantic names or argument meanings.
- Retain mc_log_detail.asm, 15 bytes / one LE site at 0x81758, because it
  enters another function's frame at 0x81745. Independent C adds absent calls
  and fails balancing. Preserve that shared entry and the normal flush tail
  at 0x5aedd. Update the CODE inventory for all 2,146 original bytes.
- Evidence: work/memcheck-settings-probe/profiles.log, bitfields.log,
  qualification-final.log, semantic-audit.log, negative-guard-probes.log,
  negative-targets.log, acceptance-final.log, attribution.json, checkpoint.json.
  Whole assembly upper bound: 71.170235%; projected remaining time:
  41.4 active hours, excluding the requested pause.


## 2026-12-02T16:58:04.016053+00:00 MemCheck operation tracing and validation

- Restore seventeen C entries / 1,972 bytes / 103 LE sites. Six match directly;
  eleven retain 50 guards / 1,098 bytes, maximum 65. Two realloc guards fold
  repeated references; no copies. Credit 874 compiler bytes, no new inline.
  All 100 preimage and two shifted-target probes reject. Full pinned
  executable size/SHA/LE acceptance and 42 tests pass; compiler exited and
  gameplay smoke skipped.
- Preserve frameless /os callback/activity entries and exit; framed /of+ /os
  wrappers and validators; /of+ /5r /otexan entry/realloc. AL-return predicates
  and Pascal stack order/cleanup are explicit. Keep the 22-byte descriptor (24-byte stack reservation),
  unsigned range arithmetic, signed overlap test, zero-length exception,
  source -6 sentinel, reentrancy guard and original callback state.
- 0x6398f builds context text with no explicit arguments. Arguments pushed
  before its call belong to the enclosing variadic diagnostic; retain the
  original role/pointer/length order. Do not invent a number-format API.
- Checked realloc preserves null-pointer suppression restoration, margins,
  unsigned overflow threshold, lookup cases, record removal/registration,
  pointer adjustment, trace bit, count and failure diagnostics.
- Keep 37-byte mc_slow_active.asm at 0x6211f, referencing original shared
  predicate interiors 0x6211c/0x620fa. Update CODE inventory for all 2,009
  original bytes / 106 LE identities. Evidence: work/memcheck-trace-probe/
  profiles.log, qualification-final.log, negative-guard-probes.log,
  negative-targets.log, acceptance.log, attribution.json and checkpoint.json.
  Whole assembly upper bound: 71.000179%; projected remaining time:
  41.6 active hours, excluding the requested pause.


## 2026-12-02T17:14:20.698419+00:00 MemCheck allocation and heap hooks

- Restore twenty-six C entries / 2,413 bytes / 102 LE sites. Three match
  directly; twenty-three retain 70 guards / 1,242 bytes, maximum 48. Two folds,
  no copies. Credit 1,171 compiler bytes; no new inline. All 140 preimage and
  two shifted-target probes reject. Full pinned size/SHA/LE acceptance and
  42 tests pass; compiler exited, gameplay smoke skipped.
- Correct descriptor size: 22 packed bytes, rounded to 24 on the stack.
  Constructor clears 0x16 and lookup copies 0x16; filename/line are at 14/18.
  Fix previous trace declarations and notes, plus guard-check return type.
  Recompile all seventeen existing trace spans: unchanged bytes/fixups/guards.
- Preserve raw allocation/free ABI, overflow failure scratch behavior,
  record callbacks, original adjustment masks, guarded/unguarded operations,
  two-byte vs far guard checks, zero-argument context builder and diagnostic
  argument order. Basename length is byte-truncated; do not normalize paths.
  Location formatter returns its call result. Far interfaces use C __far,
  not hand-written segment/loop bodies.
- Mostly /of+ /os /zp1; checked formatting, marking and end-guard writer use
  /5r /otexan; origin-prefix omits /of+. Constructor retains only 19 guarded
  bytes out of 106. Probe size/base/speed before selecting the final objects.
- Preserve 11 thunk/alignment bytes at 0x635bf: db 0 plus two near jumps. The
  next true function begins 0x635ca inside the old misdecoded listing.
  Update CODE inventory for all 2,424 original bytes and shared return targets.
- Evidence: work/memcheck-heap-probe/profiles.log, qualification-final.log,
  descriptor-correction.log, negative-guard-probes.log, negative-targets.log,
  acceptance.log, attribution.json and checkpoint.json. Whole assembly upper
  bound: 70.772335%; projected remaining time: 41.8 active hours,
  excluding the requested pause.


## 2026-12-02T17:35:21.472139+00:00 MemCheck tree startup and file wrappers

- Restore thirty-two C entries / 2,614 bytes / 211 LE sites. Thirteen exact;
  nineteen retain 56 guards / 1,190 bytes, maximum 80. Four folds, one copy.
  Credit 1,424 compiler bytes; no new inline. All 112 preimage and two shifted
  target probes reject. Full pinned size/SHA/LE acceptance and 42 tests pass;
  compiler exited, gameplay smoke skipped.
- Correct current-record reader (0x75eac) and EAX pointer/size query
  (0x626b2 -> 0x73dfe) interfaces. Rename the misleading end-of-tree/shutdown
  names and represent the size argument/result explicitly. The two affected
  existing C spans recompile exactly; full build includes all corrected headers.
- Keep bootstrap sentinels 26/27/0xff1a, danger-zone minimum and update order,
  environment retry latch, original recursion/early returns, callback order,
  failure dispatch, status sign extension and tree filename/count behavior.
  Signed % expresses the single original remainder calculation. Do not add
  cleanup to early initialization failures.
- Mostly /os with original frame selection; heap trace/bootstrap/shutdown use
  /5r /otexan. Watcom rejects ES in the attempted helper clobber declaration
  (E1122); revert and retain guarded segment-save bytes.
- Keep 14-byte mc_tree_first.asm because a four-byte relative helper call
  cannot map to the original short shared-tail displacement. Preserve all
  2,628 bytes / 212 LE identities and shared entries. Evidence:
  work/memcheck-tree-probe/profiles.log, interface-correction.log,
  es-compile.log, qualification-final.log, negative-guard-probes.log,
  negative-targets.log, acceptance.log, attribution.json and checkpoint.json.
  Whole assembly upper bound: 70.495264%; projected remaining time:
  42.0 active hours, excluding the requested pause.

### MemCheck banner and trace formatting — 2026-12-02T17:55:26+00:00

- Restore 16 functions / 616 bytes / 45 LE sites from memcheck_banner and
  memcheck_trace_format. Fourteen direct, two mixed (seven guards / 133 bytes;
  maximum 54). Compiler gain 483 bytes; no inline assembly. Preserve the
  28-byte relocated switch table and 273-byte stack metric in assembly. The
  table obscured the initial disassembly; next getter starts at 0x88cf4.
- Prefer a switch with case 1 selector substitution falling through to case 2,
  with a separate local frame selector. Mutating the argument instead loses
  original EBX/ESI allocation; the initial if-chain guards 259 bytes. Final
  /of+ /os formatter guards 131 bytes. Simple getters use /os; severity uses
  /5r /otexan with a two-byte jump to the existing shared Boolean tail.
- Scratch qualifier uniqueness must reject overlapping pattern occurrences.
  Use find(pattern, first+1), matching production apply_c_code_patches, rather
  than non-overlapping bytes.count(). Fourteen preimage and two shifted-target
  negative probes reject. Full pinned executable and all 42 tests pass.
- Preserve signed short depth/repeat comparisons and signed error-index upper
  bound. Keep the original lack of a negative-index check. Evidence lives in
  work/memcheck-report-probe: probes, qualification-final.log, negative logs,
  acceptance.log, attribution.json and checkpoint.json. Whole assembly upper
  bound 70.401286%; ETA 42.7 active hours.

### MemCheck register/exception reports and options — 2026-12-02T18:06:39+00:00

- Restore the complete 1,717-byte / 108-LE-site unit as 16 C functions. Ten
  direct, six mixed (nine guards / 205 bytes; maximum 41). Compiler gain
  1,512 bytes; no new inline. Preserve all shared returns and callback stubs.
- Give the 48-byte packed snapshot a volatile EFLAGS member rather than
  making every register volatile. Whole-structure volatile forces MOV/PUSH
  pairs for general registers (48 guarded bytes). The member qualifier
  preserves original flag reads and makes the 570-byte register dump exact.
- Explicit cdecl/Pascal clobbers remove GS saves: the selector description
  and exception report become exact. Match the existing script-parser
  evidence for the 0x5ac04 variadic printer's EAX-only clobber. Correct its
  shared variadic declaration and the setting/report return signatures.
- Keep /os, framed /of+, packed /zp1. /3r gives no scheduling improvement.
  Reverse the tick-loop equality to reproduce CMP EDX,EAX directly. Separate
  0x56/0x57 branches to obtain the original shared operation-assignment block.
- Preserve the bad-magic loader's zero return status and other original
  options/leak-report behavior. Eighteen preimage and two shifted-target
  negative probes reject; full pinned executable and 42 tests pass. Evidence:
  work/memcheck-register-probe/profiles.log, 386-*.log, qualification-final.log,
  interface-files.txt, negative logs, acceptance.log, attribution.json and
  checkpoint.json. Whole assembly upper bound
  70.107093%; ETA 42.6 active hours.

### MemCheck allocation compatibility wrappers — 2026-12-02T18:16:57+00:00

- Replace all five functions / 612 bytes / 14 LE sites from the misleading
  memcheck_stack_walk unit. One direct, four mixed: 13 guards / 214 bytes,
  maximum 64, compiler gain 398. Preserve shared epilogues 0x82742/0x82757.
- Keep zero-initialized allocation scratch, original operation tags and
  lookup status handling. The 0x88ebf realloc backend differs from the prior
  0x73e4d backend; foreign/untracked pointers keep result zero here.
- /of+ /os /zp1 is preferable to speed/base profiles. Top-level volatile
  pointer parameters preserve original stack homes. Explicit byte-selection
  branches reduce the free span from 86 guarded bytes initially to 49; the
  volatile realloc pointer reduces 147 to 105. The allocation byte-local
  alternative increases guards from 55 to 98; retain the wider operation
  local. Preserve descriptor size 22 with the original rounded stack slots.
- Twenty-six preimage and two shifted-target negative probes reject; pinned
  executable and 42 tests pass. No new inline. Evidence:
  work/memcheck-compat-probe/profiles.log, variants.py and variant logs,
  qualification-final.log, negative logs, acceptance.log, attribution.json
  and checkpoint.json. Whole assembly upper bound
  70.029653%; ETA 42.8 active hours.

### Configuration chooser — 2026-12-02T18:28:05+00:00

- Restore config_select at 0x10020: 773 direct compiler bytes / 40 LE sites.
  Keep three alignment bytes separately at 0x10325. No guards or inline.
- Reuse CONFIG_GetSetupFilename from NBlood/Redneck-Rampage-RE CONFIG.C at
  pinned revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353, preserving copyright,
  source credit and GPL-2.0-or-later notice. Deer omits DOS enumeration,
  retains numfiles=0 and the unentered menu/countdown/cleanup branches.
- /of+ /os yields 743 versus 773 bytes and needs 315 guarded bytes.
  /of+ /5r /otexan reproduces all bytes and LE targets exactly. Base needs
  359 guarded bytes. Use strlen intrinsic and verified checked-copy,
  byte-result command/key helpers, EAX-only printf/clock/free wrappers,
  and original unsigned timing. Do not discard the retained menu paths.
- Two shifted-target negative probes reject; pinned executable and all
  42 tests pass. Evidence: work/config-select-probe/profiles.log,
  qualification-final.log, negative-targets.log, acceptance.log, attribution.json
  and checkpoint.json. Whole assembly upper bound
  69.879248%; ETA 42.9 active hours.

### MemCheck names, stack metrics and calloc — 2026-12-02T18:40:52+00:00

- Restore 610 bytes / 39 LE sites in three C spans. The combined 301-byte
  metric table/body compiles directly. Operation name retains 43 guarded
  bytes; calloc retains 124 (seven guards total / 167 bytes). Compiler gain
  is 415 instruction bytes; separately exclude 28 verified table bytes.
- Initial combined flag test makes metrics 293 instead of 301 bytes, shifting
  every internal switch target by eight. An explicit local disabled Boolean
  preserves SETE/MOVZX/TEST and all 301 bytes / 28 LE identities under
  /of+ /os /zp1. Speed/base still move table targets and are rejected.
- Operation-name /os retains one scheduling guard. Volatile operation
  parameter worsens guards from 43 to 61; revert. Preserve far pointer ABI,
  19-character cap and terminator.
- Correct 0x8c024 to calloc and rename its existing adapter mc_calloc16,
  plus the unrelated free forwarding adapter mc_free_forward. Preserve
  modulo multiplication and original active/error behavior. Declaration
  order with /of+ /5r /otexan /zp1 reduces calloc guards from 152 to 124;
  volatile flags and reverse declaration alternatives are worse. Correct
  shared calloc and byte operation-name interfaces; the full build verifies
  all affected callers and the unchanged 18/12-byte adapters.
- Add exact-table validation to attribution before excluding its 28 data bytes.
  Whole denominator is now 513,920, standalone 191,975. Fourteen preimage,
  four external target and one internal table-target negative probes reject.
  Full pinned executable and all 42 tests pass. Evidence lives in
  work/memcheck-metric-probe. Whole assembly upper bound
  69.796856%; ETA 43.3 active hours.

### Registered replacements inside CACHE1D — 2026-12-02T19:05:51+00:00

- Restore initcache/agecache/kfilelength/kclose: 330 bytes / 24 LE sites,
  11 guards / 172 bytes (maximum 34), compiler gain 158, no new inline.
  Reference CACHE1D.C revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353;
  retain Ken Silverman attribution and BUILDLIC.TXT license.
- Add validated pinned-module partitioning so compiled C replaces its old
  object bytes in the actual image. Reject overlapping/cross-boundary spans,
  changed LE declarations and cuts through relocation operands. Transfer
  registered byte counts out of pinned-object attribution to avoid double
  counting; whole denominator remains 513,920.
- /ox initializer/aging, default length, /os close. Exact clobbers matter;
  /ob is unsupported (E1074). Explicit cold paths reduce aging guards from
  85 to 59, length 45 to 34 and close 40 to 25. Do not change unsigned 255
  group handling or add index/empty-cache checks absent in the original.
- Correct initial missing CODE registration (tuple versus list delimiter),
  check the imported four rows, and rerun the exact build. The first build
  still emitted old object bytes; only acceptance-final.log plus the measured
  330-byte transfer proves integration. Add independent C-source registration
  coverage to the eight new regression checks. All 50 tests pass; 22 preimage
  and four shifted-target negative probes reject.
- Evidence: work/cache-core-probe/profiles.log, loop-profiles.log,
  branch-profiles.log, qualification-final.log, fix-registration.py,
  check-registration.py, negative logs, acceptance-final.log, attribution.json
  and checkpoint.json. Whole assembly upper bound
  69.766111%; ETA 44.2 active hours.

### Cache removal / grouped-file shutdown — 2026-12-02T19:27:49+00:00

- Restore 385 bytes / 28 LE sites as suckcache and uninitgroupfile. Eight
  guards cover 318 bytes, maximum 122. Reclassify the shared two-byte REP
  MOVSD from guarded coverage into verified inline; distinct totals are
  67 compiler bytes, 316 guarded and two inline. No double counting.
- Keep the reference's DWORD count (cacnum-i)*sizeof(cactype), including its
  oversized forward copy. The C loop alternative needs 301 guarded bytes;
  the original minimal inline primitive under /4r /ot reduces this to 280.
  CPU/optimization-disable/register-keyword/explicit-return alternatives do
  not improve it. Large register/branch-layout guards remain and should be
  revisited; do not disguise these bytes as compiler-generated code.
- Preserve shared return targets in reportandexit, original cache scanning
  and merge order. Keep grouped-file reverse iteration and EAX-only kfree /
  close helpers; verify kfree's 0x336ad -> 0x61ba4 jump. Descriptor size is 12.
- Validate inline body/registers/call count, unique pinned instruction and
  guarded non-relocation coverage before reclassification. All 56 tests,
  16 guard-preimage and four shifted-target negative probes pass. Whole exact
  executable accepted. Evidence: work/cache-next-probe/*probes/logs,
  qualification-final.log, inline-coverage.py, acceptance.log, attribution.json
  and checkpoint.json. Whole assembly upper bound
  69.753074%; ETA 45.0 active hours.

### Grouped-file I/O and allocation wrappers — 2026-12-02T19:39:10+00:00

- Restore kread/klseek/kmalloc/kfree: 396 bytes / 24 LE sites, 267 compiler
  bytes and 129 guarded bytes in six guards (maximum 49); no new inline.
- Direct reference bodies initially require 331 guarded bytes. Moving
  native-file returns into explicit tails and reversing kread local order
  reduces its guards from 227 to 43. Explicit unsigned whence branches
  reduce klseek from 104 to 86. Keep invalid whence and missing-file results.
- Base /4r /s /or beats tested size/speed/frame profiles. Both five-byte
  engine wrappers are direct compiler-generated tail jumps.
- All 56 tests, 12 preimage negatives, six target negatives and full
  executable/LE acceptance pass. Evidence: work/cache-io-probe/*.log,
  original-rows.pkl, integrated-spans.pkl and checkpoint.json. Whole
  assembly upper bound 69.701121%;
  projected remaining work 45.3 active hours.

### Sprite lists and cache LZW compiler probes — 2026-12-02T19:52:40+00:00

- Restore eight sprite-list routines: 1,127 bytes / 72 LE sites, 339
  compiler bytes, 788 guarded bytes in 22 guards, maximum 116; no inline.
  The two top-level wrappers compile directly.
- Plain short-array source changes relocation bases by two bytes because
  it uses word loads where the original extracts the high half of a DWORD.
  Preserve wide reads only for promoted comparisons/indexing, retaining
  native short loads/stores elsewhere. Volatile wide C expressions prevent
  Watcom from folding them back into word loads. Preserve packed sprite
  size 44 and original read/store widths. Do not weaken target matching.
- /ox minimizes insert helpers to 69/49 guarded bytes; explicit deletion
  head-unlink/error tails under /4r /ot reduce them to 248 each. Change
  helpers still need 87 each with /5r /otexan; attempted explicit tails do
  not improve them. Base wrappers are exact. Further register-allocation
  and common-epilogue work remains useful.
- Leave initspritelists in the original object: original loops increment
  the index before writing with next/head array relocation bases minus two.
  Plain C writes use the unshifted bases. Next bounded hypothesis: explicit
  before-array aliases, post-incremented indices and retained old-index
  sprite pointers. Verify every new alias against the original targets.
- Cache LZW spans compress (0x31ae0 / 558) and uncompress (0x31d0e / 363)
  remain unregistered. Both entries preserve ECX. C clear/copy loops under
  six optimization profiles leave large guards (548/284 at best after ABI
  correction); memset/memcpy intrinsics give 534/284. A minimal REP helper
  experiment gives 533/296 and does not justify added inline assembly.
  No experimental inline primitive was integrated. Next hypothesis: make
  the dictionary-search/expansion cold tails explicit before revisiting
  spill-slot order. Evidence: work/cache-lzw-probe/*profiles.log,
  intrinsics.log, primitive-*.log and frozen source/OMF candidates.
- All 56 tests, 44 preimage and eight target negatives, and the complete
  exact executable/LE gate pass for the integrated sprite routines. Evidence:
  work/engine-sprite-lists-probe/*.log and checkpoint.json. Whole assembly
  upper bound 69.635157%; projected
  remaining work 45.7 active hours.

### Sprite-list initializer relocation bases — 2026-12-02T20:00:54+00:00

- Restore 226 bytes / 14 LE sites at 0x40c6e: 49 compiler bytes, 177 guarded
  in six guards (maximum 59), no inline. Use explicit head/next aliases at
  real array minus two, accessed only at indices one through array length.
- Field views at sprite+24/+26 retain stride 44. Ordinary old indices fold
  previous-link bases by two. A cached volatile short destination pointer
  preserves their original bases and beats volatile indices/direct stores
  (177 guarded versus 184/180/222). Base /4r /s /or beats the other tested
  profiles. Preserve all widths, counts, endpoints and EAX-only ABI.
- All 56 tests, 12 preimage negatives, six shifted-alias negatives and full
  executable/LE acceptance pass. Evidence: work/engine-sprite-init-probe
  source/OMF candidates, separate_previous-base.log, integrated-spans.pkl,
  negative-targets.log, acceptance.log and checkpoint.json. Whole assembly
  upper bound 69.625623%; ETA 46.0
  active hours. Next: improve native scheduling and pursue wall queries.

### Wall queries and wide-load representations — 2026-12-02T20:13:28+00:00

- Restore lastwall/sectorofwall/loopnumofsector: 369 bytes / 13 LE sites,
  131 compiler bytes, 238 guarded in 16 regions, maximum 33, no inline.
  Preserve the 8,192 walk bound, sector search/shortcut and loop counting.
- Ordinary short loads move original fixup targets by two bytes. Wide
  high-half expressions preserve the targets; a wall-26 / stride-32 view
  matches the previous-wall point2 read. Preserve EDX clobber on loop query.
- Explicit return/search tails reduce lastwall guards 49->44 and sector
  guards 155->143. Swapping independent end-range field reads gives 139.
  Plain nonvolatile wide expressions reduce loop-query guards 72->55.
  Other tested size/speed/frame/register/local-order alternatives do not
  improve these selected base /4r /s /or candidates.
- Six small C load probes (ordinary/volatile DWORD, signed bit-field,
  volatile bit-field/member and union views) all generate a DWORD load and
  SAR16 for an unknown pointer. In full queries, bit-field variants do not
  improve output; plain reads improve only the loop query. Keep actual
  target verification rather than generalizing from the small idiom.
  Evidence: work/engine-wide-load-research/results.log and
  work/engine-wall-query-probe/nonvolatile.log. Isolated sprite candidates
  are prepared to test the same hypothesis without touching production.
- All 56 tests, 32 preimage and six target negatives, and the final exact
  executable/LE gate pass. Evidence: work/engine-wall-query-probe/*.log,
  integrated-spans.pkl, update-loop.py, batch-counts.json and checkpoint.json.
  Whole assembly upper bound 69.600132%;
  projected remaining work 46.4 active hours.

### Placement/containment ABI and plain wide reads — 2026-12-02T20:25:37+00:00

- Restore setsprite/updatesector/dragpoint/inside: 690 bytes / 27 LE sites,
  222 compiler bytes, 468 guarded in 16 regions (maximum 153), no inline.
  Preserve placement/list updates, neighbor/fallback containment, bounded
  point dragging and the original parity/cross-product arithmetic.
- Verify register contracts rather than treating stack argument spills as
  saved registers. Inside clobbers EAX/EBX/EDX and preserves ECX; updatesector
  uses that preserved index. Setsprite also clobbers ECX. Match the same
  contracts on helper declarations. Packed descriptors stay 40/32/44 bytes.
- Plain DWORD high-half C reads reduce setsprite 92->43 guarded bytes and
  inside 174->106, preserving every original target. Select /5r /otexan,
  /4r /ot, /os and base /4r /s /or respectively for the four routines.
  Explicit cold tails, volatile-pointer-only tails and other profiles do
  not improve the selected output. Large drag/search guards remain.
- Apply four prepared sprite-list improvements: insert helpers gain nine
  compiler bytes each, delete helpers five each. Keep the old change-helper
  source because its plain-read variant regresses. Net compiler gain 250.
- All 56 tests, 64 preimage negatives, 12 shifted data/call targets and full
  executable/LE acceptance pass. Evidence: work/engine-placement-probe
  ABI/disassembly, profiles/layouts, qualification-final.log, batch-counts.json,
  negative logs, acceptance.log and checkpoint.json, plus
  work/engine-sprite-wide-opt-probe/results.json and qualified candidates.
  Whole assembly upper bound 69.551487%;
  projected remaining work 46.8 active hours.

### Cache file opening and tile animation — 2026-12-02T20:39:05+00:00

- Restore kopen4load/animateoffs: 461 bytes / 18 LE sites, 176 compiler
  bytes and 285 guarded bytes in 13 regions, maximum 133, no inline.
- Preserve 64 handles, archive/native priorities, forced group zero, unsigned
  case-table bytes and the original 13-byte prefix match. Match stack-based
  open/printf, observed open flag 0x200, exit(0), and existing CONST+359
  error string. Wrapper/formatter register-save evidence is saved in
  work/cache-open-probe/helper disassemblies.
- Moving native open to an explicit tail reduces guarded bytes 292->242;
  explicit group/file/byte phases reduce them to 222 (100 compiler bytes).
  Other tested profiles/local/store/flag variants do not improve it.
- Animation uses original clock/frame masks and signed remainders. Base
  /4r /s /or gives 76 compiler / 63 guarded bytes, best of tested profiles.
- All 56 tests, 26 preimage negatives, eight shifted targets and complete
  executable/LE acceptance pass. Evidence: work/cache-open-probe and
  work/engine-animation-probe sources, OMFs, profile/qualification/negative
  logs, acceptance.log and checkpoint.json. Whole assembly upper bound
  69.517240%; ETA 47.3 active hours.
- Next initgroupfile probe is frozen at work/cache-group-init-probe: 541
  bytes, public EAX-only clobber, open flags 0x202 and read permission 0x100.
  Keep the original group-count increment even when open fails, 12-byte
  signature checks, entry+12 truncation and cumulative/final offsets.

### Archive initialization branch/assignment layout — 2026-12-02T20:51:10+00:00

- Restore initgroupfile, 541 bytes / 31 LE sites: 386 compiler bytes and
  155 guarded in ten regions, maximum 22; no inline. Keep original header,
  allocation, directory/offset and error behavior, including the failed-open
  group-count increment. Stack open flags are 0x202/0x100; fatal string
  stays at CONST+315; public EAX-only ABI matches original saves.
- Ordinary source /os gives 17 compiler bytes; default profiles fail strict
  groupfil target placement around the shared return. Moving initialization
  after the early count/return fixes mapping and yields 67 compiler bytes.
  Explicit directory/error phases yield 308; original parenthesized
  allocation assignment/tests yield 386. Select base /4r /s /or.
  Preserve continuations after fatal helpers rather than changing source
  control flow merely to make relocation qualification easier.
- All 56 tests, 20 preimage negatives, 13 shifted data/call targets and full
  exact executable/LE acceptance pass. Evidence: work/cache-group-init-probe
  source/OMF/frozen rows, phases_old_assignment-base.log, profiles.log,
  qualification-final.log, negative logs, acceptance.log and checkpoint.json.
  Whole assembly upper bound 69.442131%;
  projected remaining work 47.5 active hours.

### Cache allocation C phases and overlap-safe copy - 2026-12-02T21:31:39+00:00

- Restore allocache, 879 bytes / 44 LE sites: 161 compiler bytes, 655 guarded
  in 17 regions (max 281), 63 inline (2 multiply + 61 reference copy).
  Base /4r /s /or; public EAX/EBX/EDX clobbers; preserve original error
  continuations, eviction/merge order, lock costs and descriptor limits.
- Pure C signed high product passes 100196 host pairs but worsens generated
  code. Explicit-phase C byte/descriptor copies with the multiply primitive
  guard 810/739 bytes; all-C variants guard 817. Both reference primitives
  guard 655. Ordinary layouts, clobber/profile variants do not improve it.
- Bulk memcpy's 712-guard candidate is rejected for overlapping ranges.
  Legal per-entry memcpy guards 775. Preserve the reference forward copy.
- Strict inline attribution pins source/ABI, original opcodes/positions and
  all guard maps. Copy starts at 0x206, not the preceding C ADD at 0x204.
  Both inline intervals are disjoint from guards; no double counting.
- All 64 tests, 34 preimage negatives, 15 shifted targets and complete exact
  executable/LE acceptance pass. Evidence: work/cache-allocation-probe
  sources/OMFs, combinations.log, nonoverlapping-entry-copy.log, host product
  test, negative logs, acceptance.log and checkpoint.json. Whole assembly
  upper bound 69.410803%; ETA 49.0 active hours.

### LZW C search/expansion and defined copy order - 2026-12-02T21:48:17+00:00

- Restore compress (558 bytes / 10 LE sites) and uncompress (363 / 9):
  232 compiler bytes, 689 guarded, no inline; base /4r /s /or for both.
- Compression explicit C phases plus intrinsic memset yield 494 guarded;
  short prefix assignment/test gives 459, explicit dictionary byte offsets
  select 447 in 18 guards (max 62). Cached prefix/sibling pointers, byte
  wrapping and tested size/speed profiles do not improve it.
- Decompression's prior /ox baseline guards 284; original DWORD high-half
  header read gives 275. Explicit phases/shared return/reverse loop select
  base with 242 in 12 guards (max 48). Keep its forward DWORD copy as C
  and preserve the padded count; do not assume memcpy overlap constraints.
- Preserve variable-width masks/correction, dictionary links, final code,
  compressed/raw headers, bit-count stopping and public ECX preservation.
- All 64 tests, 60 guard negatives, six shifted targets, 180 host reference
  compression/decompression/roundtrip cases and full exact executable/LE
  acceptance pass. Evidence: work/cache-lzw-phases-probe sources/frozen rows,
  phases.log, extra.log, pointers.log, host-test.log, negative logs,
  acceptance.log and checkpoint.json. Assembly upper bound including inline
  69.365660%; ETA 49.5 active hours for the whole goal.

### Cache transfer shared tail and C phase layout - 2026-12-02T22:06:50+00:00

- Restore kdfread/dfread/dfwrite together as cache_transfers, 1775 bytes /
  92 LE sites. Preserve the readers' cross-function branches to the writer's
  unlock/return tail. Select base /4r /s /or: 499 compiler bytes and 1276
  guarded in 20 regions (max 168), with no inline assembly.
- Ordinary source base guards 1763 bytes. Reader cold allocation, size
  normalization, refill and delta phases yield 1497; matching writer phases
  yield 1276. /ox and /os give 1369/1412. First-flush, spill, length/pointer
  and reference-copy alternatives do not improve it. Native stdio helpers
  clobber four registers; public transfer entries preserve ESI/EDI/EBP.
- Preserve zero-count initial processing, unsigned size/count normalization,
  block I/O/delta order, signed length promotion and final partial flush.
  Keep writer allocations on lock[0]; reader allocations use separate locks.
- All 64 tests, 40 guard negatives, 12 shifted targets, 60 host writer streams
  and 120 reader round trips pass. Initial full compiler run hit its actual
  three-minute limit and exited; unchanged-source retry passes the complete
  executable/LE gate. Evidence: work/cache-transfer-probe sources/frozen rows,
  per-variant logs, host-test.log, negative logs, acceptance-timeout.log,
  acceptance.log and checkpoint.json. Assembly upper bound including inline
  69.268563%; ETA 50.0 active hours for the whole goal.

### Cache diagnostic phases and BIOS attribution - 2026-12-02T22:18:59+00:00

- Restore reportandexit, 215 bytes / 15 LE sites: 39 compiler bytes,
  174 guarded in five regions (max 79), two inline bytes (BIOS INT 10).
  Select /od after base /4r /s /or; retain original shared-return transfer
  if exit returns. Bind format strings to original CONST addresses.
- Base ordinary/phased C guards 200; reversed initialization gives 196;
  size gives 211; /od phases give 174. Other register/control/pass variants
  do not improve it. Cached pointers and /ox fail field-target identity;
  /or- and /ol- are invalid pinned-compiler options. Remaining mismatch is
  loop placement, counter registers and stack allocation.
- Strict inline attribution pins source/ABI/opcode and disjoint guard maps.
  All 70 tests, ten preimage negatives, 13 shifted targets, 20 host diagnostic
  cases (including returning exit stub) and complete exact executable/LE
  acceptance pass. Evidence: work/cache-report-probe sources/frozen rows,
  profile/control/pass logs, host-test.log, negative logs, acceptance.log
  and checkpoint.json. All 5754 CACHE1D bytes are registered as C sources;
  only 1899 are compiler-attributed, with 3788 guarded and 67 inline.
- Whole assembly upper bound including inline 69.260974%;
  ETA 50.4 active hours for the full goal. Continue engine/library and
  guarded-byte restoration; complete source registration is not completion.

### Engine collision and cleanup C phase layouts - 2026-12-02T22:34:07+00:00

- Restore five ENGINE helpers, 706 bytes / 18 LE sites: 231 compiler bytes,
  475 guarded, no inline. krand (20) and flushperms (17) are entirely exact
  compiler output at base /4r /s /or; queue reset preserves all registers.
- clipinsidebox uses original wide point2 read and /5r /otexan: 211 guarded
  (six regions, max 63), down from 220 ordinary base. clipinsideboxline uses
  explicit product/front/back phases and /ox: 164 (six, max 98), versus 198
  ordinary /ox. Unsigned exposed products tie; other tested layouts lose.
- uninitengine explicit video/screen/palette phases reduce guards 179->100
  (six, max 46). Preserve original screen ownership and palette/free order.
  Inspect native helper preservation before narrowing clobbers to EAX.
  A standalone uninitvesa probe guards 31/32 bytes and is not integrated.
- All 70 tests, 36 guard negatives, 16 shifted targets, 100000 wall/line
  differential collision cases, 576 cleanup state/call-order cases, 100000
  modulo generator steps and full exact executable/LE acceptance pass.
  Evidence: work/engine-helper-probe sources/frozen rows, profile/layout/
  product logs, host-collision.log, host-state.log, negative logs,
  acceptance.log and checkpoint.json. Assembly upper bound including inline
  69.216026%; ETA 50.9 active hours for the full goal.

### Board I/O packed fields and accurate native write ABI - 2026-12-02T22:56:24+00:00

- Restore loadboard/saveboard, 871 bytes / 27 LE sites: 604 compiler bytes,
  267 guarded, no inline. Select base /4r /s /or for both. Preserve wire
  sizes, filename marker, version/open behavior, sprite order and native I/O.
- Strict packed count/sprite high-half reads resolve initial field-target
  failures. Native write_ clobbers EAX/EBX/EDX; initial EAX-only experiments
  are superseded and ineligible. Corrected loader guards 251, then promoted
  group-open flag gives 199 (ten guards, max 76). Saver guards 126, phases
  give 123, explicit 44-byte addressing gives 68 (five, max 24). Other tested
  profiles/layouts do not improve these selections.
- All 70 tests, 30 guard negatives, 27 shifted targets, 21 writer and 98
  loader host stream/state/I/O comparisons, and full exact executable/LE
  acceptance pass. Evidence: work/engine-board-probe sources/frozen rows,
  corrected-abi/layout logs, native ABI dumps, host-test.log, negative logs,
  acceptance.log and checkpoint.json. Assembly upper bound including inline
  69.098498%; ETA 51.4 active hours for the full goal.
- Next requalify read_/lseek_ callers with their EAX/EBX/EDX clobbers:
  initgroupfile, kread, klseek and both score I/O helpers. Audit saved in
  native-io-callers.json; current original-image identity remains verified.

### Native read/seek clobbers and unchanged current code - 2026-12-02T23:20:44+00:00

- Correct 14 declarations across 13 sources to EAX/EBX/EDX for native read/
  seek, including unused shared score declarations. Native save/restore
  evidence is in work/engine-board-probe. Open/close/strlen remain EAX-only.
- A two-call microprobe demonstrates unsafe outgoing-argument reuse with
  the narrower declaration: 25 bytes versus 29 with both argument reloads.
  The five actual callers still qualify with identical existing guards:
  initgroupfile 155, kread 43, klseek 86, save_best_scores 0, load_best_scores
  35. Cold-return/shared-result/score layout and profile variants do not
  improve them. Integrate no algorithm, profile or guard changes.
- Both new ABI regression checks, all 72 tests, 38 guard negatives, 55
  shifted targets and full exact executable/LE acceptance pass. Evidence:
  work/native-io-abi-probe corrected sources, frozen rows, current.log,
  layouts.log, clobber-microprobe.log, negative logs, acceptance.log and
  checkpoint.json. Attribution unchanged at 69.098498% assembly upper
  bound including inline; ETA 52.3 active hours for the whole goal.

### Palette grid and weighted nearest color - 2026-12-02T23:32:47+00:00

- Restore initfastcolorlookup/getclosestcol, 975 bytes / 42 LE sites,
  preserving pinned ENGINE.C semantics and unsigned byte types. Ordinary C
  memset replaces source clearbufbyte, with original clears still counted
  as guarded assembly. No new inline assembly. Net 141 compiler bytes.
- Initializer /os: 439 guarded (eight ranges, max 163); base 444, /3r 467.
  Speed/frame/all profiles reassociate distance-table fixup targets and fail
  strict identity; reject. Lookup /5r /otexan: 395 guarded (ten, max 74);
  base 398, /ox 430, /os 480, frame 454. Explicit minimum phases are worse.
- Pass 32 host table initializations, 131072 reference-index and independent
  exhaustive-distance queries, 72 regression tests, 36 guard negatives,
  19 shifted targets and full original-image/LE acceptance. Check grid and
  fallback paths, corner queries, ties, zero/positive weights, uniform and
  random palettes. Evidence: work/engine-color-probe sources, frozen rows,
  profile logs, host-test.log, negative logs, acceptance.log and checkpoint.
- Whole assembly upper bound including inline 69.071062%;
  cumulative whole-goal ETA 52.8 active hours. Next inspect palette/table
  loading or further renderer routines against the pinned reference.

### Table/palette loaders and cross-object renderer calls - 2026-12-02T23:42:47+00:00

- Restore loadtables/loadpalette, 809 bytes / 42 LE sites. Tables use base:
  122 compiler / 103 guarded (three ranges, max 58). Palette uses /ox:
  247 compiler / 337 guarded (five, max 221). No new inline assembly.
- Ordinary C quotient/remainder decomposition models scaled division;
  bounded palette product models scaled multiplication. Native instruction
  sequences remain guarded. Speed/frame table candidates change radarang
  target identity and are rejected. Other palette profiles are worse.
- Preserve shared initksqrt return entry 0x39993, signed packed palette count,
  loaded flags, failure behavior, I/O order, malloc/cache fallback, mode-6
  processing and both renderer object-4 LE calls. Scratch qualification uses
  native kind-8 identities; production verification stays unchanged.
- Pass 72 tests, 16 guard negatives, 30 shifted targets, 18 table scenarios,
  all 2048 reciprocal values, 720 palette state/call traces, all 84183 bounded
  product inputs and full original-image/LE acceptance. Evidence under
  work/engine-palette-io-probe: frozen rows, native audits, profiles,
  host-test.log, negative logs, acceptance.log, attribution and checkpoint.
- Assembly upper bound including inline 68.999261%; whole-goal
  cumulative ETA 53.0 active hours. Next inspect tile loading/allocation
  or additional engine routines against the pinned source.

### Tile I/O and permanent tile sizing - 2026-12-02T23:52:51+00:00

- Restore loadtile/allocatepermanenttile, 584 bytes / 37 LE sites. Base flags
  for both: loader 109 compiler / 271 guarded (11 ranges, max 97), allocation
  97 compiler / 107 guarded (four, max 57). No new inline assembly.
- Ordered power-table comparison reduces allocation guards from 123 to 107.
  Other qualified profiles are worse or tie; ordered speed/frame profiles
  alter strict table targets and are rejected. Preserve shared return code,
  signed size loads, MAXTILES 9216, cache and file behavior, timer callbacks,
  wrapping/truncated dimensions and size encoding.
- Pass 72 tests, 30 guard negatives, 27 shifted targets, 3456 loader host
  scenarios, 1710 allocator host scenarios and full original-image/LE gate.
  Evidence under work/engine-tile-probe: frozen rows, profiles, native ABI
  audits, host-test.log, negative logs, acceptance.log and checkpoint.json.
- Whole assembly upper bound including inline 68.959177%; cumulative
  whole-goal ETA 53.3 active hours. User requested wrap-up and pause;
  pause after this batch's push and exact-SHA CI observation.
