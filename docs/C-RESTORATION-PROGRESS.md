# C restoration progress

## 2026-12-01 at 09:54:53 UTC

The registered standalone spans total 194,204 bytes. Assembly source spans
account for 191,482 bytes (98.598%). Mixed C spans using code patches or detected
inline instruction declarations account for 1,903 bytes (0.980%). C spans
without those forms account for 819 bytes (0.422%).

The conservative assembly upper bound is 99.578%, counting each mixed span
entirely toward assembly. This denominator includes padding and embedded data
in registered spans. Pinned Build and library objects need separate instruction
attribution before a whole-program assembly percentage can be established.

The runtime zero-return function at 0x8c1ae now uses compiler-generated C for
all three bytes. Whole executable verification passed with the original
833,363-byte size and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298.

This is the first timestamped coverage checkpoint in this chat. A completion
estimate needs subsequent measured checkpoints using the same denominator.

## 2026-12-01T10:59:36+01:00

Restored both lexer character helpers at 0x1a044 and 0x1a078, covering 112
instruction bytes and three LE relocation sites. The original alignment bytes
remain in assembly. Watcom /of+ /ot reproduces the original return layout.

The same 194,204-byte standalone-span denominator now contains 191,370
assembly source bytes, 1,903 mixed C bytes, and 931 C bytes without
detected inline declarations or patches. The conservative assembly upper bound
is 99.520607%.

Since the first checkpoint, 112 bytes moved to C over 283 wall-clock
seconds. Linear extrapolation gives about 135 hours for the remaining
standalone-span upper bound at this observed rate. This estimate includes
observation and integration time, has only two measurements, and excludes
unmeasured pinned objects. Harder routines will change the rate. A whole-goal
completion time remains undetermined until those objects are attributed.

The whole executable again passed its pinned size and SHA-256 gate.

## 2026-12-01T11:05:46+01:00

The inventory notification helper and two adjacent actor stubs now compile
from C, replacing 33 instruction bytes. The data binding and relative call
remain exact. Assembly retains the alignment bytes. Whole-image verification
passed and Deer-RE's compiler process exited.

Of 194,204 standalone span bytes, C without detected inline declarations or
patches covers 964, mixed C covers 1,903, and assembly spans cover
191,337. The conservative assembly upper bound is
99.503615%. Cumulative linear extrapolation from 09:54:53 UTC
gives about 242 hours for this standalone scope. Whole-goal estimation
still needs pinned-object attribution.

## 2026-12-01T11:10:05+01:00

The interpolation update loop is now compiler-generated C, covering 52 bytes
and three LE relocations. Watcom /of+ /ol /ot reproduces the original
strength-reduced reverse loop and register allocation. Exact acceptance passed
using the locally staged DOSBox Staging 0.83.1 runner, which exited cleanly.

The fixed 194,204-byte denominator contains 1,016 C bytes without detected
inline declarations or patches, 1,903 mixed C bytes, and 191,285
assembly source bytes. The conservative assembly upper bound is
99.476839%. Cumulative extrapolation from the first checkpoint
now gives about 248 hours for the standalone scope. The whole-goal
estimate remains dependent on pinned-object instruction attribution.

## 2026-12-01T11:13:52+01:00

Interpolation registration now uses C for 83 instruction bytes. A guarded
prologue patch swaps the independent EAX-to-EBX copy and count load into ECX,
remapping the count operand's OMF relocation from offset 10 to 8.
The patch adds no instructions. Full pinned executable verification passed
through windowless DOSBox Staging and the runner exited. Focused guard checks
reject changed or duplicate byte patterns and verify the fixup remap.

The 194,204-byte standalone denominator contains 1,016 C bytes without
detected inline declarations or patches, 1,986 mixed C bytes, and
191,202 assembly source bytes (98.454203%).
The conservative assembly upper bound stays 99.476839%,
because the complete patched routine counts as mixed. Cumulative extrapolation
using the assembly-free-C rate now gives approximately 310 hours for
this standalone scope. Whole-goal attribution and estimation remain incomplete.

## 2026-12-01T11:17:18+01:00

The ammo and weapon notification wrappers now use C for 34 instruction bytes.
Their string bindings and relative calls are exact. The original six alignment
bytes remain separate assembly spans. Whole executable acceptance passed using
windowless DOSBox Staging, and the runner exited.

The 194,204-byte denominator now includes 1,050 C bytes without detected
inline declarations or patches, 1,986 mixed C bytes, and 191,168
assembly source bytes (98.436695%). Including mixed
spans fully gives an assembly upper bound of 99.459331%.
Cumulative extrapolation from the first checkpoint gives about 312 hours
for this standalone scope. Whole-goal attribution and estimation remain open.

## 2026-12-01T11:21:07+01:00

Restored the inverse interpolation loop (54 bytes) and both sector-space
predicates (73 bytes each). The predicates accept picture values 1022 and 1026
and use the original shared palette byte. Their 40-byte sector layout is
checked at compile time. Each predicate retains a guarded scale-LEA to SHL
encoding patch; the following TEST overwrites the affected flags. Original
alignment bytes stay in assembly. The full executable passed under windowless
DOSBox Staging and its runner exited.

A duplicated relocation outside its owning span was removed. A new verifier
guard rejects out-of-span sites. Focused negative checks cover this rejection
and changed or duplicate predicate patch patterns.

Of 194,204 standalone bytes, 1,104 use C without detected inline
declarations or patches, 2,132 use mixed C, and 190,968
remain in assembly spans (98.333711%). The conservative
assembly upper bound including mixed spans is 99.431526%.
Cumulative linear extrapolation gives approximately 296 hours for the
standalone scope. Whole-goal attribution and ETA remain outstanding.

## 2026-12-01T10:25:39+00:00 attribution audit

Run `python tools/code_attribution.py work/ci-build/RDH.EXE` after exact source
acceptance. This replaces the earlier all-mixed-spans method for future rate
comparisons. The report measures conservative code-bearing byte bounds.
Instruction-level classification remains incomplete. Embedded data and
alignment in assembly and pinned objects stay in the denominator.

Excluding 45 declared C data bytes leaves
194,159 standalone bytes. At least
2,487 bytes come from the compiler. Patch
replacement bytes account for at most 648 bytes.
The inline-containing C remainder has 56
unattributed bytes. The ESP auxiliary emits no instructions. Counting patch
bytes and that remainder conservatively gives a standalone assembly upper
bound of 98.719091%.

Pinned engine and library CODE sections add
321,945 bytes of unknown instruction
origin. The whole scope totals 516,104 bytes and has
an assembly upper bound of 99.518120%.

Reauditing commit 4595959 at 09:54:53 UTC with the same method gives
1,993 compiler bytes and
99.613838% whole-scope assembly as
an upper bound. The gain is 494 bytes over
1846 seconds. Linear extrapolation gives roughly
533 hours for the remaining whole-scope upper bound. This assumes the
observed rate also applies to pinned objects and harder routines. Irreducible
assembly and the eventual completion date remain uncertain.

Accounting checks passed and a wrong executable was rejected. This audit
changes measurement precision and scope, with no additional C restoration.

## 2026-12-01T10:29:50+00:00

Interpolation removal now uses C for all 131 original instruction bytes.
Instruction-free identities constrain ECX for the count and EDX for the first
bound read. The C source preserves both pre-loop bound reads and caches the
second read for the loop. A guarded prologue patch restores count/spill/bound
scheduling and removes a dead ECX-to-ESI copy; ESI is overwritten at the loop
head before its first use. A second patch replaces a scale LEA with the
original SHL. CMP overwrites flags before they are consumed. Both count and
bound relocations follow their loads.

Exact whole executable acceptance passed under windowless DOSBox Staging,
and the runner exited. Focused checks verify both operand remaps and reject
unexpected, duplicated, or unmapped patch inputs. The resolved blocker entry
was removed.

Whole code-bearing scope remains 516,104 bytes.
Compiler-origin bytes as a lower bound now total
2,593. The assembly upper bound including
patches, inline-containing C, and unattributed pinned objects is
99.497582%. The comparable timed baseline
gives a cumulative gain of 600 compiler bytes and projects approximately
499 hours for the remaining whole-scope upper bound, assuming this rate
continues through the harder and unattributed code.

## 2026-12-01T10:35:28+00:00

The user's requested NBlood/Redneck-Rampage-RE reference was inspected directly.
Its actors1.c at file revision 0752cbc8d55af21dfe77a33e15fedbd7b7b1bc31
contains the matching dointerpolations statement order. Moving the old-difference
copy after the saved-value store reproduces all 114 original bytes without
patches. The adapted source preserves the upstream copyright and GPL notice.
Unsigned intermediates express wrapping subtraction and addition, with the
signed fixed-point multiply retained in a six-byte inline auxiliary.
The upstream floor predicate also confirms the shared ceiling-palette check.
Deer's notification-only ammo/weapon functions retain their observed behavior.

Whole executable verification passed under windowless Staging. The runner
exited. Inline attribution verifies both auxiliary text and the unique six-byte
sequence in the pinned image, rejects changed auxiliary instructions, and
counts the remaining 108 bytes as compiler-generated C. Source acceptance
still requires the complete build gate.

The whole 516,104-byte scope has at least
2,701 compiler bytes and a conservative assembly
upper bound of 99.476656%, including the
six explicit inline bytes, patches, other inline-containing spans, and pinned
objects. The comparable baseline gain is 708 bytes. Cumulative extrapolation
projects about 490 hours for the remaining whole-scope upper bound,
assuming the measured rate continues through harder code and pinned objects.

Reference source:
https://github.com/NBlood/Redneck-Rampage-RE/blob/0752cbc8d55af21dfe77a33e15fedbd7b7b1bc31/actors1.c

## 2026-12-01T10:40:23+00:00

The NBlood reference MAKEFILE uses /5r /otexan. With /of+ retained for Deer's
frames, these options reproduce registration and both sector predicates
directly from C. The registration source now uses the attributed upstream
global-counter formulation. Their three code-patch entries were removed.
Interpolation removal also emits the original SHL directly, removing its
scale patch. Its single remaining guarded prologue adjustment still verifies
both operand remaps and rejects duplicated input.

The full pinned executable passed under windowless DOSBox Staging and the
runner exited. Whole scope remains 516,104 bytes.
Compiler-origin lower-bound bytes now total 2,724;
patch replacement upper-bound bytes total 650.
The whole-program assembly upper bound, including inline and unattributed
objects, is 99.472199%.
The comparable baseline gain is 731 bytes and the cumulative projection
is about 533 hours, assuming the same rate through harder code.

Keep these compiler settings per routine. The same options did not qualify
three larger patched candidates, so their production settings remain as
previously accepted.

Reference build settings:
https://github.com/NBlood/Redneck-Rampage-RE/blob/4109fb04260eaaddf9ccfcd5ef42bcd355b5f353/MAKEFILE

## 2026-12-01T10:44:33+00:00

Configuration defaults now uses C for 145 instruction bytes with no inline
instructions or code patches. An aggregate preserves the measured offsets of
Deer's packed settings fields, while upstream CONFIG_SetDefaults statement
order preserves the register allocation and stores. The three alignment bytes
remain in their own assembly span. The attributed reference is NBlood's
Redneck-Rampage-RE CONFIG.C. Address-based field names remain where semantic
identification needs further evidence.

All 17 data relocations and the complete pinned executable passed through
windowless DOSBox Staging. Its runner exited. The resolved attempt entry was
removed. The report confirms all 145 bytes are compiler-origin bytes.

Whole code-bearing scope remains 516,104 bytes.
Compiler-origin bytes now total at least 2,869.
The conservative whole-program assembly upper bound, including inline,
patches, and unattributed objects, is
99.444104%.
The comparable baseline gain is 876 bytes and linear projection is about
485 hours for the remaining whole-scope upper bound, assuming the
observed rate also applies to harder and unattributed code.

Reference:
https://github.com/NBlood/Redneck-Rampage-RE/blob/main/CONFIG.C

## 2026-12-01T10:48:52+00:00

Configuration key loading now uses C for 263 instruction bytes without inline
instructions or code patches. The reference CONFIG_ReadKeys supplies buffer
sizes, iteration, conditional key lookup and mapping order. Deer-specific
debug-aware buffer clearing preserves source-file and line arguments 298/299.
Natural destination/value/length argument order reproduces scheduling while
keeping the observed EAX/EDX/EBX and stack ABI. The action lookup declaration
matches its existing C implementation. The trailing NOP remains assembly.

All data relocations and helper calls match in the complete pinned executable.
Exact acceptance passed under windowless DOSBox Staging after the final source
edit, and the runner exited. Attribution confirms all 263 bytes are
compiler-origin bytes.

Whole scope remains 516,104 bytes, with at least
3,132 compiler bytes. The whole-program assembly
upper bound, including inline code, patches and unattributed pinned objects,
is 99.393146%. Comparable baseline gain is
1139 bytes; the elapsed-time projection is approximately 405 hours,
assuming the same rate through harder code and pinned objects.

Reference:
https://github.com/NBlood/Redneck-Rampage-RE/blob/main/CONFIG.C

## 2026-12-01T10:54:54+00:00

Gamepad setup now uses C for the complete 524-byte routine. The upstream
CONFIG_SetupGamePad provides the eight-button and two-axis loops. Deer-specific
debug source/line arguments and the byte-sized joystick port are preserved.
A Pascal auxiliary alias keeps debug arguments on the stack, and exact helper
clobbers reproduce the original frame without an added FS save.
Four guarded adjustments restore independent EDX-zeroing and local-buffer
address calculations to their original order. They preserve flags and register
results and leave relocation offsets unchanged. The natural destination/value/
length helper signature is retained.

Whole executable acceptance passed under windowless DOSBox Staging and its
runner exited. Focused checks reject changed or duplicated ordering sites.
Attribution conservatively counts all four ten-byte guarded replacements,
including unchanged line pushes, as 40 patch bytes. The remaining 484 bytes
are compiler-origin bytes as a lower bound.

Whole code-bearing scope remains 516,104 bytes.
Compiler-origin bytes total at least 3,616.
The assembly upper bound including patches, inline and unattributed objects
is 99.299366%. Baseline gain is 1623 bytes;
the cumulative elapsed-time projection is about 316 hours, assuming
the same rate applies to harder routines and pinned object code.

Reference:
https://github.com/NBlood/Redneck-Rampage-RE/blob/main/CONFIG.C

## 2026-12-01T10:59:15+00:00

Mouse and joystick setup now use C for 709 and 722 instruction bytes.
Original debug lines, mapping constants, axis scales, sensitivity, joystick
port and rudder state bindings are preserved. The formatter's observed EBX/ECX
preservation allows the scale-output address to remain live across formatting.
Five guarded ordering adjustments in each routine restore independent buffer
address formation and EDX zeroing to their original order. Five alignment
bytes remain assembly. The unused assembly macro include was removed.

The complete pinned executable passed under windowless DOSBox Staging and its
runner exited. Changed and duplicated ordering sites are rejected by focused
checks. Attribution counts 644 mouse bytes and 672 joystick bytes as compiler
origin, with the entire guarded replacements counted conservatively as patches.

Whole code-bearing scope remains 516,104 bytes.
Compiler-origin lower-bound bytes total 4,932.
The assembly upper bound including inline, patches and unknown pinned objects
is 99.044379%. Comparable baseline gain is
2939 bytes and cumulative linear extrapolation gives about 187 hours,
assuming the observed rate continues through harder code and pinned objects.

Reference:
https://github.com/NBlood/Redneck-Rampage-RE/blob/main/CONFIG.C

## 2026-12-01T11:03:17+00:00

Save-name loading now uses C for the complete 193-byte instruction span.
The short slot counter, 22-byte destination stride, 19-byte name reads,
debug lines, failed-open handling and incompatible-version exit are preserved.
An instruction-free identity retains the filename pointer in EDI. One guarded
entry reorder moves independent EDX zeroing ahead of pointer loading and
remaps the pointer operand from offset 1 to 3. The three alignment bytes remain
assembly. No inline instructions were introduced.

Full executable acceptance passed through windowless DOSBox Staging and its
runner exited. Focused checks verify relocation frame/target preservation and
reject changed or duplicated patch sites. Attribution counts 186 compiler
bytes and conservatively assigns seven bytes to the guarded replacement.

Whole scope remains 516,104 bytes and compiler-origin
lower-bound bytes total 5,118. Assembly upper
bound including inline, patches and unknown pinned objects is
99.008339%. Comparable baseline gain is
3125 bytes; cumulative elapsed-time extrapolation projects approximately
186 hours, assuming the same rate through harder code and pinned objects.

## 2026-12-01T11:07:16+00:00

The cache diagnostic display now uses C for its complete 158-byte instruction
span. The 12-byte cache entries, lock threshold 200, short row/index counters,
six-pixel row step, formatter and text-drawing ABI are preserved. The two
alignment bytes remain separate assembly. One guarded draw-call scheduling
adjustment moves the text-pointer relocation from offset 18 to 16 and restores
the original pre-call flag state. No inline instructions were introduced.

The pinned whole executable passed under windowless DOSBox Staging and its
runner exited. Focused checks verify the relocation target, reject changed
and duplicated patch patterns, and reject an unmapped operand.
Attribution counts 133 compiler bytes and 25 conservative replacement bytes.

Whole code-bearing scope remains 516,104 bytes.
Compiler-origin lower-bound bytes total 5,251.
The whole-program assembly upper bound including inline, patches and
unattributed objects is 98.982569%.
Comparable baseline gain is 3258 bytes, projecting approximately
189 hours at the observed cumulative rate. Harder routines and pinned
objects may change that rate.

## 2026-12-01T11:13:36+00:00

Setup-file writing now uses C for the complete 805-byte instruction span.
The unrolled setting writes, password string, player-specific aim mode,
ten weapon choices, controller sensitivity case, and script save/free calls
are preserved. Address-based names identify fields whose semantics still need
confirmation. The measured player stride is 1571 bytes and the choice-row
stride is 68 bytes.

A guarded aim-byte setup adjustment restores the original ECX reuse, mask and
loop initialization. Six operands, including a relative call, follow explicit
offset remaps. The early exit branch accounts for the five-byte length change.
Fifteen original alignment bytes remain assembly. No inline instructions were
introduced.

The pinned whole executable passed under windowless DOSBox Staging and its
runner exited. Focused checks verify target/frame/relative identity for all six
remaps and reject changed, duplicate or unmapped inputs. Attribution counts
744 compiler bytes and conservatively assigns 61 bytes to guarded replacements.

Whole scope remains 516,104 bytes, with at least
5,995 compiler-origin bytes. The assembly upper
bound including inline, patches and unattributed objects is
98.838412%. Baseline gain is 4002 bytes.
Cumulative elapsed-time extrapolation projects about 167 hours,
assuming the observed rate continues through harder code and pinned objects.

## 2026-12-01T11:18:57+00:00 setup-reader groundwork

Corrected internal CODE fixup placement in the C binder. Absolute references
now include the placed segment origin exactly once, and relative references
resolve against the actual code placement. Other target segments require
explicit support. Three regressions cover absolute placement, relative
resolution without a loader fixup, and rejection of an unsupported segment.
The six-entry controller dispatch probe qualifies with this binder.

The current full executable passed under windowless DOSBox Staging and its
runner exited. No production routine moved to C in this checkpoint. The full
setup reader remains assembly pending separate switch-table placement.

Whole-program assembly upper bound remains
98.838412%, including inline, patches and
unattributed objects. Cumulative rate extrapolation is now approximately
179 hours, including this compiler/binder investigation time and
assuming the same rate applies to harder code and pinned objects.

## 2026-12-01T11:30:16.157114+00:00 setup reader

Restored CONFIG_ReadSetup in C using the NBlood/Redneck-Rampage-RE
reference and Deer-specific offsets, settings, command-line overrides and
controller cases. All 1,859 instruction bytes and 230 LE fixups match.
The final one-byte NOP remains a separate alignment span.

Watcom /of+ /5r /otexan /zp1 reproduces defaults scheduling when the script
loader's register-preservation contract is declared accurately. A guarded
27-to-28-byte name-option adjustment keeps the index in EDX and argv in
EAX, restores its enclosing short branch, and remaps two absolute operands.
The script, audio and control reads, weapon-choice defaults and loop,
map-extension scan and complete switch otherwise come from the compiler.

The generated 16-byte macro template and six-entry table are checked before
being bound to the existing data spans. The table targets account for the
one-byte instruction adjustment; unexpected target sites, kinds, placements
or local references are rejected. Four regression tests cover valid binding,
data mutations, internal-reference mutations and operand remapping.

The current-source production build passed under windowless DOSBox Staging:
833,363 bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298.
The compiler process exited; gameplay smoke was skipped as requested.
Attribution adds 1,831 compiler-origin bytes and conservatively counts all
28 replacement bytes as authored instructions. No inline assembly was added.

Whole scope remains 516,104 bytes; compiler lower bound is
7,826 bytes. Assembly upper bound, including inline,
patches and unattributed objects, is 98.483639%.
From the 09:54:53 UTC baseline, cumulative elapsed-time extrapolation projects
about 139 hours remaining, assuming the observed rate continues through harder
code and pinned objects. This is a rate projection, not a completion promise.

## 2026-12-01T11:36:50.134259+00:00 audio initialization and hooks

Restored sound startup/shutdown, music startup/shutdown, and audio allocation
and free hooks from NBlood/Redneck-Rampage-RE SOUNDS.C. The six instruction
spans total 601 bytes and preserve all 29 LE fixups; seven alignment bytes
remain separate assembly spans. The remaining audio span starts at 0x2b6b0.
No code patches or inline instructions were required.

The original Sound Blaster configuration is passed by value as seven ints.
Serial multiplayer initialization limits voices to four and selects the
original mono/8-bit/8000-Hz arguments. Music initialization preserves MIDI
configuration and error handling. Allocation returns -1 for failure and zero
for success. Watcom /of+ /5r /otexan matches each complete span. Accurate
EAX-only helper clobbers avoid extra ECX/EDX saves in shutdown functions;
the variadic error helper retains its cdecl stack convention explicitly.

The current-source complete build passed under windowless DOSBox Staging:
833,363 bytes and the pinned SHA-256. The runner exited, and gameplay smoke
was skipped as requested. Compiler attribution increases by 601 bytes to
8,427 of 516,104 whole-scope bytes.
The assembly upper bound, including inline, patches and unattributed objects,
is 98.367190%. From the 09:54:53 UTC baseline,
cumulative elapsed-time extrapolation projects approximately 134 hours
remaining if the observed rate continues through harder code and pinned
objects.

## 2026-12-01T11:42:05.608224+00:00 sound loading and callback cleanup

Restored sound loading, its completion callback, and lock cleanup from the
NBlood/Redneck-Rampage-RE SOUNDS.C reference, preserving Deer-specific
behavior. The loader uses 14-byte name entries, 13-byte packed sound records,
and Deer's missing-file notice. The callback rejects indices outside 0..499,
updates six-byte owner records, resets the environmental actor state, and
marks the vacated owner slot. Deer has no upstream negative lump-lock path
or lump-lock cleanup loop. A volatile lock byte reproduces its read before
decrement. The sprite sector field is at byte 24 in a 44-byte record; sector
records are 40 bytes and actor records use the measured 71-byte stride.

The three routines match 596 instruction bytes and all 27 LE fixups with
/of+ /5r /otexan /zp1. No patches or inline instructions were required.
The adjacent empty menu-sound and file-music stubs add 14 exact compiler
bytes. Fourteen alignment bytes remain in separate assembly spans. Remaining
audio assembly is split around the restored callback and lock cleanup.
The callback declaration in sound startup now consistently uses a signed int.

The full current-source executable passed under windowless DOSBox Staging:
833,363 bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298.
The runner exited; gameplay smoke was skipped. Compiler lower-bound attribution
is 9,037 of 516,104 whole-scope bytes. Assembly upper bound,
including inline, patches and unattributed objects, is
98.248996%. Cumulative rate extrapolation from the
09:54:53 UTC baseline projects approximately 129 hours remaining, assuming
that rate continues through harder code and pinned objects.

## 2026-12-01T11:52:58.719129+00:00 sprite sound controls and panning

Restored sprite playback, sound stopping, environmental-sound stopping and
3D panning from NBlood/Redneck-Rampage-RE SOUNDS.C. Deer-specific invalid-index
notices and its distance behavior are preserved. Camera and player positions,
line-of-sight attenuation, environmental counts, lazy sound loading, angle
and distance scaling, and owner-specific voice panning follow the original.
The four instruction spans total 1,087 bytes and preserve all 49 LE fixups.
The final panning NOP remains a separate alignment span.

The three simple controls match 316 bytes without patches or inline code.
The complete panning body is 771 bytes. Watcom /of+ /5r /otexan /zp1 emits
767 bytes with a different temporary register choice before fixed-point
division. One guarded 89-to-93-byte adjustment restores EDX distance/EAX
sprite traversal and six relocated operands. Four guarded crossing branches
account for the expansion. Three regressions check operand identity, shifted
relative calls, rejected mutations/unmapped sites, and branch destinations.

The PRAGMAS.H divscale14 helper retains ten inline instruction bytes for the
64-bit intermediate. Watcom 10.5 rejects both __int64 and long long; scratch
logs preserve that evidence. No other inline instructions were added.
Attribution verifies the four helper statements, single use and unique
instruction sequence. It assigns 646 panning bytes to the compiler, 115 to
guarded replacements and ten to inline assembly. Total compiler gain is 962.

The full current-source executable passed under windowless DOSBox Staging:
833,363 bytes and pinned SHA-256. The runner exited; gameplay smoke was skipped.
Compiler lower-bound attribution is 9,999 of 516,104 whole-scope bytes.
Assembly upper bound including inline, patches and unattributed objects is
98.062600%. Cumulative rate extrapolation from the
09:54:53 UTC baseline projects approximately 124 hours remaining, assuming
the observed rate continues through harder code and pinned objects.

## 2026-12-01T12:09:59.012937+00:00 non-positional playback

Restored the 600-byte non-positional playback routine and three diagnostic
wrappers totaling 71 bytes. All 28 LE fixups match. The remaining 1,664-byte
positional routine now has its own xyz_sound assembly span. One alignment NOP
remains separate. The full current-source executable passed under windowless
DOSBox Staging: 833,363 bytes and pinned SHA-256. The checkout's runner exited;
gameplay smoke was skipped. Other checkouts' DOSBox processes were left alone.

Playback preserves the signed pitch endpoints, 32-bit absolute difference
before narrowing, random pitch, VOC/WAV loop and 3D branches, and volatile
lock updates. The real unsigned-long callback parameter is essential to the
Watcom allocation. Empty EAX/EDX ABI identities emit no instructions. Ordinary
C implements the absolute value; no inline assembly was added.

The accepted compiler body is 608 bytes. Guarded adjustments restore the
frame, replace its 104-byte pitch block with the original 96-byte block,
update seven crossing branches, and move three loop-index accesses to the
original stack slot. Four moved operands include two relative random calls.
Three regressions preserve target/frame/relative identities, reject altered
or unmapped inputs, and verify the branch contraction. Attribution assigns
448 playback bytes to the compiler and conservatively counts all 152 bytes
of replacements as authored. The wrappers add 71 compiler bytes without
patches, for 519 compiler bytes gained in this checkpoint.

Whole-scope compiler lower bound is 10,518 of 516,104 bytes.
Assembly upper bound, including inline, patches and unattributed objects, is
97.962039%. Cumulative rate extrapolation from the
09:54:53 UTC baseline projects approximately 134 hours remaining, assuming
the observed rate continues through harder code and pinned objects.

## 2026-12-01T12:26:55.222636+00:00 positional playback

Restored the complete 1,662-byte positional playback routine from the
NBlood/Redneck-Rampage-RE SOUNDS.C reference, retaining Deer-specific sprite
validation, mode guards, water pitch behavior and distance limits. Voice
limits, visibility attenuation, environmental scaling, competing voice
stopping, lazy loading, VOC/WAV paths and owner insertion are preserved.
The original reuses cx for pitch range before visibility/angle calls; that
observable behavior is kept. All 79 LE fixups match, and the final two-byte
alignment remains assembly.

The chosen /of+ /5r /otexan /zp1 body emits 1,670 bytes. Sixteen guarded patches
cover pitch input order, local slots, two crossing branches and owner
insertion. The owner block contracts by eight bytes and drops one redundant
count read. Its removed operand must have the exact OMF target, frame, kind,
width, relative mode, displacement and encoded addend of a retained count
reference. Missing or non-unique anchors and undeclared changes are rejected.
Five new tests cover those identities, missing references and the real owner
patch; all 18 current regressions pass.

The upstream divscale14 and klabs register helpers retain 16 inline bytes.
Explicit EAX clobbers avoid unwanted GS saves. Ordinary C/identity/qualifier
variants and a static C absolute-value helper were measured; the latter emits
a separate 16-byte function, and this compiler rejects __inline/_inline.
The accepted form minimizes measured authored bytes among these probes.
Attribution validates both helper bodies, uses and unique byte sequences.
It assigns 1,483 bytes to the compiler, 163 to guarded replacements and 16
to inline assembly. Remaining code is not claimed compiler-generated.

The final current-source complete executable passes under windowless DOSBox
Staging: 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298.
The checkout's runner exited; gameplay smoke was skipped. Whole-scope compiler
lower bound is 12,001 of 516,104 bytes. Assembly upper bound,
including inline, patches and unattributed objects, is
97.674693%. Cumulative rate extrapolation from the
09:54:53 UTC baseline projects approximately 128 hours remaining if the
observed rate continues through harder code and pinned objects.

## 2026-12-01T12:41:30.574923+00:00 mirror, viewport, cache and memory helpers

Restored eleven routines totaling 941 instruction bytes and 45 LE fixups:
five Deer notice wrappers, both usrhooks allocation/free paths, mirror
rendering, viewport sizing, tile marking and requested-tile caching. Nine
routines match without patches or inline instructions. Allocation preserves
the usrhooks.c line 37/66 debug calls, null handling and result codes. Mirror
rendering preserves tile dimensions, sprite shade, render passes and display
flags. Remaining player/level setup assembly begins at 0x2ca60 in its own
span; 51 alignment bytes remain separate assembly.

The premap.c viewport adaptation uses the measured packed settings fields.
Six guarded allocation adjustments total 58 bytes and move five absolute
operands explicitly. Its four source-level scale calls merge to three emitted
four-byte helper bodies, retaining twelve inline bytes for wide multiply/divide.
The attribution guard checks both statements, five declaration/call occurrences
and all three instruction sequences. The viewport contributes 293 compiler
bytes. The cache loop's intrinsic memset emits a shorter clear sequence;
a guarded 15-to-63-byte replacement preserves the original alignment template
and all 1,152 cleared flags. That routine contributes 102 compiler bytes.

The complete current-source executable passed under windowless DOSBox Staging:
833,363 bytes and the pinned SHA-256. The checkout's runner exited; gameplay
smoke was skipped. All 20 regressions pass, including five viewport operand
identities and rejection of an unmapped operand in the clear expansion.
Total compiler gain is 808 bytes. Whole-scope compiler lower bound is now
12,809 of 516,104 bytes. Assembly upper bound, including inline,
patches and unattributed objects, is 97.518136%.
Cumulative rate extrapolation from the 09:54:53 UTC baseline projects about
129 hours remaining if the observed rate continues through harder code and
pinned objects.

## 2026-12-01T12:54:13.125356+00:00 player resets and sprite cache

Restored six routines totaling 2,361 instruction bytes and 46 LE fixups:
player-stat initialization, weapon and inventory resets, sprite tile caching,
the Deer backdrop diagnostic and its empty common-sprite cache hook. Compared
premap.c and DUKE3D.H in NBlood/Redneck-Rampage-RE, preserving their attribution
and license notices. Deer retains its 1,571-byte packed player stride, seventeen
weapon slots, measured settings offsets, field initialization order and reduced
four-case sprite cache. In particular, the stat reset retains Deer's unconditional
weapon selection and cleared kickback, rather than the upstream conditional.

Weapons (241 bytes), inventory (491), backdrop (17) and empty cache (7) compile
exactly without patches. The stat reset contributes 1,233 compiler bytes with
six guarded register/scheduling replacements totaling 115 bytes. Their maps
preserve six absolute operand identities across the reordered stores and loads.
Three empty ABI identities select AH, BL and ECX without emitting instructions.
The sprite cache contributes 252 compiler bytes; its empty mask identity avoids
a redundant move, leaving one five-byte independent shift/address scheduling
swap. No inline instructions were added. Fourteen alignment bytes remain
separate assembly. Remaining pre-stat and player setup routines are registered
as their own 917- and 1,008-byte assembly spans.

The production executable passes the full windowless DOSBox Staging gate:
833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including every LE relocation. The checkout's runner exited and gameplay smoke
was skipped. All 20 regressions pass. Compiler gain is 2,241 bytes; the total
lower bound is 15,050 of 516,104 code-bearing bytes. Assembly upper bound,
including the unchanged 44 verified inline bytes, patches and unattributed
objects, is 97.083921%. Extrapolating cumulative gain since the actual
09:54:53 UTC baseline gives about 115 hours remaining, assuming the measured
rate continues through harder routines and pinned objects.

## 2026-12-01T13:02:33.177262+00:00 pre-level player reset

Restored resetprestat at 0x2d284: 917 instruction bytes and 43 LE sites.
Compared NBlood/Redneck-Rampage-RE premap.c against the original Deer routine,
retaining packed player/settings fields, the sprite queue fill, seventeen-slot
weapon conventions, conditional inventory reset and remote-bomb conversion,
multiplayer access keys, food/drink state, and single/multiplayer spawn counts.
The measured sprite queue amount is cached and written back at both original
points. The 3-byte alignment span remains unchanged.

Ordinary C emits 924 bytes. Six guarded replacements total 241 bytes, retaining
original global clear scheduling, zero/register choices, cached amount handling
and the seven-byte net encoding difference. All 26 affected absolute operands
have explicit identity-preserving maps, including moved globals and the
multiplayer load. The existing verifier rejects unmapped overlapping operands.
No inline instructions or empty register constraints are used in this routine.
Compiler contribution is 676 bytes; the source-backed whole-scope lower bound
is now 15,726 of 516,104 bytes.

The complete production gate passes at 833,363 bytes and the pinned SHA-256,
including LE relocation records. All 20 regressions pass. Windowless DOSBox
Staging exited and gameplay smoke was skipped. Assembly upper bound, including
inline, patches and unattributed objects, is 96.952940%.
Cumulative rate extrapolation from the actual 09:54:53 UTC baseline gives
approximately 114 hours remaining, assuming that rate continues through the
remaining harder routines and pinned objects. The 1,008-byte prelevel assembly
is the next adjacent restoration candidate; the overall goal remains active.

## 2026-12-01T13:10:27.825870+00:00 main level initialization

Restored the prelevel adaptation at 0x2d73c: 1,005 instruction bytes and
60 LE fixups, with its 3-byte trailing alignment retained separately. Compared
the premap.c reference with Deer's reduced initialization path. The C retains
player state, three automap clears, shaded-sector and ambient/geometry arrays,
pre-stat reset, multiplayer palette handling, sprite spawning, wall defaults,
mirror invalidation, brightness/visibility and Deer-specific helper calls.
Packed adjacent high-half-word reads retain their measured source addresses
and signed interpretation. Sprite records retain their full 44-byte stride.

A volatile mode-byte local restores the original stack slot and frees the
registers needed by the loops. An empty ESI identity restores the original
player-index calculation without instructions, removing a 33-byte adjustment.
Three guarded clear expansions (72/73/75 bytes, including adjacent scheduling
context) preserve the original aligned clear templates; a 137-byte replacement
preserves global-zero scheduling. Total replacement attribution is 357 bytes,
leaving 648 compiler bytes and no added inline instructions. Nineteen operand
maps preserve 18 absolute identities and move the relative reset_pre_stats
operand from patch offset 6 to 12; its target is verified independently before
linking. All 60 loader fixups remain exact.

The full windowless DOSBox Staging gate passes at 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298.
All 20 regressions pass. This checkout's runner exited; gameplay smoke was
skipped. Compiler lower bound is now 16,374 of 516,104 bytes.
Assembly upper bound, including inline, patches and unattributed objects, is
96.827384%. Cumulative rate extrapolation from the actual
09:54:53 UTC baseline gives about 113 hours remaining, assuming the observed
rate continues through harder routines and pinned objects. The larger level
entry span remains assembly and the overall goal is active.

## 2026-12-01T13:20:52.315407+00:00 new-game and palette-remap helpers

Restored six routines totaling 1,410 instruction bytes and 57 LE sites:
new-game setup (373), palette-remap generation (816), frag clearing (123),
timer reset (62), and Deer sound-cache notices (19/17). Compared premap.c in
NBlood/Redneck-Rampage-RE and retained source/license attribution. New-game
setup preserves the bonus choice, player defaults, settings and connection
chain. Palette remaps retain file-error handling, five palettes, nine final
black entries, signed lookup IDs, the RRRA extra lookup and every generated
table/call. Both larger routines and both notices compile exactly without
patches or inline instructions.

Correct helper clobbers are essential: the file reader modifies EAX/EBX/EDX,
while make_lookup modifies all four argument registers. With those conventions,
an ordinary (nonvolatile) loop index recreates every original frame reference
and all 816 bytes. The compact frag-table memset needs the existing aligned
clear template (63 replacement bytes). Two timer guards (22 replacement bytes)
move AH=1 back between totalclock and the final two clock stores; three affected
late absolute operands retain explicit maps. An empty AH identity did not help
and is absent from production. Total compiler gain is 1,325 bytes, with only
85 guarded replacement bytes and no added inline instructions.

Split the remaining assembly into player-sprite reset (1,369), network wait /
checksum (408), and the remaining level-entry/cache path (2,868). Retained
13 inter-routine alignment bytes separately, plus the existing object padding.
Fixed-address aliases preserve calls across the split spans; the network slice
ends before the next function's label.

The complete production gate passes at 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including every LE relocation. All 20 regressions pass. This checkout's
windowless DOSBox Staging process exited; gameplay smoke was skipped.
Compiler lower bound is 17,699 of 516,104 bytes. Assembly upper
bound, including inline, patches and unattributed objects, is
96.570652%. Cumulative rate extrapolation from the actual
09:54:53 UTC baseline gives about 109 hours remaining, assuming the measured
rate continues through harder routines and pinned objects. Goal remains active.

## 2026-12-01T13:27:05.426684+00:00 multiplayer wait and checksum

Restored waitforeverybody and checksum from the premap.c reference, preserving
Deer's packed signed connection reads, packet IDs 250/9, wrapping ready bytes,
escape abort, retry timing and 31-bit checksum serialization. The two routines
cover 405 instruction bytes / 34 LE sites, with three alignment bytes retained
as separate assembly spans. Both exceptional wait returns retain the shared
three-register epilogue at 0x2d729; the qualifier independently verifies both
branch targets before the full build.

Explicit entry-tested do loops retain the original loop shapes. A volatile
packed player index prevents an invariant reload from moving outside the
ready-byte loop. An empty memory barrier retains the increment before the
escape test without emitting instructions; marking the ready-byte array itself
volatile instead adds a redundant load. The checksum's empty ECX identity
retains the initial clock read. No inline instructions are added. Three wait
guards total 40 bytes; the checksum packet-opcode guard adds seven bytes with
an explicit absolute-operand map. Compiler gain is 358 bytes.

The full windowless DOSBox Staging build verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including the loader and every relocation. All 20 regressions pass. The
checkout's runner exited and gameplay smoke was skipped. Whole-scope compiler
lower bound is now 18,057 of 516,104 bytes. Assembly upper bound,
including inline, patches and unattributed objects, is
96.501287%. Cumulative rate extrapolation from the actual
09:54:53 UTC baseline gives about 110 hours remaining if that rate continues
through harder routines and pinned objects. The overall goal remains active.

## 2026-12-01T13:34:07.256978+00:00 level tiles and loading screens

Restored cacheit and dofrontscreens adaptations from the premap.c reference:
426/447 instruction bytes and 30/23 LE fixups. Both compile exactly without
byte patches or inline instructions, adding 873 compiler-generated bytes.
The three trailing alignment bytes remain separate assembly. Remaining level
entry assembly now starts at 0x2eb18 (1,992 bytes).

Tile traversal retains both wall checks, including skipping the overlay when
the base wall tile is already loaded, followed by sector floor/ceiling flags
and the sector-linked sprite list with repeat/hidden checks. Three empty ABI
identities preserve AX tile arguments and the original EBX/EAX index choices
without emitting instructions. A full EAX argument incorrectly adds four
CWDE instructions; the AX-to-AX identity restores the original size and code.
No buffer loads or sprite-cache calls were introduced beyond the original path.

Loading screens preserve recording-mode branches, the two palette fades,
viewport save/reset/restore, Deer-specific screen drawing, user-map/last-level/
regular-level text branches, keyboard flush and all helper calls. Measured
packed player/settings layouts retain their original source addresses.

The complete windowless DOSBox Staging build passes at 833,363 bytes and
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including every relocation. All 20 regressions pass. This checkout's runner
exited; gameplay smoke was skipped. Whole-scope compiler lower bound is
18,930 of 516,104 bytes. Assembly upper bound, including inline,
patches and unattributed objects, is 96.332135%.
Cumulative rate extrapolation from the actual 09:54:53 UTC baseline gives
about 107 hours remaining, assuming the measured rate continues through
harder routines and pinned objects. The overall goal remains active.

## 2026-12-01T13:44:35.890825+00:00 main level-entry state transition

Restored enterlevel at 0x2ece8: 1,514 instruction bytes and 140 LE fixups,
adapted from the premap.c reference with Deer's measured fields and helper
calls. Retains recording/respawn/cooperative settings, viewport transition,
three map-loading paths and debug line 0x4f4/0x4fd/0x503 errors, 7-versus-8
volume-stride error-path behavior, tile setup/cache, sound-lock wait and audio
reset, mode selection, hazardous-floor weapon resets, local prediction state,
interpolation snapshots, network synchronization, rendering and final clocks.
The FIFO reset remains its own 461-byte assembly span for the next pass.
Three inter-routine alignment bytes and fourteen object-padding bytes remain
separate assembly, preserving all boundaries.

Ordinary C emits 1,414 bytes. Explicit nested restart/recording branches retain
the original shape; a ternary increases allocation and branch differences.
An empty EBX identity retains the connection-list index without instructions.
Three guarded replacements total 203 bytes: the two aligned clears and final
clock/ready scheduling. Eleven operand maps preserve ten absolute identities
and the clear_frags relative operand, whose target is independently decoded
and checked. Compiler gain is 1,311 bytes, with no added inline instructions.
The first 479 bytes, including map selection and debug handling, need no patch.

The full windowless DOSBox Staging gate verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including every loader fixup. All 20 regressions pass. The checkout's runner
exited; gameplay smoke was skipped. Whole-scope compiler lower bound is now
20,241 of 516,104 bytes. Assembly upper bound, including inline,
patches and unattributed objects, is 96.078116%.
Cumulative rate extrapolation from the actual 09:54:53 UTC baseline gives about
104 hours remaining if that rate continues through harder routines and
pinned objects. The full goal remains active.

## 2026-12-01T13:50:47.479921+00:00 input FIFO reset

Restored clearfifo at 0x2eb18: 461 instruction bytes and 23 LE fixups.
C preserves the synchronization/lag/movement reset, ten-byte packed input
record, 160-byte sync array, 40,960-byte FIFO, three sixteen-integer lag/end/head
arrays and the signed connection-list traversal. The original state stores
and final traversal match immediately. The three-byte trailing alignment is
unchanged.

The pinned compiler emits compact word/byte memset kernels for all six clears.
CPU 386/486/Pentium probes, with and without /oi, produce identical kernels.
The internal .stosd names are not callable C intrinsics through tested names
or aliases; a normal C word loop does not emit REP STOSD. Five guarded
replacements preserve the four aligned byte-clear templates and both original
sixteen-dword kernels. Six absolute operand maps retain all destinations and
the adjacent final scalar store. Total replacement attribution is 314 bytes,
leaving 147 additional compiler bytes and no inline instructions. Those clear
kernels remain included in the assembly upper bound.

The full windowless DOSBox Staging gate passes at 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including every relocation. All 20 regressions pass. The checkout's runner
exited and gameplay smoke was skipped. Whole-scope compiler lower bound is
20,388 of 516,104 bytes. Assembly upper bound, including inline,
patches and unattributed objects, is 96.049633%.
Cumulative rate extrapolation from the actual 09:54:53 UTC baseline gives about
106 hours remaining, assuming that rate continues through harder routines
and pinned objects. Player-sprite reset remains a substantial adjacent target;
the full goal stays active.

## 2026-12-01T13:57:22.389207+00:00 player-sprite reset and cooperative snapshots

Restored resetpspritevars at 0x2dca4: all 1,369 instruction bytes and 88 LE
fixups compile exactly from C, with no patches or inline instructions. The
premap.c adaptation uses measured 1,571-byte player, 116-byte status snapshot,
44-byte sprite, 16-byte player origin and 71-byte hit-state records. Retains
initial sprite insertion, aim-state save/restore, seventeen-slot cooperative
inventory snapshots, player-zero reset and debug-checked copies, spawn origins,
health preservation, palette cycling/user palettes, positions/angles/hit state,
sector update and removal of surplus sprites. The original sixteen-player
threshold and pinned diagnostic text are preserved. The trailing alignment
span remains unchanged.

The first candidate matches except for debug-copy scheduling. That wrapper
modifies ECX as well as EAX/EBX/EDX; declaring the complete clobber set restores
all 1,369 bytes, including the original 0x764-byte local allocation and every
snapshot offset. No register identities or memory barriers are needed.
Unused reference-only temporaries are omitted; the production build confirms
that this does not change output. Explicit source filename and line 0x335
retain the original debug-copy metadata.

The full windowless DOSBox Staging build passes at 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including every relocation. All 20 regressions pass. The checkout's runner
exited; gameplay smoke was skipped. Whole-scope compiler lower bound is now
21,757 of 516,104 bytes. Assembly upper bound, including inline,
patches and unattributed objects, is 95.784377%.
Cumulative rate extrapolation from the actual 09:54:53 UTC baseline gives about
101 hours remaining if that rate continues through harder routines and
pinned objects. The overall goal remains active.

## 2026-12-01T14:08:52.440950+00:00 noise, fog and animation library

Adapted two noise helpers, fog palette remapping and eleven animation routines
from NBlood/Redneck-Rampage-RE noise.c, fog.c and ANIMLIB.C. All 1,580
instruction bytes compile exactly with Watcom 10.5 /of+ /5r /otexan /zp1,
without byte patches or inline instructions. The packed animation state,
page/header layouts, debug-copy metadata, palette conversion, frame replay
and run/skip/dump decoder retain Deer's original behavior and relocations.
Signed RGB helper parameters reproduce the original fog sign-extension.
The 36 bytes of alignment remain explicit assembly spans; engine_bridge
now starts at 0x2f930 and retains 3,791 bytes.

The full windowless DOSBox Staging gate verifies the original 833,363-byte
executable and SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including all loader fixups. All 20 regressions pass; this checkout's runner
exited and gameplay smoke was skipped. Compiler lower bound is now 23,337
of 516,104 bytes. Whole-scope assembly upper bound, including inline, patches
and unattributed pinned objects, is 95.478237%.
Cumulative measured rate from the actual 09:54:53 UTC baseline projects about
98 hours remaining, assuming it continues through harder routines and
pinned objects. The full goal remains active.

## 2026-12-01T14:19:26.527033+00:00 DPMI and multiplayer transport

Replaced the remaining engine_bridge instruction bodies with 27 registered
C routines: nine DPMI helpers (1,166 bytes), four empty CD-ROM entry points
(28 bytes), and fourteen multiplayer/CRC routines (2,551 bytes). Preserved
all 183 LE sites and the remaining 46 bytes of alignment/object data.
The network implementation adapts enginera/MMULTI.C from the active NBlood
reference, retaining its Build Engine license and attribution. The DPMI
implementation adapts dpmi.c with its original GPL attribution.

CRC generation and reverse traversal, command-line driver setup, connection
lists, packet deduplication, circular backup storage, retransmission, timeout
tracking, CRC/counter checking and two-part receive buffering compile exactly.
Debug-copy/fill filenames, lines and capacities match the pinned executable.
DPMI allocation/free, interrupt simulation, lock/unlock bookkeeping, memory
query/startup and temporary-buffer helpers retain original register layouts.
The original Watcom FP_SEG ABI declaration makes segment extraction entirely
compiler generated. Function-address fixups preserve object 1 targets
0x5012c/0x4fe60/0x51292; the network delimiters also reside in object 1.

All bodies are exact without byte patches. The generic multiplayer copy keeps
one two-byte REP MOVSD helper: intrinsic memcpy emits a different template
and prefix. Attribution verifies this unique instruction sequence and counts
only the other 101 bytes of that routine as compiler generated. Combined
compiler gain is 3,743 bytes; verified inline total is now 46 bytes.

The full windowless DOSBox Staging gate verifies the original 833,363-byte
executable, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and all loader fixups. All 20 regressions pass. This checkout's compiler
process exited; gameplay smoke was skipped. Compiler lower bound is now
27,080 of 516,104 bytes. Whole-scope assembly upper bound, including inline,
patches and unattributed pinned objects, is 94.752996%.
Cumulative measured rate from the actual 09:54:53 UTC baseline projects about
86 hours remaining if maintained through harder routines and pinned
objects. The full goal remains active.

## 2026-12-01T14:30:31.379472+00:00 timers, text rendering and game display

Replaced ui_text and game_display with 42 registered C compilation units
covering 43 functions and 3,570 bytes. All 108 LE sites are preserved.
The ten timer/text functions contribute 1,684 direct compiler bytes; two
text functions stay together so Watcom preserves their shared return block
and intervening alignment. Volatile totalclock reproduces the timer callback
load/increment. Font ranges, digit spacing, apostrophe substitution, centering,
selected-glyph stopping, in-place uppercase conversion and decimal formatting
match Deer exactly. Text rendering uses unsigned shade arguments, as measured.

The 33 display routines contribute 1,886 bytes: inventory/actor predicates,
six sprite-display wrappers, frame-rate display, user/player quotes and text
screen loading, plus Deer's diagnostic-only entry points. The latter preserve
their notices and stack cleanup rather than importing unused reference HUD
behavior. Measured player fields are cursectnum 0x29a, fta 0x2e4 and ftq
0x2e6 with a 1,571-byte stride. Sprite wrappers use signed shades and the
original scale values, palette selection and window clipping.

Only tics needs a ten-byte guarded reorder of the buffer LEA, font-size PUSH
and background-color MOV. CPU/optimizer variants, an empty memory barrier
and an empty EAX pointer identity do not recover the original order. The
replacement overlaps no fixups, is uniquely guarded, and remains entirely
in the assembly upper bound. No inline instructions were added. Combined
compiler gain is 3,560 bytes. The 90 bytes outside C units remain explicit
alignment/object-padding spans. Reference: NBlood game1.c and game2.c.

The full windowless DOSBox Staging build verifies the original 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler process exited
and gameplay smoke was skipped. Compiler lower bound is now 30,640 of
516,104 bytes. Whole-scope assembly upper bound, including inline, guarded
patches and unattributed pinned objects, is 94.063212%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 78 hours remaining if maintained through harder
routines and pinned objects. The full goal remains active.

## 2026-12-01T14:44:58.493513+00:00 sector lookup, chase camera and room display

Replaced the 2,396-byte game_view block with seven C routines covering 2,381
bytes and all 55 LE sites; 15 bytes remain explicit alignment spans. The
NBlood game3.c/PRAGMAS.H adaptation preserves slope-aware sector lookup,
neighbor-wall and reverse-sector searches, chase-camera hit tests and wall
sliding, distance recovery, player interpolation, camera takeover, ceiling/
floor/horizon clipping, visibility/aspect setup and the draw sequence. Deer
keeps its background-content call and three diagnostic-only entry points.

get_zs_of_slope requires a full-width sector parameter: short introduces
extra truncations and changes allocation throughout update_sector_z. Room
display uses the measured 1,571-byte player and 71-byte hit-state records.
Floor/ceiling fields are offsets 19/23 in the latter. Empty EDI/EDX identities
retain the duplicated maximum expression and final smoothing assignment;
these emit no instructions. The complete 1,074-byte display body matches
without byte patches.

The chase camera has exact instructions except fifteen stack displacement
bytes. Alternate declaration orders, int/long types, a positive-sector outer
branch and empty parameter/local register identities fail to recover the
original slot permutation. Fifteen ordered, unique instruction guards retain
those operand values, conservatively accounting 67 replacement bytes. No
relocation or inline instruction overlaps a guard. Ordinary C absolute-value
expressions give 811 versus 771 bytes; the reference pragma helpers recover
the original body. Verified inline attribution is 100 camera bytes, 36 room
interpolation bytes and 12 background scaling bytes. These 148 bytes remain
in the assembly upper bound; compiler gain is 2,166 bytes.

The full windowless DOSBox Staging build verifies the original 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler process exited
and gameplay smoke was skipped. Compiler lower bound is now 32,806 of
516,104 bytes. Whole-scope assembly upper bound, including inline, guarded
patches and unattributed pinned objects, is 93.643529%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 76 hours remaining if maintained through harder
routines and pinned objects. The full goal remains active.

## 2026-12-01T15:10:50.430992+00:00 sprite creation and spawn initialization

Replaced game_spawn with three registered C routines: egs (598 bytes), the
wall-switch predicate (9), and spawn (2,132). All 141 LE sites qualify.
The remaining 25 bytes are explicit alignment/object-padding spans. Adapted
NBlood game3.c/game4.c and checked FUNCT.H, BUILD.H and DUKE3D.H for types.
Deer retains only six tile cases and the scripted-actor default path; its
wall-switch predicate returns zero. No omitted reference gameplay is added.

EGS initializes the complete 44-byte sprite and 71-byte hit-state records,
parent coordinates/ownership, script-defined defaults, six temporary slots
and automap bits. It matches directly when the insertion ABI uses full-width
integer arguments/return and clobbers EAX/ECX/EDX while preserving EBX.
Short declarations initially alter allocation; a fully unprototyped call
adds a GS save/restore. Accurate explicit integer ABI declarations recover
the exact body without register identities or patches.

Spawn preserves map-sprite initialization, switch/tag filtering, skill and
monster checks, script defaults, actor accounting, status transitions,
fog setup, shell placement/velocity and player spawn filtering. Retaining
the parameter directly gives 2,121 bytes with broad allocation differences.
Copying it to a local short source index recovers the original body. Declare
that local last in the reference short-local list to restore the tile/angle
stack slots. One unique six-byte guard retains the original order of the
independent source-index register copy and tile spill. There are no fixups
in the guard and no inline instructions in any of these routines. Compiler
gain is 2,733 bytes; the six guarded bytes remain in the assembly upper bound.

The full windowless DOSBox Staging build verifies the original 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler process exited
and gameplay smoke was skipped. Compiler lower bound is now 35,539 of
516,104 bytes. Whole-scope assembly upper bound, including inline, guarded
patches and unattributed pinned objects, is 93.113985%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 75 hours remaining if maintained through harder
routines and pinned objects. The full goal remains active.

## 2026-12-01T15:26:47.694938+00:00 sprite animation

Replaced the animate_sprites assembly unit with C adapted from NBlood
Redneck-Rampage-RE game5.c. The 2,164-byte unit contains 2,136 instruction
bytes and a compiler-generated 28-byte switch table; its 72 LE sites match.
Twelve trailing padding bytes remain in their own registered assembly span.
The function preserves Deer-specific hunting notices, shading, player/actor
interpolation, directional frames, scripted animation, shadow copies and
mirror-floor suppression. The reference's additional gameplay is omitted
according to the original Deer instructions.

Watcom 10.5 /of+ /5r /otexan /zp1 with the measured 44/71/40/1,571-byte
sprite/hit-state/sector/player layouts reproduces the body. Keeping the
hunting direction in a separate short local recovers six missing bytes and
the original register allocation. Moving bg before the other locals reduces
stack-slot differences to 46 operand bytes. Ordered unique instruction guards
retain these original offsets; their 207 replacement bytes are counted
conservatively. Two guards include unchanged call operands with explicit
identity relocation maps. No guard overlaps an inline helper. Declaration
orders, scoped locals, int/long substitutions, register identities and alternate
angle expressions were probed; remaining stack-slot reductions stay open.

Six fixed-point multiply kernels and four absolute-value kernels contribute
60 verified inline bytes. Ordinary C controls the remaining instructions;
compiler gain is 1,869 bytes. The coverage report checks the seven dispatch
targets and excludes their 28 data bytes, reducing the whole code-bearing
denominator from 516,104 to 516,076. Compiler lower bound is now
37,408 bytes; whole-scope assembly upper bound, including inline,
guards and unattributed pinned objects, is
92.751455%.

The full windowless DOSBox Staging build verifies the original 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Cumulative measured-rate projection from the
actual 09:54:53 UTC baseline gives approximately 75 hours remaining
if maintained through harder routines and pinned objects. The full goal
remains active. Probe evidence: work/animation-probe/.

## 2026-12-01T15:35:51.942102+00:00 startup, shutdown and intro

Replaced the full game_startup assembly unit with thirteen C routines:
cheats/nonshared keys, the three empty entry points, default settings, text
screen writing, logo notice, shutdown, script-storage initialization, startup,
multiplayer names/settings exchange, and the two-screen Deer intro. Their
1,688 instruction bytes and 111 LE sites match directly; no byte patches or
register identity helpers are needed. Thirteen explicit padding spans retain
the original 36 bytes, including nonzero alignment instructions.

The active reference is NBlood game7.c: startup, printstr, compilecons and
getnames. Deer-specific stubs, trophy initialization, intro screens and fades
follow the original instructions. Player records retain the measured 1,571-byte
stride, aim-mode offset 0x55a and palette offset 0x56d. Multiplayer names,
weapon preferences and aim mode preserve the original packet formats.

The defaults routine retains its otherwise-unused argc/argv parameters:
these permit the original EDX lifetime and avoid an extra save/restore pair.
The readiness-clearing loop remains ordinary C. Watcom lowers it to __STOSB
and hoists its ECX count of sixteen across earlier calls. CONTROL_Startup has
three arguments and preserves ECX; treating that count as a fourth argument
changes instruction order. Accurate declarations and the C loop reproduce
the complete startup body without a patch.

The text writer retains one three-byte REP STOSW helper; shutdown retains
the two-byte BIOS video-mode interrupt. These five verified inline bytes
remain in the assembly upper bound. Compiler gain is 1,683 bytes; compiler
lower bound is now 39,091 of 516,076 code-bearing bytes. Whole-scope
assembly upper bound, including inline, guards and unattributed pinned
objects, is 92.425340%.

The full windowless DOSBox Staging build verifies the original 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Cumulative measured-rate projection from the
actual 09:54:53 UTC baseline gives approximately 73 hours remaining
if maintained through harder routines and pinned objects. The full goal
remains active. Probe evidence: work/startup-probe/.

## 2026-12-01T15:45:38.818459+00:00 main loop and demo stubs

Replaced game_main with five C routines: the full 1,711-byte main entry and
four demo-notice stubs (19/17/17/17 bytes). All 140 LE sites match directly,
without byte patches. Five explicit padding spans preserve eleven original
alignment bytes. The active source template is NBlood game8.c, adapted to
Deer's startup checks, debug wrappers, hunting callbacks, text banners,
initialization, intro, game-loop restart paths, save-slot loading, level
transitions, interpolation, screenshot handling and demo stubs.

Ordinary C with the measured ABI declarations initially gives 1,708 bytes
with differences in title positioning, player-mode allocation, interpolation
and screenshot scheduling. Use volatile keyboard state, matching interrupt
updates. This recovers the complete body apart from argc/argv allocation and
a hoisted constant. An empty ESI identity on argv restores the original
register lifetime, including the screenshot filename hoist. It emits no
instructions. The final main body and all four stubs match without patches.

The C strlen intrinsic generates the original string scan. The only authored
inline sequence is the two-byte BIOS video-mode interrupt; it remains in the
assembly upper bound. Compiler gain is 1,779 bytes. Compiler lower bound is
now 40,870 of 516,076 code-bearing bytes; whole-scope assembly upper
bound, including inline, guards and unattributed pinned objects, is
92.080624%.

The full windowless DOSBox Staging build verifies the original 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Cumulative measured-rate projection from the
actual 09:54:53 UTC baseline gives approximately 71 hours remaining
if maintained through harder routines and pinned objects. The full goal
remains active. Probe evidence: work/main-probe/.

## 2026-12-01T16:01:05.960571+00:00 playback and prediction reconciliation

Restored playback (1,174 bytes), move_loop (196) and
correct_predicted_movement (453) in C from the NBlood game8.c template.
All 125 LE sites match directly without byte patches. Two padding spans
retain five alignment bytes. The remaining 4,528-byte predictor is now its
own predict_movement assembly span at 0x184a0 and remains restoration work;
its source and fixup inventory are preserved.

Playback preserves Deer's recheck/menu flow, recorded-input FIFO transfer,
frame interpolation, typing controls, camera timing, screenshot and status
handling. Reset the demo flag inside the recheck block after pub/pus setup.
Resetting it only once before the label lets loop optimization remove the
recorded-input paths, yielding 578 bytes. Volatile/opaque flag workarounds and
alternate optimization sets were rejected. The original constant reset
location and maximum optimization retain the observed branches.

The byte-copy pragma uses the legacy integer interface and modify [ebx],
which conservatively includes EAX in the call interface. A void interface
that preserves EAX changes FIFO loop allocation. An empty EDI identity on
the FIFO row index restores the original address calculation; it emits no
instructions. The 61-byte copy kernel remains explicit inline assembly and
is checked and counted separately. No new guards or opaque flag helpers are
retained. Compiler gain is 1,762 bytes.

Movement dispatch preserves multiplayer prediction catch-up, packet polling,
jitter buffering and readiness checks. Reconciliation compares the five
saved state arrays, restores position/velocity/view/jump/landing state from
the measured 1,571-byte player record, then replays pending inputs. Both
bodies match ordinary C directly.

The full windowless DOSBox Staging build verifies the original 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
42,632 of 516,076 code-bearing bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
91.739201%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 71 hours remaining if maintained through harder
routines and pinned objects. The full goal remains active. Probe evidence:
work/playback-probe/.

## 2026-12-01T16:18:46.380048+00:00 movement prediction

Replaced the complete 4,528-byte predict_movement assembly body with C based
on NBlood game8.c, DUKE3D.H and PRAGMAS.H. All 277 LE sites match. The body
preserves the original collision bounds, slopes, sprite bridges, dead-player
movement, underwater/jetpack/vehicle checks, jumping/gravity, turning,
friction, clipping/pushing, view controls and five prediction-history arrays.
The predictor's input record is signed angular/vertical bytes at 0/1, velocity
words at 2/4 and an unsigned button mask at 6. The player record retains
1,571 bytes, with on_crane at 0x2f6 and sprite index at 0x2f8. Earlier
copy-only/reconciliation declarations now carry the same unused field
metadata; their generated code is unchanged.

The first candidate was 4,530 bytes. The reference sgn pragma recovers the
original carry-based sign calculation; ordinary C comparisons introduce
extra temporaries. Collision calls require all four argument registers in
the modify set. A short angle return recovers most allocation but inserts
one redundant sign extension. An empty AX-to-EAX identity retains the
engine's full angle value (0..2047) without emitting instructions. Moving
the short locals before the integer locals recovers almost every stack slot.

The final unguarded body has exactly 4,528 bytes and seventeen differing
operand bytes: six entry register selections and eleven stack offsets.
Seventeen ordered unique guards retain these choices, totaling 70
conservative replacement bytes. One unchanged data operand has an explicit
identity OMF map. No guard overlaps inline instructions. Further declaration
orders and an EBX player-index constraint do not remove the remaining
permutation; that extra constraint is not retained.

Seven fixed-point multiply kernels (42 bytes), five absolute-value kernels
(30) and two sign kernels (18) contribute 90 verified inline bytes. These
and the 70 guarded bytes remain in the assembly upper bound. Compiler gain
is 4,368 bytes; compiler lower bound is now 47,000 of
516,076 code-bearing bytes. Whole-scope assembly upper bound, including
inline, guards and unattributed pinned objects, is
90.892814%.

The full windowless DOSBox Staging build verifies the original 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Cumulative measured-rate projection from the
actual 09:54:53 UTC baseline gives approximately 67 hours remaining
if maintained through harder routines and pinned objects. The full goal
remains active. Probe evidence: work/predict-probe/.

## 2026-12-01T16:36:39.847925+00:00 game tick and controls

Restored all 17 functions in the former 2,464-byte game_tick assembly unit,
using NBlood game9.c as a reference and retaining Deer's measured control
flow. The 2,419 instruction bytes and all 126 LE sites match. Forty-five
original alignment bytes remain explicit, including LEA/MOV/NOP padding.
The simulation step includes multiplayer save/load and quitting, input FIFO
transfer, periodic synchronization checksums, prediction correction and
Deer-specific hunting updates. The other routines cover 52 control bindings,
clock reading, nine notice stubs and five calibration callbacks.

The first simulation candidate had 1,408 bytes versus 1,411. Its copy kernel
must preserve EAX; a void interface with exact EBX/ECX/ESI/EDI clobbers
restores the size. Empty EDX and EDI identities preserve FIFO/player/checksum
index lifetimes and restore every byte without patches. The inline copy
kernel contributes 61 assembly bytes; compiler gain is 2,358 bytes. The
vglass stub retains its fifth stack argument and RET 4. Source/debug and
formatting wrappers retain their original calling conventions and clobbers.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
49,358 of 516,076 code-bearing bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
90.435905%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 66 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 47,000 compiler bytes at
16:18:46 UTC, approximately 67 hours. The full goal remains active.
Probe evidence: work/tick-probe/.

## 2026-12-01T16:49:55.229225+00:00 vertical movement and script tokenization

Restored all six functions in the 2,567-byte script_lexer assembly unit:
get_global_z, make_it_fall, get_label, keyword, translate_word and
translate_number. NBlood gamedef1.c is the active reference. The 2,555 body
bytes and all 144 LE sites match; twelve original padding bytes remain
explicit. Collision queries retain the 44-byte sprite, 71-byte hit-state
and 40-byte sector layouts. Gravity preserves Deer's ceiling/floor checks,
5890/5891 adjustments, underwater velocity clamp and floor contact.
Tokenization retains 147 keywords, symbol lookup, number conversion and
all source/line diagnostic calls.

The vertical routines now match directly with the production flags, resolving
the earlier get_global_z attempt (646 instruction bytes plus two padding).
The number parser requires long locals: int locals produce 503 rather than
502 bytes. Explicit byte-valued whitespace handling recovers label parsing;
one equivalent final-address accumulator operand remains different. A unique
six-byte guard retains the original ECX addition instead of EAX. No inline
assembly is added. Compiler gain is 2,549 bytes.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
51,907 of 516,076 code-bearing bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
89.941985%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 64 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 49,358 compiler bytes at
16:36:39 UTC, approximately 66 hours. The full goal remains active.
Probe evidence: work/lexer-probe/.

## 2026-12-01T17:03:27.479750+00:00 actor visibility and dispatch

Restored dodge, furthest_angle, furthest_can_see_point and parse_if_else
from the actor_movement unit, using NBlood gamedef2.c and Deer's original
instructions. All 825 body bytes and 15 LE sites match without patches.
Deer's dodge is a traced random angle adjustment rather than the reference's
projectile scan. The two search routines retain hitscan/cansee, randomized
sampling and Manhattan-distance selection. Conditional script dispatch
retains its original pointer advancement and optional else branch.

Six absolute-value kernels contribute 36 verified inline bytes; ordinary C
conditional expressions give 291/432 rather than 289/428-byte search bodies.
Compiler gain is 789 bytes. The original three-byte alignment remains
explicit. The remaining 600-byte steering and 3,240-byte main movement
bodies are now separate assembly spans. Their C probes remain under work/;
the best current lengths are 603 and 3,272, so neither is accepted yet.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
52,696 of 516,076 code-bearing bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
89.789101%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 65 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 51,907 compiler bytes at
16:49:55 UTC, approximately 64 hours. The full goal remains active.
Probe evidence: work/actor-move-probe/.

## 2026-12-01T17:18:48.030775+00:00 actor steering

Restored the complete 600-byte alter_angle body using NBlood gamedef2.c.
All 25 LE sites match. The C code retains velocity convergence, wind and
player targeting, remembered coordinates, short angle differences, randomized
steering with obstruction checks, and furthest/flee direction selection.
The wind direction is declared long, consistent with the reference; its
assignment to the short sprite angle uses the original low word.

Correcting the wind width recovers all initial velocity-update bytes. Named
X/Y differences recover the original body length. Two unique guards retain
the original wind-assignment registers (16 bytes) and coordinate evaluation
order/registers (41). Each affected OMF operand has an explicit move map;
all original relocation identities are checked. Neither guard overlaps an
inline kernel. Two absolute-value kernels contribute 12 inline bytes.
Compiler gain is 531 bytes; the main movement's 3,240 assembly bytes remain.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
53,227 of 516,076 code-bearing bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
89.686209%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 67 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 52,696 compiler bytes at
17:03:27 UTC, approximately 65 hours. The full goal remains active.
Probe evidence: work/actor-move-probe/.

## 2026-12-01T17:44:02.829205+00:00 diagnostics and collision helpers

Restored 21 routines from game_diagnostics in ordinary C: the player debug
display, log and notice wrappers, sprite-stat wrapper, sprite/player/wall/
sector validation, abort wrapper, tree and blocking-sprite classification,
the empty trace-line hook, sprite clearing, and wall/sector checks. Their
1,775 instruction bytes and 97 LE sites match. The original clear loop
preserves sectnum/statnum; an accurate zero-byte register identity retains
the runtime end-pointer calculation without adding inline instructions.

Twenty bodies match directly. The display uses one unique 31-byte guard
for the third row's independent argument-register load order. Only 12 bytes
are reordered; identifying context and its three unchanged OMF operands
are included and conservatively counted in full. Compiler gain is 1,744
bytes, with no additional inline instructions. The three unresolved bodies
(wall_normal, random_spot, find_new_spot; 620 bytes) and 57 padding bytes
remain explicit assembly spans. The original unit was 2,452 bytes.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
54,971 of 516,076 code-bearing bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
89.348274%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 68 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 53,227 compiler bytes at
17:18:48 UTC, approximately 67 hours. The full goal remains active.
Probe evidence: work/diagnostics-probe/attribution.json and the candidate
sources/OMF snapshots in that directory.

## 2026-12-01T17:52:34.782079+00:00 remaining collision helpers

Restored wall_normal (85 bytes), random_spot (182) and find_new_spot (353)
in C. All 620 body bytes and 16 LE sites match. The former game_diagnostics
unit now has all 24 bodies represented in C; only its 57 original padding
bytes remain assembly sources. The goal still includes other assembly
units and pinned objects.

Explicit endpoint snapshots recover wall_normal directly without guards or
inline instructions. Accurate zero-byte register identities recover the
random coordinate arithmetic and the relocation helper's sprite register.
Two guards consistently rename three random_spot parameter stack slots
(22 bytes, covering six changed operands). A 12-byte guard reorders an
independent frame-address calculation and preserves the single moved OMF
operand with an explicit map. Compiler gain is 586 bytes; there are no new
inline instructions. Original pointer comparisons and the sector-index Z
argument remain intact.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
55,557 of 516,076 code-bearing bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
89.234725%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 68 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 54,971 compiler bytes at
17:44:02 UTC, approximately 68 hours. The full goal remains active.
Evidence: work/diagnostics-probe/qualified-remaining.pkl and
remaining-attribution.json.

## 2026-12-01T18:05:35.954791+00:00 hunting audio and proximity checks

Restored 19 routines from hunt_audio: ambient polling/looping, player and
random ambient calls, gunfire/footstep/contact checks, three sound wrappers,
sprite classifiers, random percentage selection, request/pause helpers and
the player-made-sound wrapper. Their 2,566 instruction bytes, 24 compiler
dispatch-table bytes and 95 LE sites match. The existing NBlood SOUNDS.C
restorations and raw callee instructions establish the sound call contracts;
the hunting-specific logic is reconstructed from Deer instructions.

Four six-byte absolute-value kernels remain inline assembly. Two three-byte
guards preserve the ambient poller's ADD encoding where the compiler uses
LEA; the source register values are equal and flags are dead. All other
accepted output is direct C with accurate zero-byte register identities
where needed. Compiler gain is 2,536 bytes. The six-entry ambient table is
verified separately and excluded from instruction coverage. Seven bodies
(4,389 bytes) and 237 layout/table bytes remain explicit assembly spans.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass; 30 retained assembly spans
(4,626 bytes) also match independently. The compiler exited and gameplay
smoke was skipped. Compiler lower bound is now
58,093 of 516,052 code-bearing bytes; declared C data excluded
from that denominator increases from 73 to 97 bytes. Whole-scope assembly
upper bound, including inline, guards and unattributed pinned objects, is
88.742801%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 67 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 55,557 compiler bytes at
17:52:34 UTC, approximately 68 hours. The full goal remains active.
Evidence: work/hunt-audio-probe/qualified.pkl and attribution.json.

## 2026-12-01T18:14:37.722078+00:00 animal calls and population limiting

Restored animal_call_sound (243 instruction bytes plus its 16-byte dispatch
table) and limit_sprite_count (198 instruction bytes) directly in C. All
24 LE sites match. There are no new guards or inline instructions. The
animal call preserves player/sprite validation and level-dependent sound
selection. Population limiting retains signed random remainder comparison,
unsigned count bounds, picnum clearing before deletion, and alternating
descending/ascending passes. Each deletion index is in 0..4095 and passed
in the full EAX register, without an unnecessary short temporary.

The hunting unit now has 21 of 26 bodies represented in C. Five original
bodies (3,948 bytes) and 221 layout/table bytes remain assembly sources.
The new compiler gain is 441 bytes; 16 additional table bytes are verified
as data rather than credited as instructions.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
58,534 of 516,036 code-bearing bytes, excluding 113 declared C data
bytes. Whole-scope assembly upper bound, including inline, guards and
unattributed pinned objects, is 88.656993%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 67 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 58,093 compiler bytes at
18:05:35 UTC, approximately 67 hours. The full goal remains active.
Evidence: work/hunt-audio-probe/qualified-second.pkl and second-attribution.json.

## 2026-12-01T18:26:48.666333+00:00 player footstep handling

Restored the complete 905-byte player_step_sound body and its three four-way
dispatch tables (48 bytes) in C. All 28 LE sites match. The routine preserves
the pause gate, player validation, special-sector and level-specific step
sounds, and sector sprite traversal. It retains nearby footstep/rustle
classification, the clip-distance and fixed-distance tests, the last-sprite
deduplication, and feedback flags.

Zero-byte register identities retain the original player aliases, short
loads, boolean values and coordinate temporaries. The next-sprite index is
explicitly held in its original stack slot. A unique 17-byte guard moves
independent context setup before the next-index shift/store; two OMF data
operands are mapped explicitly. It overlaps no inline kernel. Four original
absolute-value kernels contribute 24 inline bytes. Compiler gain is 864
bytes; all 48 table bytes are verified separately and excluded from coverage.
Four original hunting bodies (3,043 bytes) and 173 layout/table bytes remain.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
59,398 of 515,988 code-bearing bytes, excluding 161 declared C data
bytes. Whole-scope assembly upper bound, including inline, guards and
unattributed pinned objects, is 88.488492%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 68 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 58,534 compiler bytes at
18:14:37 UTC, approximately 67 hours. The full goal remains active.
Evidence: work/hunt-audio-probe/qualified-step.pkl and step-attribution.json.

## 2026-12-01T18:35:38.177232+00:00 hunting sound loading and key sequence

Restored configure_hunt_level (560 instruction bytes plus 36 dispatch-table
bytes) and the key-sequence handler (legacy inventory name
randomize_hunt_population; 307 instruction bytes plus 24 table bytes)
directly in C. All 80 LE sites match. No new guards or inline instructions.
Sound loading retains list selection, validation, unloaded-sound checks,
player-mode sounds, common sounds and byte-total logging, including the
original sound-99 accounting of sound_sizes[98]. The key sequence retains
all byte resets, stage updates, pause toggle and action calls.

List-count assignments before pointer assignments, an AX short-load identity,
and an ESI identity on the pointer update recover the loader exactly. Zero-byte
BH/CH stores, EDX step updates and the EAX selector recover the key handler.
All identities preserve values and emit no instructions. Compiler gain is
867 bytes; 60 table bytes are verified separately and excluded from coverage.
The hunting unit now has 24 of 26 bodies in C. Sprite initialization and key
input remain: 2,176 instruction bytes plus 113 layout/table bytes.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
60,265 of 515,928 code-bearing bytes, excluding 221 declared C data
bytes. Whole-scope assembly upper bound, including inline, guards and
unattributed pinned objects, is 88.319107%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 68 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 59,398 compiler bytes at
18:26:48 UTC, approximately 68 hours. The full goal remains active.
Evidence: work/hunt-audio-probe/qualified-loader-keys.pkl and
loader-keys-attribution.json.

## 2026-12-01T18:47:27.757925+00:00 hunting key input

Restored the complete 726-byte hunt_key_input body and its three five-way
dispatch tables (60 bytes) directly in C. All 70 LE sites match. There are
no guards or inline instructions. The routine retains control-input polling,
modifier-key early exits, hidden-key handling, menu/request gates, player
state checks, ordered key resets, per-mode actions, weapon selection and
player sound requests. Existing playback/main restorations supply the input
record layout and menu/audio call contracts, confirmed against Deer output.

The first ordinary-C draft matches all 786 bytes. Byte-register constraints
are unnecessary and give 816 bytes, so none is retained. The hunting unit
now has 25 of 26 bodies in C; sprite initialization remains 1,450 instruction
bytes, with 53 layout/padding bytes elsewhere. Its exploratory C body is
1,454 bytes and remains unqualified.

The complete windowless DOSBox Staging build verifies the original 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped. Compiler lower bound is now
60,991 of 515,868 code-bearing bytes, excluding 281 declared C data
bytes. Whole-scope assembly upper bound, including inline, guards and
unattributed pinned objects, is 88.177014%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
gives approximately 68 hours remaining if maintained through harder
routines and pinned objects. Previous checkpoint: 60,265 compiler bytes at
18:35:38 UTC, approximately 68 hours. The full goal remains active.
Evidence: work/hunt-audio-probe/qualified-input.pkl and input-attribution.json.

## 2026-12-01T19:04:39.212357+00:00 hunting sprite initialization

Restored initialize_hunt_sprites at 0x52ba8: all 1,450 instruction bytes
and 87 LE sites qualify. The complete flow covers sprite validation and
classification, deletion diagnostics, population limits, independent animal
status/scale checks, floating props, wall flags, loaded tile accounting,
and ordered setup calls. Existing Build layouts and the earlier NBlood
reference restorations provide shared types; this hunting body follows
Deer's original instructions rather than a transplanted Rampage routine.

All 26 bodies from the former hunt_audio unit are now C. Its 53 layout
bytes remain in separate assembly spans. The initializer retains 30 inline
bytes (one absolute-value and four signed multiply/shift kernels), with
accurate EAX/EDX contracts. Twelve individually unique guards retain
register and scheduling choices; all 272 replacement bytes are counted
conservatively as assembly. Their moved data operands have explicit OMF
maps, and complete relocation identities still pass the production linker.
This body adds 1,148 compiler-origin bytes, not the entire 1,450 bytes.

The full windowless DOSBox Staging acceptance build verifies all 833,363
bytes, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and all loader fixups. All 20 regressions pass. Negative attribution probes
reject either changed math kernel or an extra kernel invocation. The
compiler exited; gameplay smoke was skipped.

Compiler lower bound is 62,139 of 515,868
code-bearing bytes, excluding 281 declared C data bytes. Whole-scope
assembly upper bound, including inline, guards and unattributed pinned
objects, is 87.954477%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 69 hours remaining if sustained through harder routines
and pinned objects. Previous checkpoint: 60,991 compiler bytes at
18:47:27 UTC, approximately 68 hours. The full goal remains active.
Evidence: work/hunt-audio-probe/qualified-initialize.pkl and
initialize-attribution.json.

## 2026-12-01T19:16:51.349490+00:00 shutdown, text entry and overlays

Restored all five bodies from game_exit in C: game_exit (370 bytes),
read_text_entry (357), draw_typing_overlay (17), toggle_tics (14) and
draw_screen_overlays (226). The 984 body bytes and all 48 LE sites match
without code guards. The original 24 layout bytes remain separate assembly
spans; the standalone inventory has no gaps or overlaps. Only the two-byte
BIOS video interrupt remains inline, adding 982 compiler-origin bytes.

The source actively adapts game2.c/game3.c from the local pinned NBlood
Redneck-Rampage-RE checkout at 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353,
with upstream attribution and licensing retained. Deer-specific log calls,
demo diagnostics, exit-message gates, CD shutdown order, keyboard handling,
discarded clock phase and reduced overlays follow the original executable.
The weapon-display call takes view_player in AX; it is not a no-argument
hook. That corrected contract recovers the entire overlay directly in C.
The map-view helper's final angle is short, matching its CX consumer.

The complete windowless DOSBox Staging gate verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped.

Compiler lower bound is 63,121 of 515,868
code-bearing bytes, excluding 281 declared C data bytes. Whole-scope
assembly upper bound, including inline, guards and unattributed pinned
objects, is 87.764118%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 69 hours remaining if sustained through harder routines
and pinned objects. Previous checkpoint: 62,139 compiler bytes at
19:04:39 UTC, approximately 69 hours. The full goal remains active.
Evidence: work/exit-overlay-probe/qualified.pkl and attribution.json.

## 2026-12-01T19:34:08.698499+00:00 network synchronization and quit wait

Restored check_sync (2,238 body bytes, 85 LE sites) directly in C from
NBlood Redneck-Rampage-RE game1.c at the pinned local revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. The checker retains queued-sample
comparison, single-player status reset, missed-packet notices, all 26
player diagnostics, original player layout and diagnostic source lines.
It needs no code guards or inline instructions. The formatting wrapper at
0x5d8cc saves and restores EBX/ECX/EDX/ESI/EDI; declaring its EAX-only
clobber restores the original argument scheduling for every diagnostic row.

Restored quit_wait (139 bytes, 10 LE sites) from the same active reference.
It preserves eight four-tick polling windows, Escape cancellation and
packet-127 sends to every remote connected peer. Zero-byte EDI/EAX ABI
identities and a conservative packet-call EBX clobber retain the original
register allocation. One 15-byte guard restores independent initialization
order, with the ready flag's OMF operand moved explicitly. The shared
restore entry at 0x11fa5 remains byte-identical and is still reached by the
assembly packet receiver and input timer. Missing/duplicate guard probes
reject unexpected inputs.

The remaining 3,915-byte receiver now has its own assembly inventory entry.
Its complete multi-case C draft is saved in scratch but remains unqualified;
no bytes from that draft are credited. Packet layout retains 4,056 bytes and
225 LE sites without gaps or overlaps. Two packet NOPs and the checker's
two layout bytes remain separate assembly spans. This batch adds 2,362
compiler-origin bytes, 15 guarded bytes and zero inline bytes.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped.

Compiler lower bound is 65,483 of 515,868
code-bearing bytes, excluding 281 declared C data bytes. Whole-scope
assembly upper bound, including inline, guards and unattributed pinned
objects, is 87.306249%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 68 hours remaining if sustained through harder routines
and pinned objects. Previous checkpoint: 63,121 compiler bytes at
19:16:51 UTC, approximately 69 hours. The full goal remains active.
Evidence: work/packet-probe/qualified-network.pkl and network-attribution.json.

## 2026-12-01T19:49:17.914026+00:00 menu helper unit

Restored all nine bodies from menu_helpers: probe (1,462 instruction bytes),
menu_text (681), end_level_menu_text (21), menu_text_c (21), bar (561),
display_names (17), get_filenames (19), sort_filenames (17) and
reset_menu_state (76). The complete 2,904-byte inventory retains 2,875 body
bytes, 29 separately registered assembly layout bytes and all 152 LE sites.
The source uses NBlood Redneck-Rampage-RE menus1.c from pinned local revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353 as its active reference, retaining
attribution and licensing. The reset routine follows Deer's original
instructions; unknown state globals retain address-based names.

Navigation keeps Deer's keyboard/mouse gates, number-key selection,
Escape-release transition, feedback calls, centered icon animation and
per-mode cursor scales. The clock and keys are volatile. The original call
ABI passes promoted integer tile/shade/palette arguments; narrowing dynamic
tile expressions adds unwanted sign extension. Four small guards retain
paired clip-register choices and independent argument setup order. All 51
guarded bytes are conservatively counted as assembly. Moved operands have
explicit OMF maps. Missing/duplicate guard probes reject unexpected input.
The other eight bodies match directly. No inline instructions are added.
The text renderer preserves punctuation, centering and half-width advances;
the slider retains Deer's omitted sounds and asymmetric 63/64 limits.

The complete windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All nine integrated sources were also individually
compiled and checked against their exact spans/LE identities. All 20
regressions pass. The compiler exited; gameplay smoke was skipped.

This batch adds 2,824 compiler-origin bytes. Compiler lower bound is now
68,307 of 515,868 code-bearing bytes,
excluding 281 declared C data bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
86.758822%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 67 hours remaining if sustained through harder routines
and pinned objects. Previous checkpoint: 65,483 compiler bytes at
19:34:08 UTC, approximately 68 hours. The full goal remains active.
Evidence: work/menu-helper-probe/qualified-menu.pkl and attribution.json.

## 2026-12-01T20:02:04.289725+00:00 main-menu animation and support

Restored draw_menu_options (912 instruction bytes plus 16 state-table bytes),
draw_menu_background (65 instruction bytes; former assembly label
update_view_size), and get_current_menu (12; former menu_entry_helper).
All 82 LE sites, including the four table entries, match. The original
5,556-byte unit and its 341 LE sites remain fully registered without gaps.
The 4,457-byte menu dispatcher, its 84-byte table and ten layout bytes remain
assembly. The dispatcher still reaches the animation entry at 0x263dc.

The animation follows Deer's original four-state sprite logic: ambient-call
trigger delay, randomized entry position/angle/scale/frame, timed movement,
frame cycling and exit. The predicate at 0x51b68 is the already restored
random_ambient_call, not a keyboard predicate. Empty ABI identities preserve
32-bit random/time calculations before short stores, original reset values,
and the per-state register lifetimes. Two guards retain independent draw
argument scheduling (51 bytes) and decrement/clock-store ordering (8).
Their moved OMF operands are explicitly mapped. Negative probes reject
changed and duplicated preimages. No inline instructions are added.

The shared menu dispatcher structure was compared with NBlood's pinned
menus2.c reference. These custom animation/support bodies follow Deer's
instructions directly. The four-way C state table is verified separately
and excluded as data; declared C data is now 297 bytes. This batch adds
930 compiler-origin bytes, with all 59 guard bytes counted as assembly.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. The compiler exited and
gameplay smoke was skipped.

Compiler lower bound is 69,237 of 515,852
code-bearing bytes. Whole-scope assembly upper bound, including inline,
guards and unattributed pinned objects, is
86.578127%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 67 hours remaining if sustained through harder routines
and pinned objects. Previous checkpoint: 68,307 compiler bytes at
19:49:17 UTC, approximately 67 hours. The full goal remains active.
Evidence: work/menu-main-probe/qualified-support.pkl and support-attribution.json.

## 2026-12-01T20:17:41.437828+00:00 complete menu dispatcher

Restored all ten Deer menu states in menus.c: main menu, in-game menu,
the two hunting selections, destination selection, settings, trophy display,
help, quit confirmation and end-hunt confirmation. NBlood's menus2.c at
pinned revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353 supplies the shared
controller/menu/quit structure; Deer-specific branches, artwork and fields
follow the original instructions. Upstream attribution and licensing remain.
The complete 4,541-byte span contains 4,457 instruction bytes and four
switch tables totaling 84 bytes. All 259 LE sites and targets match.

The original player stride is 0x623, with fields measured relative to
fta at 0x8c0f4. State fields whose meanings differ from the reference retain
measured bindings. The previous-menu value is written as an int but read
through its original short alias. Empty ABI identities retain independent
zero values, tile/angle lifetimes, clock-step setup and selection stores;
they add no inline instructions. Twenty-eight instruction guards retain
register choices, frame-slot placement, independent store/draw setup and
local branch encodings. Their complete 494 bytes count as assembly.
The largest instruction guard is 60 bytes; moved OMF operands are mapped
explicitly. The separate table guard retains all 21 internal target offsets.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 20 regressions pass. All 58 changed/duplicated
guard preimages reject, as do changed table-attribution length and operand
map metadata. Every inventory source remains unambiguous. The compiler
exited; gameplay smoke was skipped.

This batch adds 3,963 compiler-origin instruction bytes and excludes the
separately verified 84-byte table as C data. Compiler lower bound is now
73,200 of 515,768 code-bearing bytes,
with 381 declared C data bytes excluded. Whole-scope
assembly upper bound, including inline, guards and unattributed pinned
objects, is 85.807572%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 65 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 69,237 compiler
bytes at 20:02:04 UTC, approximately 67 hours remaining. The full goal
remains active. Evidence: work/menus-probe/qualified-clock_previous.pkl,
negative-probes.txt, acceptance.log and attribution.json.

## 2026-12-01T20:27:46.107670+00:00 exact input timer restoration

Restored the complete 3,875-byte game input timer in C from NBlood's
game1.c faketimerhandler at pinned revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. All 277 LE sites and targets match.
One final NOP remains in game_input_timer_layout.asm. The C retains
four-tick gating, queue/backlog checks, vehicle input dispatch, averaged
local samples, bot inputs, lag/jitter correction, peer/slave/master delta
packets, synchronization bytes, resend requests and remote quit flags.

Watcom /or shares a preceding function's register-restore epilogue. A
C-only optimizer context supplies an identical restore and sufficient
preceding code to select the original near branches when compiling this
routine separately. The binder verifies its exact public placements,
680-byte prefix hash and all 65 discarded relocations, then removes it.
None of the context functions or globals enters the executable. All nine
compiler-generated early-return branches are checked for their exact
conditions and context destination before their operands are bound to
the existing quit_wait restore at 0x11fa5. No instruction guards are used.

Measured inline code is 101 bytes: one 61-byte byte-copy helper, four
six-byte absolute-value instances and two eight-byte sign instances.
The attribution profile verifies every quoted body, helper-call count and
complete instruction occurrence before crediting the remaining 3,774 bytes
to the compiler. The discarded C context receives no runtime code credit.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 24 regressions pass. Four new tests verify
the nine resolved return destinations and reject changed prefix bytes,
public placements, relocation identities, branch conditions/destinations,
overlapping fixups, unexpected internal references and a duplicate alias.
The compiler exited; gameplay smoke was skipped.

Compiler lower bound is now 76,974 of
515,768 code-bearing bytes; declared C data stays at 381 bytes.
Whole-scope assembly upper bound, including inline, guards and unattributed
pinned objects, is 85.075848%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 62 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 73,200 compiler
bytes at 20:17:41 UTC, approximately 65 hours remaining. The full goal
remains active. Evidence: work/input-timer-probe/timer_context_pragmas.pkl,
extraction.pkl, acceptance.log and attribution.json.

## 2026-12-01T20:40:56.876164+00:00 complete packet receiver restoration

Restored the complete 3,915-byte packet receiver in get_packets.c using
NBlood game1.c from pinned revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. All 215 LE sites and targets match.
The C retains master/slave/peer deltas and FIFO expansion, sync bytes,
quote copy/debug location, new-game and user-map settings, player names,
weapon preferences, readiness and quit messages. Deer-disabled audio is
omitted and case 7 remains a no-op. Existing adjacent padding is retained.

The preceding 140-byte quit-wait C context is verified and discarded,
including all 12 prefix OMF operands. Its identical restore at offset 129
keeps both short early-return branches aimed at the existing 0x11fa5
epilogue after placement. The real quit_wait implementation remains its
separately registered C span. No context code enters the receiver image.

Fifty-four strictly counted frame-instruction patterns cover 106 instances,
334 bytes. Their displacement-only changes are applied simultaneously so
slot permutations cannot cascade. The verifier retains each opcode,
register, immediate and instruction width, rejects missing/additional
instances and forbids overlap with another rewrite or OMF operand. All
334 complete instruction bytes count as assembly. Twenty-eight further
guards cover 732 bytes of register choices, independent setup/store order,
local branch encodings and one redundant sync-head load. Its duplicate
OMF operand is folded only after complete identity/addend verification.

Seven 61-byte byte-copy expansions contribute 427 verified inline bytes.
Quoted bodies, helper-call count and complete image occurrences are checked.
The conservative accounting counts complete frame/guard instructions and
inline expansions even where these overlap; compiler credit is only 2,422
bytes. This is a lower bound, not a claim that every C statement compiles
without a retained encoding adjustment.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 30 regressions pass. Six new tests cover
simultaneous slot swaps, expected counts, opcode/register/immediate/size
integrity, overlap rejection, context removal and shared return identities.
All 108 missing/extra frame probes and 56 changed/duplicated instruction
guard probes reject. Source inventory is unambiguous. The compiler exited;
gameplay smoke was skipped.

Compiler lower bound is now 79,396 of
515,768 code-bearing bytes; declared C data stays at 381 bytes.
Whole-scope assembly upper bound, including inline, guards and unattributed
pinned objects, is 84.606257%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 61 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 76,974 compiler
bytes at 20:27:46 UTC, approximately 62 hours remaining. The full goal
remains active. Evidence: work/receiver-final-probe/qualified-receiver_frames.pkl,
frame-patches.pkl, negative-probes.txt, acceptance.log and attribution.json.

## 2026-12-01T20:50:04.638146+00:00 script loading and compilation support

Restored pass_one (51 bytes, three LE sites), copy_default_scripts (228,
nine), and load_scripts (861, 57) directly in C from the shared gamedef1.c
logic in NBlood revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. All
1,140 bytes and 69 LE sites match without instruction guards or frame
rewrites. Upstream attribution and licensing remain. Deer debug source
locations, file-wrapper calls and omitted final code-size diagnostic follow
the original instructions. The default-copy error branches deliberately
retain the observed file-handle tests rather than correcting their logic.

The loader preserves missing-file/default-copy prompts, external/group
selection, keyboard polling polarity, file reads, script/actor table resets,
compilation, warning/error prompts, grouped-file fallback and fatal paths.
The two clearing helpers contain 63 verified inline bytes: one standalone
rep stosd and the 61-byte byte-clear expansion. All quoted bodies, helper
calls and instruction occurrences are checked. Other support bodies have
no inline instructions. Compiler-origin credit is 1,077 bytes.

The original 9,252-byte unit and all 795 LE sites remain registered:
8,096 bytes of parser/tables/alignment remain assembly, followed by the
three C bodies and sixteen standalone padding bytes. The parser still
calls pass_one at 0x1ca5c, and pass_one reaches parse_command at 0x1ad94.
The exact copy/load boundary is 0x1cb74. All addresses, sizes, continuity
and relocation identities were compared with the previous full inventory.
The remaining command dispatch has 148 entries and 31 distinct handlers;
its handler map is saved for the next restoration pass.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 30 regressions pass. The compiler exited;
gameplay smoke was skipped.

Compiler lower bound is now 80,473 of
515,768 code-bearing bytes; declared C data stays at 381 bytes.
Whole-scope assembly upper bound, including inline, guards and unattributed
pinned objects, is 84.397442%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 61 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 79,396 compiler
bytes at 20:40:56 UTC, approximately 61 hours remaining. The full goal
remains active. Evidence: work/script-parser-probe/pass_one.pkl,
copy_default_scripts.pkl, load_scripts.pkl, command-handlers.json,
acceptance.log and attribution.json.

## 2026-12-01T21:01:00.816782+00:00 complete command parser restoration

Restored the complete command parser in C from NBlood gamedef1.c at pinned
revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. Its 8,094-byte inventory
contains 7,366 instruction bytes and 728 bytes of compiler switch data;
all 726 LE sites and targets match. Two alignment bytes remain standalone
assembly. The complete original 9,252-byte parser/support unit now has C
function bodies, with its guards, inline clearing helpers and padding
still counted as assembly.

The C retains all 147 keyword numbers, actor/state/action/move/AI definitions,
nested braces and conditional fixups, comment/include handling, diagnostics,
music/sound/level/volume/skill/quote metadata, and all 34 startup settings.
Deer's no-op keyword 122 is retained. Measured filename/name dimensions and
sound field widths reproduce the original arrays. All 32 printf diagnostic
sites bind their original format addresses and debug source lines. Upstream
attribution and GPL notices remain.

The initial complete draft already has the exact 8,094-byte size. The real
printf wrapper at 0x5ac04 saves EBX/EDX, and its callee at 0x62aa0 saves
ECX/ESI/EDI/EBP. Declaring its EAX-only clobber restores every handler outside
the startup-setting loop. That loop differs only by a register permutation.
Thirty-two guards cover 195 complete instruction bytes (largest nine bytes),
with explicit identity maps for every overlapped OMF operand. No inline
instructions or frame rewrites are added. Compiler credit is 7,171 bytes.
Both dispatch tables, 148 keyword cases and 34 startup-setting cases, are
verified by their pinned 728-byte hash and in-body targets before exclusion
as C data. Declared C data is now 1,109 bytes.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 30 regressions pass; all 64 changed/duplicated
guard preimages reject. Source inventory and all original LE identities
remain intact. The compiler exited; gameplay smoke was skipped.

Compiler lower bound is now 87,644 of
515,040 code-bearing bytes. Whole-scope assembly upper bound,
including inline, guards and unattributed pinned objects, is
82.983069%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline
is approximately 55 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 80,473 compiler
bytes at 20:50:04 UTC, approximately 61 hours remaining. The full goal
remains active. Evidence: work/command-parser-probe/qualified.pkl,
printf_eax.pkl, diagnostics.pkl, negative-probes.txt, acceptance.log
and attribution.json.

## 2026-12-01T21:11:55.105855+00:00 actor script execution wrapper

Restored execute_scripts at 0x23b2c: all 580 bytes and 28 LE sites match
directly under Watcom 10.5 /of+ /5r /otexan /zp1. The active NBlood
gamedef2.c reference is revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
Deer omits Redneck's statnum-1 actor sleep block. Preserve its early return,
the statnum-6 prop cases, script pointer setup, invalid-sector deletion,
action animation, parser loop, kill/squish handling and movement calls.

The wrapper contributes 568 compiler-origin bytes and two six-byte inline
absolute-value expansions. Both helper calls, quoted instructions and
machine sequences are verified by attribution. There are no guards or
frame rewrites. The remaining interpreter/tables/alignment span is 23,056
bytes. Its entry parse is 0x1e3e8; execute_scripts starts at 0x23b2c.
Together both spans preserve the prior 23,636 bytes and all 1,620 LE sites.

The full windowless DOSBox Staging build verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every LE identity. All 30 regressions pass. Compiler exited; gameplay
smoke skipped. Compiler lower bound: 88,212 of
515,040 code-bearing bytes. Assembly upper bound,
including inline, guards and pinned objects: 82.872787%.
Cumulative measured-rate projection from the actual 09:54:53 UTC baseline:
approximately 56 hours remaining if sustained through harder routines
and pinned objects. Previous checkpoint: 87,644 compiler bytes at
21:01:00.816782 UTC, approximately 55 hours. Goal remains active.
Evidence: work/runtime-execute-probe/execute_scripts.pkl, original.lst,
acceptance.log and attribution.json.

## 2026-12-01T21:57:04.780145+00:00 complete runtime opcode interpreter

Restored script_execute in C at 0x1e11c: all 23,054 bytes and 1,592 LE
sites match. The original parse entry remains 0x1e3e8, with 716 bytes of
compiler dispatch data before it. The final two alignment bytes remain
at 0x23b2a, followed by the already restored execute_scripts at 0x23b2c.
The separate parse_if_else C span at 0x1e0e4 remains unchanged.

The complete 131-handler interpreter is adapted from pinned NBlood
gamedef2.c revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. It includes
Deer's hunting callbacks, hit detection, facing/visibility calculation,
sector hitag conditions, 0x623-byte player layout, no-op commands, removed
actor cases, sound handling and debug locations. Upstream attribution
and GPL notice remain. Removed 1,888 unused reference macros without
changing emitted CODE, fixups or external symbols.

Watcom emits an extra 56-byte conditional helper before the tables. A
strict placement profile verifies its bytes, publics and five OMF fields,
then removes it and rebases all 185 internal CODE operands exactly once.
The six dispatch tables have 179 entries; their measured hash, target
ranges and complete table operand map are verified independently before
excluding them from instruction attribution.

The qualified C uses 201 unique complete-instruction guards totaling
4,007 bytes, plus the table placement guard. Seven absolute external
operands are copied from retained OMF operands to preserve original loads
removed by compiler common-subexpression elimination; six redundant
compiled operands are folded only into identical retained identities.
Copies preserve segment, frame, target, width, kind, displacement and
encoded addend. The verifier rejects relative/internal copies, missing or
ambiguous anchors, changed addends and colliding/outside output sites.
Every overlapped field is explicitly mapped. All 404 changed/duplicate
guard-preimage probes reject. The largest instruction guard is 486 bytes
of equivalent player-respawn store ordering and register allocation;
all affected instruction bytes are counted as assembly.

Three absolute-value and two sign helpers contribute 34 verified inline
bytes. All quoted helper bodies, call counts and emitted sequences match.
Compiler-origin credit is 18,297 bytes, excluding both inline and the
complete guarded instruction ranges. No stack-slot rewrite or pointer
snapshot alias is used.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 42 regressions pass. Removing an obsolete
comment afterward was checked by recompiling production C and comparing
its complete CODE/fixups/externals with the qualified input. Compiler
processes exited; gameplay smoke was skipped.

Compiler lower bound is now 106,509 of
514,324 code-bearing bytes; declared C data excluded:
1,825. Assembly upper bound, including inline,
guards and unattributed pinned objects: 79.291458%.
Cumulative measured-rate projection from the actual 09:54:53 UTC / 1,993-byte
baseline is approximately 47 hours remaining if sustained through
harder routines and pinned objects. Previous completed checkpoint:
21:11:55.105855 UTC / 88,212 compiler bytes / approximately 56 hours;
the 21:42:33.829310 research checkpoint still had 88,212 bytes and projected
approximately 58 hours. The full goal remains active. Weekly usage checked
at 75% consumed / 25% remaining; the user's pause threshold was not reached.
Evidence: work/runtime-execute-probe/parser-normalized.pkl,
qualified-parser.pkl, qualify-parser.log, parser-negative-probes.txt,
parser-acceptance.log and parser-attribution.json.

## 2026-12-01T22:06:59.380924+00:00 actor movement

Restored move_actor at 0x1d43c in C, preserving all 3,240 bytes and 170 LE
sites. The active NBlood gamedef2.c reference remains pinned revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. Deer-specific flag steering,
jump/wind-up timing, predictive facing, position updates, dead-actor shading,
vertical clamps, player friction, movement cadence, water/boat speed rules
and wall/sector collision recovery follow the original instructions.
Both collision paths share the original sector trace/floor-store tail.

The unhinted shared-tail source emits 3,205 versus 3,240 original bytes and
qualifies with 1,322 guarded bytes. A zero-instruction short identity keeps
actor classification in DI: parm DI/value DI gives 3,220 and 1,217 guarded
bytes; parm EDI/value DI gives 3,223 and 1,224 guarded bytes. Retain the
short DI form. badguy returns AX only; its upper EAX bits are not a boolean
result. The source and attribution check the identity's exact empty ABI.
Removing the unused absolute-value helper leaves CODE/fixups/externals
unchanged and avoids claiming an unused inline kernel.

Forty-six unique complete-instruction guards cover register choices,
frame slots, equivalent address arithmetic and load scheduling. Maximum
133 bytes. One absolute operand is copied from an identical retained
input operand to restore an original load removed by compiler CSE;
no operands are folded. All 92 changed/duplicate preimage probes reject.
The two sign and two variable-shift multiply helpers contain 26 verified
inline bytes; quoted bodies, source call counts and emitted sequences
are checked independently. Compiler-origin credit: 1,997 bytes.

The full windowless DOSBox Staging build verifies 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 42 regressions pass. The compiler exited;
gameplay smoke was skipped. Compiler lower bound is now
108,506 of 514,324 code-bearing bytes;
whole assembly upper bound including inline, guards and unattributed
pinned objects is 78.903182%.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 46 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 21:57:04.780145
UTC / 106,509 compiler bytes / approximately 47 hours. Weekly usage was
checked at 76% consumed / 24% remaining, outside the user's pause range.
The goal remains active. Evidence: work/actor-move-final/move_class_di.c/.pkl,
qualified-move_class_di.pkl, qualification-move_class_di.log,
negative-probes.txt, acceptance.log and attribution.json.

## 2026-12-01T22:19:05.510275+00:00 sprite and sector update helpers

Restored twelve complete actor helper bodies, 2,980 bytes and 84 LE sites,
from the active NBlood actors1.c reference at pinned revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. The helpers preserve sprite
collision/movement, velocity-driven placement, sprite queue insertion,
three loot spawners, two debris spawners, sector interpolation setup/clear
and moving-sector walls. The radius diagnostic retains Deer's original
notice-only body and six-argument ABI, including ret 8.

- actor_radius_notice: 0x24010, 19 bytes, 1 LE sites.
- move_sprite_engine: 0x24024, 985 bytes, 36 LE sites.
- move_sprite_velocity: 0x24400, 126 bytes, 3 LE sites.
- insert_sprite_queue: 0x24480, 153 bytes, 11 LE sites.
- spawn_money: 0x2451c, 125 bytes, 1 LE sites.
- spawn_mail: 0x2459c, 125 bytes, 1 LE sites.
- spawn_paper: 0x2461c, 125 bytes, 1 LE sites.
- spawn_guts: 0x2469c, 400 bytes, 2 LE sites.
- spawn_guts_directed: 0x2482c, 232 bytes, 1 LE sites.
- set_sector_interpolation: 0x24914, 204 bytes, 9 LE sites.
- clear_sector_interpolation: 0x249e0, 169 bytes, 9 LE sites.
- move_sector_walls: 0x24a8c, 317 bytes, 9 LE sites.

Eleven bodies match directly without guards. The moving-sector wall
routine requires one 19-byte complete-instruction guard: two independent
coordinate loads are scheduled in reverse order around a stack push and
angle load. Both affected OMF operands are explicitly remapped. The
rotation helper takes its first four arguments in EAX, EDX, ECX, EBX;
its stack angle is a promoted 32-bit value. The full typed declaration
produces identical CODE/fixups/externals to the verified legacy declaration.
The other 298 code bytes of this routine compile directly.

There are no inline instructions or new operand copies/folds. Compiler
credit is 2,961 bytes; all 19 guarded bytes count as assembly. Preserve
27 original alignment bytes in standalone layout spans. The remaining
actor_updates assembly starts at 0x24bcc and retains 3,240 bytes and 139
LE sites. All original 6,247 unit bytes and 223 LE sites remain registered,
contiguous, with identical identities and no overlaps.

The full windowless DOSBox Staging build verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and every loader fixup. All 42 regressions pass; both changed/duplicate
coordinate-guard preimages reject. The compiler exited; gameplay smoke
was skipped. Compiler lower bound: 111,467 of
514,324 code-bearing bytes. Whole assembly upper bound
including inline, guards and unattributed pinned objects:
78.327475%.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 46 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 22:06:59.380924
UTC / 108,506 compiler bytes / approximately 46 hours. Weekly allowance
was checked at 77% consumed / 23% remaining, outside the pause range.
The goal remains active. Evidence: work/actor-update-probe/first-compile.log,
walls-qualification.log, qualified-move_sector_walls.pkl,
integrated-spans.pkl, negative-probes.txt, acceptance.log and attribution.json.


## 2026-12-01T22:31:13.906074+00:00 direct C actor movers and remaining actor entries

Replace the complete remaining actor_updates unit with 30 direct C bodies.
The pinned NBlood/Redneck-Rampage-RE actors2.c provides dummy-player,
player and falling-object loops; actors4.c provides the matching portions
of Deer's much smaller main actor loop. Preserve attribution and GPL notices.
The menu selector uses menus1.c with Deer's zero selection for menu 110.
Marker search, Escape release and diagnostic entries follow Deer's instructions.

- move_cyclers: 0x24bcc, 7 bytes, 0 LE sites.
- find_actor_marker: 0x24bd4, 84 bytes, 4 LE sites.
- actor_hit_notice: 0x24c30, 19 bytes, 1 LE sites.
- move_fx_notice: 0x24c44, 17 bytes, 1 LE sites.
- move_dummy_players: 0x24c58, 461 bytes, 36 LE sites.
- move_players: 0x24e28, 924 bytes, 29 LE sites.
- move_standables_notice: 0x251c4, 17 bytes, 1 LE sites.
- move_fallers: 0x251d8, 820 bytes, 21 LE sites.
- move_fta_notice: 0x2550c, 17 bytes, 1 LE sites.
- empty_before_weapons: 0x25520, 7 bytes, 0 LE sites.
- move_weapons: 0x25528, 7 bytes, 0 LE sites.
- move_transports: 0x25530, 17 bytes, 1 LE sites.
- move_actors: 0x25550, 296 bytes, 18 LE sites.
- move_respawns_notice: 0x25678, 17 bytes, 1 LE sites.
- find_player_notice: 0x2568c, 19 bytes, 1 LE sites.
- find_other_player_notice: 0x256a0, 19 bytes, 1 LE sites.
- get_player_angle_notice: 0x256b4, 19 bytes, 1 LE sites.
- check_hit_wall_notice: 0x256c8, 17 bytes, 1 LE sites.
- check_hit_sprite_notice: 0x256dc, 17 bytes, 1 LE sites.
- move_explosions: 0x256f0, 17 bytes, 1 LE sites.
- move_effectors: 0x25710, 17 bytes, 1 LE sites.
- dummy_func: 0x25730, 17 bytes, 1 LE sites.
- ten_text: 0x25744, 17 bytes, 1 LE sites.
- change_menu: 0x25758, 112 bytes, 7 LE sites.
- save_temp: 0x257c8, 17 bytes, 1 LE sites.
- get_angle_players: 0x257dc, 17 bytes, 1 LE sites.
- load_player_header: 0x257f0, 21 bytes, 1 LE sites.
- load_player: 0x25808, 19 bytes, 1 LE sites.
- save_player: 0x2581c, 19 bytes, 1 LE sites.
- escape_key_released: 0x25830, 67 bytes, 4 LE sites.

All 3,141 body bytes and 139 LE relocation sites match directly with
Watcom 10.5 /of+ /5r /otexan /zp1. No inline instructions, byte guards,
operand copies or folds are added. Retain 99 original alignment bytes in
separate registered layout spans. The original 3,240-byte range is contiguous,
with identical LE identities and no overlaps; actor_updates.asm is removed.

The full windowless DOSBox Staging gate verifies the original 833,363-byte
executable and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298.
All 42 regressions pass. Compiler exited; gameplay smoke was skipped.
Compiler lower bound: 114,608 of 514,324
code-bearing bytes. Whole assembly upper bound, including inline, guards
and unattributed pinned objects: 77.716770%.
Standalone assembly upper bound: 40.425930%.
Verified inline instructions remain 1,264 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 45 hours remaining, assuming the rate
continues through harder routines and pinned objects. Previous checkpoint:
22:19:05.510275 UTC / 111,467 compiler bytes / approximately 46 hours.
Weekly allowance: 78% consumed / 22% remaining, outside the pause range.
The goal remains active. Evidence: work/actor-movers-probe/original.bin/.lst,
qualification.log, integrated-spans.pkl, acceptance.log and attribution.json.


## 2026-12-01T22:44:28.385400+00:00 direct C sector, animation and hitscan helpers

Replace 49 bodies in map_sector with exact C. Use the pinned
NBlood/Redneck-Rampage-RE sector1.c, player1.c and menus3.c reference,
retaining GPL attribution, Deer's structure layouts and diagnostic behavior.

- palette_fade: 0x27980, 221 bytes, 5 LE sites.
- animation_sounds: 0x28ac0, 17 bytes, 1 LE sites.
- logo_animation_sounds: 0x28ad4, 17 bytes, 1 LE sites.
- play_animation: 0x28ae8, 19 bytes, 1 LE sites.
- play_map_animation: 0x28afc, 17 bytes, 1 LE sites.
- show_map_frame: 0x28b10, 17 bytes, 1 LE sites.
- call_sound_player_notice: 0x28b30, 19 bytes, 1 LE sites.
- sector_call_sound_notice: 0x28b44, 19 bytes, 1 LE sites.
- check_activator_motion_notice: 0x28b58, 19 bytes, 1 LE sites.
- check_door_tile_notice: 0x28b6c, 19 bytes, 1 LE sites.
- is_block_door_notice: 0x28b80, 19 bytes, 1 LE sites.
- is_under_operator_notice: 0x28b94, 19 bytes, 1 LE sites.
- is_near_operator_notice: 0x28ba8, 19 bytes, 1 LE sites.
- check_player_sector: 0x28bbc, 75 bytes, 4 LE sites.
- sprite_distance_2d: 0x28c08, 42 bytes, 0 LE sites.
- sprite_distance_3d: 0x28c34, 52 bytes, 0 LE sites.
- find_player_distance: 0x28c68, 306 bytes, 15 LE sites.
- find_other_player_distance: 0x28d9c, 209 bytes, 10 LE sites.
- do_animations: 0x28e70, 705 bytes, 52 LE sites.
- get_animation_goal: 0x29134, 61 bytes, 2 LE sites.
- set_animation: 0x29174, 164 bytes, 8 LE sites.
- animate_camera_sprite: 0x29218, 232 bytes, 13 LE sites.
- animate_walls_notice: 0x29300, 17 bytes, 1 LE sites.
- activate_warp_elevators_notice: 0x29314, 19 bytes, 1 LE sites.
- operate_sectors_notice: 0x29328, 17 bytes, 1 LE sites.
- operate_respawns: 0x2933c, 202 bytes, 9 LE sites.
- operate_activators_notice: 0x29410, 17 bytes, 1 LE sites.
- operate_master_switches_notice: 0x29424, 17 bytes, 1 LE sites.
- operate_forcefields_notice: 0x29438, 17 bytes, 1 LE sites.
- check_hit_switch_notice: 0x2944c, 19 bytes, 1 LE sites.
- activate_by_sector_notice: 0x29460, 17 bytes, 1 LE sites.
- break_wall_notice: 0x29474, 17 bytes, 1 LE sites.
- check_hit_wall_notice2: 0x29488, 19 bytes, 1 LE sites.
- check_player_hurt_notice: 0x2949c, 17 bytes, 1 LE sites.
- check_hit_ceiling_notice: 0x294b0, 19 bytes, 1 LE sites.
- check_hit_sprite_notice2: 0x294d0, 17 bytes, 1 LE sites.
- align_warp_elevators_notice: 0x294e4, 17 bytes, 1 LE sites.
- cheat_keys_notice: 0x294f8, 17 bytes, 1 LE sites.
- check_sectors_notice: 0x2950c, 17 bytes, 1 LE sites.
- do_furniture_notice: 0x29520, 17 bytes, 1 LE sites.
- set_player_palette: 0x29540, 46 bytes, 3 LE sites.
- empty_player_entry: 0x29570, 7 bytes, 0 LE sites.
- quick_kill_notice: 0x29578, 17 bytes, 1 LE sites.
- force_player_angle: 0x2958c, 69 bytes, 0 LE sites.
- player_tracers_notice: 0x295d4, 19 bytes, 1 LE sites.
- scan_player_view: 0x295e8, 229 bytes, 11 LE sites.
- hit_sprite_distance: 0x296d0, 324 bytes, 14 LE sites.
- hit_player_wall: 0x29814, 131 bytes, 2 LE sites.
- aim_notice: 0x29898, 19 bytes, 1 LE sites.

All 3,647 body bytes and 180 LE sites match directly with Watcom 10.5
/of+ /5r /otexan /zp1. There are no byte patches, copied or folded operands.
The two nearest-player queries retain nine six-byte absolute-value kernels;
palette fading retains one 14-byte VGA retrace kernel. Verify the quoted
bodies, call counts and executable sequences independently: 68 inline bytes,
3,579 compiler bytes. All three modified-body probes reject.

Preserve 142 separate layout bytes. draw_overhead_map.asm retains the
4,191-byte drawing body at 0x27a60 and its 121 LE sites. The entire original
7,980-byte map_sector range and all 301 LE sites remain contiguous and exact.
The old aggregate map_sector.asm is removed after splitting.

The full windowless DOSBox Staging gate verifies all 833,363 bytes and
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298.
All 42 regressions pass. Compiler exited; gameplay smoke was skipped.
Compiler lower bound: 118,187 of 514,324
code-bearing bytes. Whole assembly upper bound including inline, guards
and unattributed pinned objects: 77.020905%.
Standalone assembly upper bound: 38.565540%.
Verified inline instructions: 1,332 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 44 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 22:31:13.906074 UTC /
114,608 compiler bytes / approximately 45 hours. Weekly allowance was checked
at 79% consumed / 21% remaining, outside the pause range. Goal remains active.
Evidence: work/map-sector-probe/original.bin/.lst, direct-compile.log,
qualification.log, integrated-spans.pkl, negative-inline-probes.log,
acceptance.log and attribution.json. The unintegrated overhead-map candidate
and complete-instruction qualification are retained for further research.


## 2026-12-01T22:57:19.383799+00:00 C overhead map renderer

Replace draw_overhead_map.asm at 0x27a60 with a C adaptation of the pinned
NBlood/Redneck-Rampage-RE menus3.c and PRAGMAS.H. Preserve Deer's extra
status-1 marker loop, including the original reuse of its tile value as a
sprite-array index. Preserve red/white wall lines, floor-sprite outlines,
connected-player markers, scroll/co-op behavior, motorcycle/boat tiles,
fixed-point transforms, palette/shade/flags and clipped drawing bounds.

The 4,070-byte raw C candidate uses a small struct to retain persistent map
coordinates and 32-bit promoted drawing arguments. The fully typed declaration
matches the unprototyped-call experiment's CODE/fixups/externals exactly.
Register/stack choices, load widths, branch encodings and scheduling require
92 unique complete-instruction guards, totaling 3,130 output bytes, maximum
143. There are no copied or folded operands. Qualification preserves all
4,191 original bytes and 121 LE sites. All 184 changed/duplicate-preimage
probes reject. The one-byte adjacent alignment remains separate assembly.

Keep fixed-point kernels explicit because the pinned compiler lacks a native
64-bit integer type: ten five-byte mulscale, six six-byte mulscale16,
eighteen 18-byte dmulscale16 and one six-byte klabs instance total 416 inline
bytes. Verify quoted bodies, source calls and executable sequences; all four
changed-body probes reject. Count all guard output plus all inline bytes
conservatively, including any overlap. Compiler credit is only 645 bytes.
The entire former map_sector logic range is now sourced from 50 C bodies;
its 142 original layout bytes remain in standalone assembly.

The full windowless DOSBox Staging gate verifies the 833,363-byte executable,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
and original relocations. All 42 regressions pass. Compiler exited; gameplay
smoke was skipped. Compiler lower bound: 118,832 of
514,324 code-bearing bytes. Whole assembly upper bound
including guards, inline and unattributed pinned objects: 76.895498%.
Standalone assembly upper bound: 38.230264%.
Verified inline instructions total 1,748 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 44 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 22:44:28.385400 UTC /
118,187 compiler bytes / approximately 44 hours. Weekly allowance was checked
at 80% consumed / 20% remaining, outside the pause range. Goal remains active.
Evidence: work/map-sector-probe/qualification-overhead_struct_coords_promoted.log,
overhead_struct_coords_promoted.c/.pkl, overhead-final/draw_overhead_map.c/.pkl,
qualified.pkl, negative-guard-probes.log, negative-inline-probes.log,
acceptance.log and attribution.json. Further work can reduce the layout guards.


## 2026-12-01T23:11:58.102327+00:00 C input collection and hunt weapon dispatch

Adapt the pinned NBlood/Redneck-Rampage-RE player3.c input flow to the
measured Deer controls, movement limits, sneak toggle, tagged-sector behavior
and hunting activity fields. Weapon firing/display use Deer's five-case
mode dispatch. Eight small input entries retain their exact original behavior.

- shoot_hunt_weapon: 0x298ac, 111 bytes, 8 LE sites.
- display_masks_notice: 0x29920, 17 bytes, 1 LE sites.
- display_hunt_weapon: 0x29934, 138 bytes, 9 LE sites.
- get_player_input: 0x299c0, 1786 bytes, 146 LE sites.
- get_motorcycle_input: 0x2a0bc, 7 bytes, 0 LE sites.
- get_boat_input: 0x2a0c4, 7 bytes, 0 LE sites.
- player_increment_zero: 0x2a0cc, 9 bytes, 0 LE sites.
- player_inventory_zero: 0x2a0d8, 9 bytes, 0 LE sites.
- player_increment_empty: 0x2a0e4, 7 bytes, 0 LE sites.
- player_has_key: 0x2b41c, 9 bytes, 0 LE sites.
- computer_input_notice: 0x2b430, 17 bytes, 1 LE sites.

The get_player_input span also retains clear_sneaking at offset 0 and
get_sneaking at offset 24; its public input entry is offset 84 (0x29a14).
Keep those C helper definitions in the original context so Watcom expands
get_sneaking inline in input collection while retaining the standalone entry.
Use a stack-resident volatile sneak value and a short second mulscale9
argument; the latter preserves the original word-load LE operands.

All 2,117 bytes and 165 LE sites qualify with Watcom 10.5 /of+ /5r
/otexan /zp1. Ten spans match directly; input uses 21 complete-instruction
guards, 376 output bytes, maximum 55, with no operand copies or folds.
All 42 changed/duplicate guard-preimage probes reject. Four six-byte
mulscale9 kernels total 24 inline bytes; verify bodies, calls and machine
sequences independently. Two five-entry compiler jump tables are 40 bytes
of checked data, excluded from the instruction denominator. Three modified
inline/dispatch-data probes reject. Credit 1,677 compiler bytes.

Preserve 52 separate layout bytes. process_player_input.asm retains the
4,907-byte movement body at 0x2a0f0 and 61 LE sites. The original 7,076-byte
player_input unit and all 226 LE sites remain contiguous with identical
identities; the old aggregate assembly file is removed.

Full windowless DOSBox Staging acceptance verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
and original loader fixups. All 42 regressions pass. Compiler exited;
gameplay smoke skipped. Compiler lower bound: 120,509 of
514,284 code-bearing bytes (40 newly declared C data bytes
are excluded). Whole assembly upper bound including inline, guards and
unattributed pinned objects: 76.567616%.
Standalone assembly upper bound: 37.345520%.
Verified inline instructions: 1,772 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 44 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 22:57:19.383799 UTC /
118,832 compiler bytes / approximately 44 hours. Weekly allowance was checked
at 81% consumed / 19% remaining, outside the pause range. Goal remains active.
Evidence: work/player-input-probe/original.bin/.lst, qualification-input_vol_sneak_first_short.log,
input_vol_sneak_first_short.c/.pkl and final/get_player_input.c/.pkl,
qualified.pkl, integrated-spans.pkl, qualification.log, negative-guard-probes.log,
negative-attribution-probes.log, acceptance.log and attribution.json.
Next: the remaining process_player_input movement body.


## 2026-12-01T23:25:08.857901+00:00 C main player movement

Replace process_player_input.asm at 0x2a0f0 with C adapted from the pinned
NBlood/Redneck-Rampage-RE player4.c and Deer's measured movement flow.
Preserve trace and sector checks, height/collision state, camera ownership,
exit timing, sway/bobbing, gravity and jumping, friction, clipping, tagged
sectors 2002/2003, collision callbacks, footsteps, recoil, view centering and
firing. Deer's player health is set to 32 and its shield to zero; most
reference vehicle/water/gameplay branches are absent. Keep Deer's jump
counter threshold 768, small aim increments and view clamps 250/-90.

All 4,907 bytes and 61 LE sites qualify with Watcom 10.5 /of+ /5r
/otexan /zp1. The raw compiler body is 4,888 bytes. Seventy-five unique
complete-instruction guards preserve register choices, stack slots,
scheduling, widths and redundant original comparisons: 1,440 output bytes,
maximum 115. There are no operand copies/folds. Every changed and duplicate
preimage rejects: 150 negative probes.

Use the signed-byte formal argument for the first ksgn call so its original
byte read and LE target remain exact. Keep six six-byte klabs kernels,
one eight-byte ksgn, two nine-byte sgn and two five-byte mulscale kernels:
72 inline bytes. Ordinary compiler intrinsic abs handles the two friction
threshold comparisons. Verify quoted bodies, source calls and executable
sequences; all four changed-body probes reject. Compile-time layout checks
verify the full 0x623 player stride and motorcycle, water-state and recoil
offsets. Credit 3,395 compiler bytes; all guarded/inline bytes remain in the
assembly upper bound, conservatively including any overlap.

The entire former player_input range now uses 12 C spans covering 7,024
bytes, including 40 checked dispatch-data bytes. Preserve all 52 separate
alignment bytes, complete 7,076-byte continuity and all 226 LE sites.
No span addresses, sizes or relocation identities change in this step.

Full windowless DOSBox Staging acceptance verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original loader fixups. All 42 regressions pass. Compiler exited;
gameplay smoke skipped. Compiler lower bound: 123,904 of
514,284 code-bearing bytes. Whole assembly upper bound,
including guards, inline and unattributed pinned objects:
75.907475%. Standalone assembly upper bound:
35.580408%. Verified inline instructions:
1,844 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 43 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 23:11:58.102327 UTC /
120,509 compiler bytes / approximately 44 hours. Weekly allowance was checked
at 82% consumed / 18% remaining, outside the pause range. Goal remains active.
Evidence: work/player-move-probe/original.bin/.lst, process_player_input.c/.pkl,
qualification.log, qualified-process_player_input.pkl, negative-guard-probes.log,
negative-inline-probes.log, acceptance.log and attribution.json.

## 2026-12-01T23:37:40.860622+00:00 C trophy recording and score persistence

Restore ten Deer-specific score/trophy routines from 0x53600 through 0x53e37:
- save_best_scores: 0x53600, 212 bytes, 17 LE sites.
- load_best_scores: 0x536d4, 99 bytes, 4 LE sites.
- has_trophy_hit: 0x53738, 112 bytes, 5 LE sites.
- is_trophy_eligible: 0x537a8, 114 bytes, 0 LE sites.
- random_score_fraction: 0x5381c, 41 bytes, 0 LE sites.
- set_hunt_score: 0x53848, 12 bytes, 1 LE sites.
- record_trophy_hit: 0x53854, 891 bytes, 60 LE sites.
- copy_score_record: 0x53bd0, 52 bytes, 1 LE sites.
- insert_high_score: 0x53c04, 529 bytes, 45 LE sites.
- check_high_score: 0x53e18, 31 bytes, 1 LE sites.

The C spans cover 2,093 original bytes and 134 LE sites. Keep ten separate
alignment bytes and the remaining 4,941-byte trophy_render.asm at 0x53e37;
the complete original 7,044-byte range and all relocation identities remain
registered and contiguous. Eligibility, random fractions, score assignment,
record copying, score saving and high-score menu selection match directly.
Use Watcom 10.5 /4r /s /or /of+ /5r /otexan /zp1.

Model score records with a 15-byte stride: only the score and three initial
bytes are copied, exactly as in the original. The saved block is 91 bytes,
including the four unsigned species results and five 15-byte records.
Use tile IDs in species variable names rather than assigning unproven animal
names. Trophy recording preserves the 20-record cap, duplicate-hit exclusion,
weapon eligibility, per-tile score calculations/clamps, counters and notices.

Keep 18 complete-instruction guards for allocation/scheduling, return layouts,
and original stack slots: 351 output bytes, maximum 77 bytes, no relocation
copies/folds. All 36 changed/duplicate preimage probes reject. There are no new
inline instruction bodies. Credit 1,742 compiler-generated bytes; all guarded
bytes remain in the assembly upper bound. Direct sprite indexing preserves the
original absolute field references; a cached pointer removed those relocation
identities and was rejected before integration.

Full windowless DOSBox Staging acceptance verifies the original 833,363-byte
size, SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
and complete loader relocations. All 42 regressions pass. Compiler process
exited; gameplay smoke skipped.

Compiler lower bound: 125,646 / 514,284 code-bearing bytes.
Whole assembly upper bound including guards, inline code and unattributed
pinned objects: 75.568752%.
Standalone assembly upper bound: 34.674715%.
Verified inline remains 1,844 bytes.

Remaining-time projection from the actual 09:54:53 UTC / 1,993-byte baseline
is approximately 43.1 hours if the cumulative measured rate continues through
harder routines and pinned objects. Previous checkpoint: 23:25:08.857901 UTC /
123,904 compiler bytes / approximately 43 hours. Weekly usage: 84% consumed,
16% remaining, outside the requested pause range. Goal remains active.
Next: the remaining trophy display/name-entry routines, then hunting actions.
Evidence: work/trophy-probe/original.bin/.lst, per-routine C/.pkl files,
qualification.log, negative-guard-probes.log, integrated-spans.pkl,
remaining.bin, acceptance.log and attribution.json.

## 2026-12-01T23:51:42.497836+00:00 C trophy display, initials and hunting scope

Restore all nine remaining trophy_render routines:
- edit_score_initials: 0x53e38, 2145 bytes, 189 LE sites.
- show_hunt_summary: 0x5469c, 909 bytes, 49 LE sites.
- reset_trophy_scores: 0x54a2c, 197 bytes, 21 LE sites.
- read_initial_key: 0x54af4, 657 bytes, 64 LE sites.
- draw_scope_reticle: 0x54d90, 77 bytes, 4 LE sites.
- initialize_hunt_scope: 0x54de0, 73 bytes, 7 LE sites.
- prepare_hunt_scope: 0x54e2c, 374 bytes, 36 LE sites.
- draw_hunt_scope: 0x54fa4, 329 bytes, 21 LE sites.
- initialize_scope_sprites: 0x550f0, 146 bytes, 12 LE sites.

The new C spans cover 4,907 bytes / 403 LE sites; preserve 34 separate layout
bytes. Together with the preceding score-file/trophy-hit restoration, the
entire original 7,044-byte unit is now 19 C spans plus 44 layout bytes,
with all 537 LE identities and contiguous placement preserved. Remove the
exhausted trophy_render.asm.

Use Watcom 10.5 /4r /s /or /of+ /5r /otexan /zp1. Six routines match directly,
including the 2,145-byte initials editor and 657-byte key translator with
all 160 dispatch-data bytes. Mark the asynchronously supplied scan byte
volatile to preserve the exact read/clear ordering and register allocation.
Move local initializations to their original lifetimes; use the drawing
helper's four-register clobber contract. Independent early-return tests
preserve the summary's original calls and return paths. Check 15/20/44/40/3-byte
score, hit, sprite, sector and scope-entry layouts at compile time.
The pinned RR BUILD.H agrees with the signed-short tile-size arrays; Deer
instructions determine the scope logic and field addresses.

Three routines retain 28 complete-instruction guards: 565 output bytes,
maximum 51. Five additional absolute external operands reuse unchanged
identities/addends; no duplicate-operand folds are needed. All 56 changed
or duplicate preimage probes reject. Verify both dispatch tables against
literal pinned targets and exclude their 160 bytes from instruction coverage;
both wrong-table probes reject. Credit 4,182 compiler bytes. No new inline
assembly; guarded output remains in the assembly upper bound. The complete
former trophy unit now contains 5,924 credited compiler bytes, 916 guarded
bytes, 160 checked data bytes and 44 alignment bytes.

Full windowless DOSBox Staging acceptance verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and the original loader relocations. All 42 regressions pass. The compiler
process exited; gameplay smoke skipped.

Compiler lower bound: 129,828 / 514,124 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed
pinned objects: 74.747726%.
Standalone assembly upper bound: 32.444232%.
Verified inline remains 1,844 bytes. Declared C data excluded:
2,025 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 41.9 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 23:37:40.860622 UTC /
125,646 compiler bytes / approximately 43.1 hours. Weekly allowance: 85% used,
15% remaining, outside the requested pause range. Goal remains active.
Next: hunt_actions.asm, beginning with water-sprite maintenance.
Evidence: work/trophy-display-probe/original.bin, per-routine .c/.pkl files,
qualification.log, integrated-spans.pkl, negative-guard-probes.log,
negative-data-probes.log, acceptance.log and attribution.json.

## 2026-12-02T00:03:10.248671+00:00 C water animation and shotgun/rifle controls

Restore nineteen routines from the original hunting-action unit:
- initialize_water_sprites: 0x55184, 12 bytes, 0 LE sites.
- animate_water_sprites: 0x55190, 178 bytes, 12 LE sites.
- water_action_noop1: 0x55244, 7 bytes, 0 LE sites.
- water_action_noop2: 0x5524c, 7 bytes, 0 LE sites.
- set_shotgun_state: 0x55260, 235 bytes, 23 LE sites.
- toggle_shotgun: 0x558d0, 33 bytes, 1 LE sites.
- initialize_shotgun: 0x558f4, 51 bytes, 3 LE sites.
- get_shotgun_ammo: 0x55928, 12 bytes, 1 LE sites.
- switch_shotgun_ammo: 0x55934, 83 bytes, 4 LE sites.
- reload_shotgun: 0x55988, 97 bytes, 6 LE sites.
- display_shotgun: 0x559ec, 433 bytes, 35 LE sites.
- set_rifle_state: 0x55ba0, 243 bytes, 25 LE sites.
- fire_hunt_rifle: 0x55c94, 722 bytes, 26 LE sites.
- toggle_rifle: 0x55f68, 33 bytes, 1 LE sites.
- initialize_rifle: 0x55f8c, 51 bytes, 3 LE sites.
- get_rifle_ammo: 0x55fc0, 12 bytes, 1 LE sites.
- switch_rifle_ammo: 0x55fcc, 83 bytes, 4 LE sites.
- reload_rifle: 0x56020, 97 bytes, 6 LE sites.
- display_rifle: 0x56084, 598 bytes, 46 LE sites.

The C spans cover 2,987 bytes / 197 LE sites. Fourteen match directly with
Watcom 10.5 /4r /s /or /of+ /5r /otexan /zp1. Preserve the first 38 separate
layout bytes, the 1,413-byte shotgun_fire.asm at 0x5534b (including its leading
alignment/table), and the 4,326-byte hunt_actions.asm remainder at 0x562da.
All 8,764 original aggregate bytes and relocation identities remain registered
and contiguous; both remaining assembly bodies compare exactly against the
frozen unit.

Water animation retains its tick gate, sprite/phase validation, packed
three-byte records and six-phase width adjustment. Restore both weapons'
state timers, toggles, initialization, ammo selection and reload transitions.
The reload controls write frame.next, not frame.duration: the original fields
are 16 bytes into each 20-byte state record. Preserve both ordinary/scoped
rifle rendering, movement-dependent bobbing, reticles and state advancement.

Rifle firing retains its unsigned sector loops, original ceiling backups and
restoration around hitscan, wall/sprite/sector reporting, rest-area checks,
trophy registration, damage and notices. A short angle temporary preserves
the original word arithmetic and signed extension. RR player1.c hitawall
confirms the shared Build sine-table/hitscan ordering; Deer supplies the
weapon logic and its additional ceiling handling. Compile-time checks verify
0x623/44/40/3/20-byte player, sprite, sector, water and weapon-frame layouts.

Five routines retain 36 complete-instruction guards: 842 output bytes,
maximum 174, with two additional unchanged absolute external operands and
no duplicate folds. All 72 changed/duplicate preimage probes reject.
Two verified state tables contain 80 data bytes, excluded from instruction
coverage; both wrong-table probes reject. Credit 2,065 compiler bytes.
No new inline assembly; guarded output remains in the assembly upper bound.
Bounded volatile/coordinate variants did not improve the rifle renderer;
keep the smaller qualified ordinary-C form.

Full windowless DOSBox Staging acceptance verifies all 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and the complete original loader relocations. All 42 regressions pass.
Compiler process exited; gameplay smoke skipped.

Compiler lower bound: 131,893 / 514,044 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed
pinned objects: 74.342080%.
Standalone assembly upper bound: 31.341131%.
Verified inline remains 1,844 bytes; declared C data excluded:
2,105 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 41.6 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 23:51:42.497836 UTC /
129,828 compiler bytes / approximately 41.9 hours. Weekly usage: 86% consumed,
14% remaining, outside the requested pause range. Goal remains active.
Next: shotgun firing, then remaining pistol/bow/track routines.
Evidence: work/hunt-actions-probe/original.asm/.bin/.lst, per-routine .c/.pkl,
qualification.log, integrated-spans.pkl, *-remaining.bin,
negative-guard-probes.log, negative-data-probes.log, acceptance.log,
attribution.json and checkpoint.json.

## 2026-12-02T00:15:45.978071+00:00 C shotgun firing, pistol and bow

Restore seventeen remaining weapon routines:
- fire_hunt_shotgun: 0x5534c, 1412 bytes, 53 LE sites.
- set_pistol_state: 0x562e0, 229 bytes, 15 LE sites.
- fire_hunt_pistol: 0x563c8, 800 bytes, 27 LE sites.
- pistol_action_noop: 0x566e8, 7 bytes, 0 LE sites.
- initialize_pistol: 0x566f0, 38 bytes, 2 LE sites.
- get_pistol_ammo: 0x56718, 12 bytes, 1 LE sites.
- switch_pistol_ammo: 0x56724, 91 bytes, 5 LE sites.
- reload_pistol: 0x56780, 35 bytes, 2 LE sites.
- display_pistol: 0x567a4, 398 bytes, 33 LE sites.
- set_bow_state: 0x56940, 218 bytes, 16 LE sites.
- fire_hunt_bow: 0x56a1c, 148 bytes, 7 LE sites.
- bow_action_noop: 0x56ab0, 7 bytes, 0 LE sites.
- initialize_bow: 0x56ab8, 31 bytes, 2 LE sites.
- get_bow_ammo: 0x56ad8, 12 bytes, 1 LE sites.
- switch_bow_ammo: 0x56ae4, 88 bytes, 5 LE sites.
- reload_bow: 0x56b3c, 35 bytes, 2 LE sites.
- display_bow: 0x56b60, 398 bytes, 33 LE sites.

The C spans cover 3,959 original bytes / 204 LE sites. Twelve routines match
directly using Watcom 10.5 /4r /s /or /of+ /5r /otexan /zp1. Keep 34 layout
bytes separate. Remove the exhausted shotgun_fire.asm; the remaining
hunt_actions.asm starts at 0x56cee and preserves its final 1,746 bytes exactly.
All 5,739 combined original bytes and relocation identities remain contiguous
within their two former groups. The earlier restored routines between those
groups retain their original registration and addresses.

Shotgun firing preserves nine pellet paths, ammo-dependent horizontal and
vertical spread, per-pellet ceiling backup/restoration, hitscan, original
checks/notices, trophy registration and damage. Pistol firing preserves both
randomization branches, including the original 0x2000 bit mask in its second
vertical spread branch, and signed sector loops. Bow firing preserves its
state transition, player checks, sound and arrow dispatch. Keep the state
machines, ammo selection, reload paths, bobbing and rendering of both weapons.
Use the same shared Build hit-vector conventions checked in RR player1.c
at the preceding checkpoint; Deer instructions determine weapon differences.

Five routines retain 52 complete-instruction guards totaling 1,366 output
bytes, maximum 119, plus one 36-byte dispatch-data adjustment. There are no
operand copies/folds and no new inline assembly. Keep each shotgun table
fixup at its original site/class while its guarded raw addend targets the
corresponding original pellet-case entry. Validate the nine unique compiler
case targets, public entry offset 36, local-target OMF contracts, complete
instruction boundaries, and all linked original targets before integration.
The final image verifies all 204 new LE identities.

All 106 changed/duplicate guard probes and nine separate changed-case-target
probes reject (115 total). Dispatch attribution verifies the pinned executable
table and the exact old/new/mapping patch fields before excluding its 36 data
bytes from instruction and instruction-patch counts. Four wrong-table/changed-
patch attribution probes reject. Credit 2,557 compiler bytes. Combined-angle
and narrow-spread experiments did not improve total guarded bytes; retain the
smaller qualified baseline. Explicit equal-state return gives the bow state
machine a direct match; zeroing loaded count directly gives both ammo-switch
routines direct matches.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and complete original loader relocations. All 42 regressions pass. Compiler
process exited; gameplay smoke skipped.

Compiler lower bound: 134,450 / 514,008 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed
pinned objects: 73.842820%.
Standalone assembly upper bound: 29.996928%.
Verified inline remains 1,844 bytes; declared C data excluded:
2,141 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 41.1 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 00:03:10.248671 UTC /
131,893 compiler bytes / approximately 41.6 hours. Weekly usage: 87% consumed,
13% remaining, outside the requested pause range. Goal remains active.
Next: remaining weather and animal-track routines, then hunting-world logic.
Evidence: work/hunt-weapons-probe/original.bin, per-routine .c/.pkl files,
qualification.log, integrated-spans.pkl, *-remaining.bin,
negative-guard-probes.log, negative-data-probes.log, acceptance.log,
attribution.json and checkpoint.json.

## 2026-12-02T00:27:40.477294+00:00 C snow and animal-track maintenance

Restore all nine remaining hunting-action routines:
- valid_hunt_sector: 0x56cf0, 36 bytes, 1 LE sites.
- move_hunt_snow: 0x56d14, 401 bytes, 15 LE sites.
- update_hunt_weather: 0x56ea8, 12 bytes, 0 LE sites.
- age_deer_tracks: 0x56ec0, 47 bytes, 3 LE sites.
- oldest_deer_track: 0x56ef0, 110 bytes, 6 LE sites.
- leave_deer_track: 0x56f60, 480 bytes, 16 LE sites.
- age_boar_tracks: 0x57140, 47 bytes, 3 LE sites.
- oldest_boar_track: 0x57170, 110 bytes, 6 LE sites.
- leave_boar_track: 0x571e0, 480 bytes, 16 LE sites.

These C spans cover 1,723 bytes / 66 LE sites. Preserve the 23 original
alignment bytes and remove the exhausted hunt_actions.asm. Four routines
match directly with Watcom 10.5 /4r /s /or /of+ /5r /otexan /zp1. Five retain
19 complete-instruction guards totaling 340 output bytes, maximum 62, with no
operand copies/folds and no new inline instructions. All 38 changed/duplicate
preimage probes reject. Credit 1,383 compiler-generated bytes.

The snow status is 801: its original widened head-list read at 0x2175cc
selects the word at 0x2175ce. The first index-800 candidate failed LE-target
qualification; correct the index before integration. Explicit sector/position
locals and a separately materialized validation result reduce snow guard
output from 276 to 190 bytes. Preserve the original 768-unit descent, random
repositioning around the viewed player, sector search, -102400 reset height,
sector changes and notices. Do not introduce an extra helper call: the
separately compiled helper-context probe did not inline.

Track maintenance preserves statuses 802/804, short age counters, oldest-track
selection, capacity handling, original allocation/error paths, z-range and
floor-height checks, status/owner/orientation, sizes, and level-dependent tiles.
The pinned RR BUILD.H confirms the 44-byte Build sprite layout, its signed
short extra field and CLIPMASK0 value. Volatile destination-field writes keep
the original track initialization order, reducing each track-creation guard
from 80 to 42 bytes. Retain the smaller void aging loops; an explicit return
and a post-increment loop shape did not improve output.

The complete original hunting-action unit is now 45 C spans plus 95 layout
bytes. All 8,764 bytes and 467 LE identities remain contiguous and registered.
Its measured partition is 6,005 compiler bytes, 2,548 guarded instruction
bytes, 116 verified dispatch-data bytes and 95 alignment bytes.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and complete original loader relocations. All 42 regressions pass. Compiler
process exited; gameplay smoke skipped.

Compiler lower bound: 135,833 / 514,008 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed
pinned objects: 73.573758%.
Standalone assembly upper bound: 29.276852%.
Verified inline remains 1,844 bytes; declared C data excluded:
2,141 bytes.

Cumulative measured-rate projection from the actual 09:54:53 UTC /
1,993-byte baseline is approximately 41.1 hours remaining if sustained through
harder routines and pinned objects. Previous checkpoint: 00:15:45.978071 UTC /
134,450 compiler bytes / approximately 41.1 hours. Weekly usage: 88% consumed,
12% remaining, outside the requested pause range. Goal remains active.
Next: hunt_world.asm, including track initialization and hunting-world logic.
Evidence: work/hunt-tracks-probe/original.asm/.bin, per-routine .c/.pkl files,
qualification.log, integrated-spans.pkl, negative-guard-probes.log,
acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T00:41:30.370194+00:00 hunting-world setup and range timing

Restore twenty C routines from hunt_world.asm: track/drop initialization,
wind direction and upwind checks, deer/boar droppings, track/drop dispatch,
hunt clock, four timer acquisition helpers, automap reset/toggle, target
speed, range countdown/display/setup, target initialization and randomization.
The shared Build layouts and interfaces were checked against pinned NBlood
Redneck-Rampage-RE BUILD.H at 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353;
the hunting rules come from Deer's measured original instructions.

All 2,927 bytes and 156 LE sites qualify with Watcom 10.5 /4r /s /or
/of+ /5r /otexan /zp1. Fourteen routines match directly; six retain
33 unique complete-instruction guards totaling 705 output bytes, maximum
114. Credit 2,222 compiler bytes. No new inline assembly or operand folds.
One absolute counter operand is copied only from its identical retained
OMF identity; no relative calls are copied. All 66 changed/duplicate guard
preimage probes reject. Explicit long index locals avoid repeated sprite
address calculations; intrinsic abs and long wind-angle arithmetic reduce
guards. Wide-formal/pointer variants that changed original LE targets were
rejected. Alternate hunt-clock orderings were worse and were not retained.

Preserve unsigned timers, countdown state transitions and quote 145,
map bit fills, level-specific droppings and target sizes/status 808.
The upwind comparison uses the original unwrapped absolute angle difference.
Boar droppings retain the original level read/comparison despite constant
983 tile selection. The insertion call's second argument is not explicitly
set at this site; the compiled call context and original bytes are verified.

Replace the old monolithic unit with these C spans, 27 separate layout
bytes, and three byte-verified residual assembly units: draw_hunt_map
(1,146 bytes), move_range_targets (378), hunt_projectiles (1,730).
All 6,208 original bytes and relocation identities remain registered.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes and
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including complete original loader relocations. All 42 regression tests pass;
compiler process exited and gameplay smoke was skipped.

Compiler lower bound: 138,055 / 514,008 code-bearing bytes.
Whole assembly upper bound, including inline, guards and unattributed pinned
objects: 73.141469%.
Standalone assembly upper bound: 28.119940%.
Verified inline remains 1,844 bytes; declared C data excluded: 2,141 bytes.
Cumulative rate from the actual 09:54:53 UTC / 1,993-byte baseline projects
approximately 40.8 hours remaining if sustained through harder routines and
pinned objects. Previous checkpoint: 00:27:40.477294 UTC / 135,833 compiler
bytes / 41.1 hours. Weekly usage is 89% consumed, 11% remaining, outside the
requested pause range. The overall goal remains active.
Next: hunting-map rendering, moving range targets and projectile routines.
Evidence: work/hunt-world-probe/original.asm/.bin/.lst, baseline-spans.pkl,
per-routine .c/.pkl, qualification-final.log, integrated-spans.pkl,
negative-guard-probes.log, acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T00:47:30.369670+00:00 range-target movement, arrows and score

Restore move_range_targets (376), move_hunt_arrows (319), spawn_hunt_arrow
(351), add_range_score (44), draw_range_score (420) in C. The 1,510 bytes
and 34 LE sites qualify with Watcom 10.5 /4r /s /or /of+ /5r /otexan /zp1.
Score display matches directly. The other four use 27 complete-instruction
guards / 458 output bytes, maximum 57, preserving register allocation,
stack layout, store scheduling, arithmetic encodings and branch distances.
All 54 changed/duplicate preimage probes reject. No copies, folds or new
inline instructions. Credit 1,052 compiler bytes.

Preserve target status 808 and arrow status 809, signed next-list indices,
position/sector rollback, collision masks, target reversal and randomization,
arrow validation/deletion, bow-ammo trophy recording and target-hit callbacks.
The widened target velocity read at offset 0x1e refers to xvel at 0x20;
its direction check reads yvel at 0x22. The sine operand at 0x1be166 refers
to sintable[1536]. Preserve the two separate cstat high-byte updates around
extra reset. Arrow spawning retains the allocation/pointer diagnostics,
angle offset, sine velocities, horizon-derived z velocity and cstat bits.
Unsigned score wraps to zero above 99,999 and flashes for 128 ticks; the
five digits retain original fixed-point coordinates, scale and flags.

Nonvolatile arrow stores reduce its guards to 167 bytes. Stepwise score
addition reduces its guards from 39 to 32; volatile score globals and
volatile target stores were worse and rejected. The initial arrow notice
binding to 0x59304 failed relative-call balancing and was corrected to the
original 0x5a250 before integration. Shared sprite/layout and engine-call
interfaces remain those already checked against pinned NBlood sources;
the hunting behavior is restored from Deer instructions.

The two prior assembly units retain all 2,108 bytes and LE identities:
1,510 C bytes, four separate alignment bytes, and 594 bytes of residual
hunt_projectiles.asm containing the hit-target routine and dispatch table.
The separate hunting-map unit remains assembly for the next batch.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and all original loader relocations. All 42 regressions pass; compiler
process exited and gameplay smoke was skipped.

Compiler lower bound: 139,107 / 514,008 code-bearing bytes.
Whole assembly upper bound, including inline, guards and unattributed pinned
objects: 72.936803%.
Standalone assembly upper bound: 27.572203%.
Verified inline remains 1,844 bytes; declared C data excluded: 2,141 bytes.
Cumulative measured rate from the actual 09:54:53 UTC / 1,993-byte baseline
projects approximately 40.7 hours remaining if sustained through harder
routines and pinned objects. Previous checkpoint: 00:41:30.370194 UTC /
138,055 compiler bytes / 40.8 hours. Goal remains active.
Next: hunting-map drawing and the remaining hit-target dispatch routine.
Evidence: work/hunt-projectiles-probe/*-original.asm/.bin/.lst, per-routine
.c/.pkl, qualification-final.log, integrated-spans.pkl,
negative-guard-probes.log, acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T00:57:13.876935+00:00 hunting-map drawing and target-hit dispatch

Restore draw_hunt_map at 0x57b38 (1,131 bytes / 30 LE sites) and
hit_range_target at 0x58540 (587 bytes including two 20-byte dispatch
tables / 38 LE sites). Watcom 10.5 /4r /s /or /of+ /5r /otexan /zp1
qualifies all 1,718 bytes and 68 LE identities. Preserve 22 alignment bytes
as separate spans; remove exhausted draw_hunt_map.asm and hunt_projectiles.asm.

The map algorithm adapts the previously restored NBlood menus3.c/PRAGMAS.H
overhead-map flow, retaining attribution and GPL notice. Deer draws only
eligible visible single-sided walls in color 74, four animal icon mappings,
and a viewed-player marker, using its measured window dimensions and fixed
origin. The original map-enabled gate, wall endpoint cache, tile-size
checks, sine/aspect transforms, icon scales/angles/flags and clip bounds
remain. Keep the zero-origin locals materialized for icon/player reads;
wall coordinates already have zero origin. This reduces guarded bytes
from 902 to 623, maximum 106. A pointer-loop variant changes LE identities
and is rejected. Two mulscale16 and eight dmulscale16 kernels retain 156
verified inline bytes. Credit 352 compiler-generated map bytes.

Target-hit logic is restored from Deer instructions: ignore finished ranges,
handle tile1076 separately, accept status808/tiles7110..7112, register kill
information, add velocity and sector bonuses, apply weapon modifiers, set
cstat/extra, sound/randomization, update range totals and the score display.
The player's measured range-weapon field is at offset 0x61f. Preserve
unsigned counter accesses and separate cstat high-byte stores to prevent
cross-path merging. These reduce the qualified body guards from 487 to
149 instruction bytes, maximum 47. Three absolute operands are copied only
from identical retained OMF identities; no folds or relative-call copies.
A seven-byte signed-short absolute-value kernel preserves -32768 correctly.
The ordinary-C volatile-read alternative requires 233 instruction guard
bytes and was rejected as retaining more assembly overall. Credit 391
compiler-generated target-hit bytes.

The ten table operands are checked independently against pinned targets.
The first guarded transformation adjusts only the 40 bytes of dispatch
data; attribution checks its exact old/new bytes and operand map before
excluding it from instruction/patch counts. All 50 changed/duplicate guard
preimage probes reject. All ten changed dispatch-target probes reject;
three table-guard mutations and four inline-body/call mutations also reject.
Inline attribution verifies quoted bodies, source call counts and machine
kernel counts. No new runtime tests or gameplay smoke were added.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and complete loader relocations. All 42 regression tests pass; compiler
process exited and gameplay smoke was skipped.

Compiler lower bound: 139,850 / 513,968 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 72.790135%.
Standalone assembly upper bound: 27.170183%.
Verified inline: 2,007 bytes; declared C data excluded:
2,181 bytes. This batch adds 743 compiler bytes.

Cumulative rate from the actual 09:54:53 UTC / 1,993-byte baseline projects
approximately 40.8 hours remaining if sustained through harder routines and
pinned objects. Previous checkpoint: 00:47:30.369670 UTC / 139,107 compiler
bytes / 40.7 hours. The overall goal remains active.
Next: hunt_status.asm, including kill information, status rendering and messages.
Evidence: work/hunt-map-hit-probe/*-original.asm/.bin/.lst, per-routine
.c/.pkl, qualification-final.log, integrated-spans.pkl,
negative-guard-probes.log, negative-attribution-data-probes.log,
acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T01:06:43.516901+00:00 hunt statistics and speech feedback

Restore thirteen C routines: register_kill_info (273), draw_kill_info (554),
draw_decoy_count (152), redraw_hunt_status (17), flag_hunt_status (13),
reset_hunt_status (50), is_upwind_of_sprite (154), get_decoy_count (12),
reset_hunt_decoys (31), initialize_hunt_feedback (57), phrase_hunt_feedback
(112), flag_hunt_feedback (146), update_hunt_feedback (548).
All 2,119 bytes and 104 LE sites qualify with Watcom 10.5 /4r /s /or
/of+ /5r /otexan /zp1. Eight routines match directly; five retain nineteen
complete-instruction guards / 475 output bytes, maximum 67. One identical
absolute operand copy, no folds or new inline assembly. All 38 changed and
duplicate guard-preimage probes reject. Credit 1,644 compiler bytes.

Preserve all kill-tile/icon mappings, validation and redundant icon reads,
weight/distance digits and level gate, decoy count/spacing/weapon selection,
status-bit operations and reset state, unwrapped wind-angle threshold 512,
feedback flags/mode/clocks, random-sound thresholds, game-mode gate, event
priority and signed elapsed-time tests. The measured player game-mode byte
is at offset 0x53c. Shared Build layouts/interfaces remain those checked
against the pinned NBlood reference; the hunting behavior comes from Deer.

The drawing routine must use an ordinary short kill-icon declaration:
volatile forces a word LE target at 0xab10, whereas its original promoted
read uses 0xab0e plus SAR16. Correcting only that declaration makes all 554
bytes compile exactly. Registration retains volatile icon reads because
its original input/output reads are otherwise unused. A separate flag
local, aggregate decoy display locals, volatile status globals and an
explicit reset return did not improve the accepted candidates.

The feedback update initially merged original calls and failed relative
call balancing. Use distinct C declarations for the original separate
call sites, all bound to the same verified helper at 0x59fbc. Retain one
shared declaration for the original common call path; nine source calls
compile into the original seven machine calls. This preserves exact call
identity and placement without copying/folding relative calls.

Split remaining source into hunt_status_render (792 bytes), hunt_bait_world
(1,882), hunt_decoy_effects (1,041), hunt_cdrom (1,166), plus 24 separate
layout bytes. NASM independently reproduces every residual byte. All 7,024
bytes and 320 original LE identities remain contiguous and registered.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and complete original loader relocations. All 42 regression tests pass;
compiler process exited and gameplay smoke was skipped.

Compiler lower bound: 141,494 / 513,968 code-bearing bytes.
Whole assembly upper bound, including inline, guards and unattributed pinned
objects: 72.470271%.
Standalone assembly upper bound: 26.314035%.
Verified inline remains 2,007 bytes; declared C data excluded: 2,181 bytes.
Cumulative rate from the actual 09:54:53 UTC / 1,993-byte baseline projects
approximately 40.6 hours remaining if sustained through harder routines and
pinned objects. Previous checkpoint: 00:57:13.876935 UTC / 139,850 compiler
bytes / 40.8 hours. Weekly usage: 90% consumed, 10% remaining; pause condition
is strictly above 90% or below 2%. The overall goal remains active.
Next: remaining status rendering, bait/decoy handling and CD/DPMI helpers.
Evidence: work/hunt-status-probe/original.asm/.bin/.lst, per-routine .c/.pkl,
qualification.log, integrated-spans.pkl, negative-guard-probes.log,
acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T01:15:49.368257+00:00 status rendering, bait lifecycle and mirror setup

Restore seven C spans: draw_hunt_ammo (171 bytes including 20 dispatch-data
bytes), render_hunt_status (620), aim_at_nearest_bait (585), update_hunt_baits
(645), throw_hunt_bait (641), pickup_hunt_bait (169), initialize_hunt_mirrors
(159). All 2,990 bytes and 141 LE sites qualify with Watcom 10.5 /4r /s /or
/of+ /5r /otexan /zp1. Ammo and pickup match directly. Five routines retain
52 complete-instruction guards / 1,147 output bytes, maximum 86. No operand
copies/folds. All 104 changed/duplicate guard preimages reject.
Credit 1,787 compiler bytes after conservative inline/data attribution.

The status bar preserves its menu/game-mode gate, angle-change redraw test,
wind jitter, frame/slot state, level-specific backgrounds/overlays, wind and
player compasses, range clock, ammo/decoy/score displays and final flag clear.
Materializing the signed-short wind local and masking its high byte reduce
guards from 469 to 362. The five ammo dispatch targets, including the shared
rifle case, compile directly and are checked independently before excluding
20 bytes of table data. All five changed table-target probes reject.

Bait selection preserves status811, positive extra, the original wind call
and random test for tile7072, all three distance paths, nearest-bound 76800
and final angle/random fallback. Staged distance addition and initialization
ordering reduce guards from 375 to 273. Six six-byte absolute-value kernels
remain counted as inline assembly; quoted bodies, source calls and exact
machine sequences are checked. Changed-body and changed-call probes reject.

Bait update preserves status811/810 lists, invalid-sector diagnostics and
deletion, the original subsequent decay check through the retained sprite
pointer, water-sector hitag2003, zvel-indexed 32-entry bob table, scent decay,
movement/z-range landing, status811/extra9600, sound selection and vertical
velocity high-byte gravity. The widened 0x2175e0 head read selects short
0x2175e2, status811; 0x2175de selects status810. Throwing preserves cooldown,
empty-count quote, signed weapon gate, sector/allocation/pointer checks,
sine-derived placement/velocity, scent/decoy fields and common initialization,
quote/sound, count/redraw/clock. Pickup retains its original status/tile gate.

Mirror setup preserves tile7059 dimensions, sector.extra=256, floor-tile
sector list, identity remap, count/sector state and palette lookup arguments.
The pinned NBlood premap.c mirror loop was compared with Deer: it registers
wall mirrors; Deer uses floor-tile sectors. Shared layouts/interfaces remain
from the pinned reference, while Deer's measured rules stay authoritative.
The reordered sector/count locals reduce this helper's guards to 124 bytes.

Replace the exhausted status/bait units and split the old decoy-effects unit.
All 3,715 original bytes and 171 LE sites remain registered across C, twenty
separate alignment bytes and render_hunt_mirrors.asm (705 bytes), independently
reassembled against the frozen original. The CD/DPMI unit remains separate.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and complete original loader relocations. All 42 tests pass; compiler exited
and gameplay smoke was skipped.

Compiler lower bound: 143,281 / 513,948 code-bearing bytes.
Whole assembly upper bound, including inline, guards and unattributed pinned
objects: 72.121499%.
Standalone assembly upper bound: 25.375645%.
Verified inline: 2,043 bytes; declared C data excluded:
2,201 bytes.
Cumulative rate from the actual 09:54:53 UTC / 1,993-byte baseline projects
approximately 40.3 hours remaining if sustained through harder routines and
pinned objects. Previous checkpoint: 01:06:43.516901 UTC / 141,494 compiler
bytes / 40.6 hours. The overall goal remains active.
Next: mirror rendering and the remaining CD/DPMI helpers.
Evidence: work/hunt-bait-probe/*-original.asm/.bin/.lst, per-routine .c/.pkl,
qualification-final.log, integrated-spans.pkl, negative-guard-probes.log,
negative-data-inline-probes.log, acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T15:50:19.657589+00:00 mirror rendering and remaining CD helpers

Restore all instruction bodies in render_hunt_mirrors.asm and hunt_cdrom.asm
as twelve C spans: mirror rendering, error callback, callback installation,
real-mode interrupt, DOS allocation/free, CD detection/drive probing and
enumeration, file search, game-CD prompt and instrumented file dispatch.
All 1,821 bytes and 75 LE sites qualify; preserve the remaining 50 alignment
bytes as separate spans. Nine functions compile directly. Three use nineteen
complete-instruction guards / 561 output bytes, maximum 117. No operand
copies/folds. All 38 changed/duplicate preimage probes reject.
Credit 1,220 compiler bytes after conservative inline attribution.

Use Watcom 10.5 /4r /s /or /of+ /5r /otexan /zp1 except the error callback,
which omits /of+ and declares game_exit as aborting. Its frame-free notice
and tail jump compile exactly, all 20 bytes. The callback's original code
object offset 0x4a2f0 denotes logical address 0x5a2f0; the initial wrong
binding to logical 0x4a2f0 fails identity balancing and is rejected.

CD register layouts and helper idioms adapt the existing attributed NBlood
Redneck-Rampage-RE dpmi.c restoration; retain source and GPL notice. The
CD path preserves its own allocation formula (size+16)/16, AX segment,
DS-based far-pointer return, global state and selector read, plus its
original EDX selector for freeing. No generic-DPMI behavior is substituted.
Real-mode request size/offsets remain 50 bytes. MSCDEX drive numbers occupy
ECX and version information comes from EBX. Field-by-field inspection fixed
initial ECX/EDX and EAX/EBX hypotheses before production integration.

Accurate call contracts remove unnecessary ECX/GS saves: int386 preserves
ECX; segment read preserves EDX; the segment-selection declaration contains
no hand-written instructions. This makes DOS allocation/free direct matches
and leaves only a 13-byte segment-store encoding guard in cd_real_interrupt.
Restore the full callback-install clobber set and the check_game_cd return
clobber set. Reordering initial request stores and comparing the version as
an unsigned byte makes detect_cdrom match directly. Drive probe/enumeration,
file search and game-CD prompting also match exactly. File dispatch retains
Pascal argument order, validation/context hooks and the original return/stack
contract with 34 guarded bytes, maximum 14.

Mirror rendering preserves the gotpic gate, reverse nearest-sector search,
mirrored floor-plane draw, sprite/mask calls, horizon scaling, opposite-row
palette mapping, animated horizontal distortion, inclusive pixel bounds,
and gotpic clear. The pinned NBlood game3.c mirror flow confirms shared Build
interfaces, but Deer's floor/palette transformation comes from its executable.
Explicit shade/frame pointer reads and initialization order remove an operand
copy and bound guards to 117 bytes; 514 instruction bytes remain guarded.
Six absolute-value kernels and one signed scale kernel total 40 verified
inline bytes. Quoted bodies, source calls and machine counts match; all four
changed-body/call attribution probes reject.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and all original loader relocations. All 42 regression tests pass; compiler
process exited and gameplay smoke was skipped. The branch was pulled with
--ff-only and was already current before integration.

Compiler lower bound: 144,501 / 513,948 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 71.884121%.
Standalone assembly upper bound: 24.740238%.
Verified inline: 2,083 bytes; declared C data excluded:
2,201 bytes.

Previous checkpoint: 2026-12-02T01:15:49.368257 UTC / 143,281 compiler bytes /
40.3 hours projected. Preserve that measured baseline/rate, excluding the
requested pause: goal active time at acceptance is 56,365 seconds, with the
09:54:53 UTC / 1,993-byte baseline at active second 134. The resulting
56,231 active seconds project about 40.5 active hours remaining if the
rate continues through harder routines and pinned objects. The paused wall
interval is approximately 14.3 hours and is excluded. Updated requested
pause range is below 1% or above 95% weekly usage; last observed usage was
21%, outside that range. Goal remains active.
Next: remaining runtime, handle dispatch and MemCheck support assembly.
Evidence: work/hunt-mirror-cd-probe/*-original.asm/.bin/.lst, per-routine
.c/.pkl, qualification-final.log, integrated-spans.pkl,
negative-guard-probes.log, negative-inline-probes.log, acceptance.log,
attribution.json and checkpoint.json.


## 2026-12-02T16:11:25.637447+00:00 runtime handle store

Restore sixteen runtime tree/handle routines in C: create/destroy, first/last,
next/previous, mark/open/close, insert/update/position/step, record allocation
and release, and the one-byte empty entry. These are private tree-store
internals; the pinned NBlood game sources do not supply their implementation.
Original Deer instructions and call contracts are the source of truth.

| Routine | Address | Bytes | Guards | Guard bytes |
| --- | --- | ---: | ---: | ---: |
| create_handle_store | 0x89dd5 | 110 | 2 | 41 |
| destroy_handle_store | 0x89e43 | 37 | 0 | 0 |
| next_handle_entry | 0x89e68 | 278 | 5 | 199 |
| previous_handle_entry | 0x89f7e | 255 | 7 | 208 |
| first_handle_entry | 0x8a07d | 132 | 4 | 97 |
| last_handle_entry | 0x8a101 | 155 | 4 | 130 |
| mark_handle_store | 0x8613f | 14 | 0 | 0 |
| open_handle_store | 0x8614d | 63 | 1 | 15 |
| close_handle_store | 0x8618c | 19 | 0 | 0 |
| insert_handle_entry | 0x8619f | 113 | 2 | 27 |
| update_handle_record | 0x86a67 | 67 | 3 | 44 |
| position_handle_store | 0x86aaa | 31 | 0 | 0 |
| step_handle_store | 0x86ac9 | 64 | 1 | 18 |
| configure_handle_records | 0x8a3d1 | 106 | 3 | 39 |
| release_handle_records | 0x8a43b | 79 | 1 | 21 |
| handle_noop | 0x86b09 | 1 | 0 | 0 |

The 1,524 restored bytes retain 43 LE sites. Five routines match directly;
eleven retain 33 complete-instruction guards totaling 839 bytes, maximum 82.
Credit 685 compiler bytes and no new inline assembly. Seven guards fold
repeated references; one copies a preserved reference. All 66 changed or
duplicated preimage probes reject. A wrong context-restore target also fails
identity balancing. Counts include every guarded output byte as assembly.

Watcom 10.5 uses /4r /s /or and /zp1. Most functions use /of+; the one-byte
empty entry omits it. Size profiles add /os. first_handle_entry,
step_handle_store and configure_handle_records use /5r /otexan. Next,
previous and insertion keep the base optimization profile. Per-function
options are recorded in C_COMPILE_OPTIONS.

Preserve packed 300-byte stores, 252-byte nodes and six-byte paths, the
original comparison callback ABI, and active_handle at DATA offset 0x14d44.
The 0x8a19c/0x8a1d1 helpers save/restore execution context; the restore call
is nonreturning. Do not misclassify them as file operations. The last-entry
negative-slot gate applies once before descent. Indirect calls do not become
relative relocation identities; only the known context-restoration jump is
accepted as a call-equivalent transfer in the qualification probe.

The three original units total 6,016 bytes. The CODE inventory now retains
library_handle_mutations (0x86210, 2,135 bytes), library_handle_search
(0x8a22e, 419), and library_handle_storage (0x8a48a, 1,938). Their 4,492 bytes
reassemble exactly. Keep shared epilogue labels bound to original addresses,
including references into restored C spans. library_handle_setup is exhausted.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including all LE loader/fixup bytes. All 42 regression tests pass. Compiler
process exited; gameplay smoke skipped.

Compiler lower bound: 145,186 / 513,948 code-bearing bytes.
Whole assembly upper bound including guards, inline and unattributed pinned
objects: 71.750839%.
Standalone assembly upper bound: 24.383473%.
Verified inline: 2,083 bytes; declared C data excluded: 2,201 bytes.

Previous measured checkpoint: 144,501 compiler bytes at active second 56,365,
with about 40.5 active hours remaining. This acceptance checkpoint uses active
second 57,603, baseline second 134 / 1,993 compiler bytes. Excluding the previous
pause, the cumulative measured rate projects about 41.1 active hours remaining.
Harder remaining support routines and pinned objects make this approximate.
Weekly usage is 23%, outside the requested below 1% or above 95% pause range.
Next: remaining tree mutation/search/storage and MemCheck support.
Evidence: work/handle-runtime-probe/*-original.asm/.bin/.lst, per-routine
.c/.pkl, options.pkl, qualification-final.log, integrated-spans.pkl,
negative-guard-probes.log, negative-context-target.log, acceptance.log,
attribution.json and checkpoint.json.


## 2026-12-02T16:22:19.138895+00:00 runtime handle search and storage

Restore seventeen C entries covering 2,356 bytes and 47 LE sites: tree search,
record store/load/replace and location, record-block allocation/release,
record release, node-word insertion/removal, node configuration/release,
node allocation/release, node-block allocation/release, and node lookup.

| Routine | Address | Bytes | Guards | Guard bytes |
| --- | --- | ---: | ---: | ---: |
| find_handle_entry | 0x8a22e | 419 | 2 | 395 |
| store_handle_record | 0x8a48a | 195 | 2 | 111 |
| allocate_handle_record_block | 0x8a54d | 276 | 7 | 219 |
| release_handle_record | 0x8a661 | 87 | 4 | 58 |
| release_handle_record_block | 0x8a6b8 | 237 | 4 | 185 |
| load_handle_record | 0x8a7a5 | 53 | 1 | 18 |
| replace_handle_record | 0x8a7da | 57 | 2 | 27 |
| locate_handle_record | 0x8a813 | 99 | 1 | 7 |
| insert_handle_words | 0x8a876 | 123 | 3 | 80 |
| remove_handle_words | 0x8a8f1 | 71 | 2 | 60 |
| configure_handle_nodes | 0x8a938 | 130 | 3 | 70 |
| release_handle_nodes | 0x8a9ba | 59 | 2 | 30 |
| allocate_handle_node | 0x8a9f5 | 85 | 2 | 26 |
| release_handle_node | 0x8aa4a | 87 | 3 | 39 |
| release_handle_node_block | 0x8aaa1 | 157 | 5 | 109 |
| fetch_handle_node | 0x8ab3e | 52 | 2 | 30 |
| allocate_handle_node_block | 0x8ab72 | 169 | 3 | 97 |

Credit 795 compiler-generated bytes. All seventeen routines retain guards:
48 complete-instruction guards total 1,561 bytes, maximum 272 in tree search.
Eleven guards fold repeated references; none copy operands. All 96 changed
and duplicate preimage probes reject. Both wrong shared-error-target probes
reject. No new inline assembly. Large search and allocation guards remain
explicitly counted as assembly; their C drafts preserve the original flow
for further compiler work.

Watcom 10.5 uses /4r /s /or /of+ /zp1 with per-function /os or /5r /otexan
profiles recorded in C_COMPILE_OPTIONS. Test the size, speed and base profiles
and select the lowest qualified guard footprint. Widening all search locals
to int and explicitly casting comparisons increased compiler code and guards;
revert that draft. Caching a store pointer in node lookup also made guards
larger and was reverted. Do not transfer a qualification to a changed object.

Preserve 2,048-byte record/node blocks, 252-byte nodes, two-byte free offsets,
sorted cyclic record-block links, cyclic node-block links, eight nodes per
block, root identifier 64, next identifiers starting at 320 and stepping by
256, and reserved-block fallback flags 0x400/0x800. Keep node ownership at
byte 240 and free links at byte 8. The record-size divisor is 2024; it is
not the whole 2,048-byte block. Preserve the tree search's midpoint probe,
subsequent directional scan, negative child slot, leaf predecessor state,
callback result, and current node/path updates.

Shared nonreturning allocation-error tails remain at 0x8a3f9 (context pointer)
and 0x8a98e (store pointer). Their distinct ABI is declared directly. The
qualification probe recognizes only these known unconditional tail jumps and
the known context restore transfer. Speed/base node-block variants use a
conditional transfer to the shared error tail; they are rejected by the
bounded probe rather than weakening target matching. The selected size
profile qualifies. Both deliberately shifted error targets reject.

The pinned NBlood reference remains revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. A focused search confirms no matching
private MemCheck/pool implementation; the 2024 hits in actors4.c are unrelated
tile numbers. Use Deer's frozen instructions and the existing Watcom ABI.

Exhaust library_handle_search.asm and library_handle_storage.asm. The CODE
inventory preserves all 2,357 original bytes across these C entries and one
zero alignment byte in allocate_handle_node_block_layout.asm. Original shared
return addresses remain reachable in guarded output. The remaining handle
mutation unit is 2,135 bytes at 0x86210.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and all loader/fixup bytes. All 42 regression tests pass. The compiler exited
before acceptance; the acceptance compiler also exited. Gameplay smoke was
skipped. git pull --ff-only was already current before integration.

Compiler lower bound: 145,981 / 513,948 code-bearing bytes.
Whole assembly upper bound including guards, inline and unattributed pinned
objects: 71.596154%.
Standalone assembly upper bound: 23.969417%.
Verified inline remains 2,083 bytes; declared C data excluded: 2,201 bytes.

Previous checkpoint: 145,186 compiler bytes at active second 57,603,
projecting about 41.1 active hours. Current acceptance uses active second
58,305, with the 1,993-byte baseline at active second 134. The cumulative
measured rate projects about 41.3 active hours remaining, excluding the
requested pause. Harder support routines and pinned objects make this an
estimate. Weekly usage is 23%, outside the below 1% or above 95% pause range.
Next: remaining tree mutation and MemCheck support assembly.
Evidence: work/handle-storage-probe/*-original.asm/.bin/.lst/.dis, per-routine
.c/.pkl, profiles.log, options.pkl, qualification-final.log,
integrated-spans.pkl, negative-guard-probes.log, negative-context-targets.log,
acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T16:31:21.027140+00:00 runtime handle tree mutations

Restore all nine entries from library_handle_mutations.asm in C, preserving
2,135 original bytes and 42 LE identities. The entry deletion wrapper matches
directly; eight functions retain complete-instruction guards.

| Routine | Address | Bytes | Guards | Guard bytes |
| --- | --- | ---: | ---: | ---: |
| insert_handle_node | 0x86210 | 215 | 6 | 159 |
| grow_handle_root | 0x862e7 | 157 | 3 | 109 |
| shift_handle_path | 0x86384 | 67 | 2 | 48 |
| split_handle_node | 0x863c7 | 358 | 11 | 214 |
| erase_handle_entry | 0x8652d | 96 | 0 | 0 |
| erase_handle_node | 0x8658d | 962 | 21 | 859 |
| merge_handle_nodes | 0x8694f | 64 | 1 | 33 |
| shrink_handle_root | 0x8698f | 91 | 3 | 55 |
| lookup_handle_entry | 0x869ea | 125 | 1 | 13 |

Credit 645 compiler-generated bytes. All 48 guards account for 1,490 bytes,
maximum 145 in erase_handle_node; three fold repeated references and none copy
operands. All 96 altered/duplicate preimage probes reject. Deliberately shifted
context-restore and node-word-removal targets also reject. No new inline.
The 859 guarded deletion bytes and all other guard output remain counted as
assembly, despite the corresponding C algorithm being present.

Watcom 10.5 uses /4r /s /or /of+ /zp1. insert_handle_node selects /4r /otexan;
erase_handle_node selects /5r /otexan; the rest select /os. A bounded comparison
also tested /5r /os and base optimization. Explicit source/destination path
pointers and int counters with short index casts reduce shift_handle_path
from 60 to 48 guarded bytes; save the exact candidate before final recompilation.

Preserve insertion flags76 bit 2 and reserved-node flag 0x800, three-word
internal/two-word leaf entries, the 54-word split threshold, 24/30 split points,
propagated separator key/value/child, and the path ID/slot changes when a
record moves to the new node. Root growth increments max_depth and reports
error 5 when its signed extension, compared unsigned, reaches 7; root data
copies remain 228 bytes. Keep the original status and generation updates.

Deletion first substitutes a successor for an internal record, then removes
its leaf entry. Rebalance uses the original 30-word low-water threshold,
right-sibling preference, left-sibling fallback, separator insertion, and
54+width merge capacity. If redistribution cannot improve the deficient
node, preserve the original early exit and path state. Right borrowing and
left borrowing update different child links and parent slots. After a merge,
propagate removal to the parent; preserve the left-merge slot restoration.
Root contraction copies 228 bytes, reduces depth, and releases its child.
The external erase/find wrappers retain optional record-copy flags, next vs
previous fallback, original return codes, and final key/state updates.

These private runtime tree algorithms have no corresponding implementation
in the pinned NBlood game source used by the surrounding restoration. Use
Deer's frozen instructions and the previously qualified pool/callback ABI.
The CODE inventory exhausts library_handle_mutations.asm with contiguous C
spans, preserving the cross-function shared return addresses inside guarded
output. Tree mutation/search/storage standalone instruction units are now
expressed in C, with their guards still included in assembly coverage.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including all original loader/relocation bytes. All 42 regression tests pass.
Previous compiler exited before acceptance and acceptance compiler exited;
gameplay smoke was skipped.

Compiler lower bound: 146,626 / 513,948 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 71.470655%.
Standalone assembly upper bound: 23.633485%.
Verified inline remains 2,083 bytes; declared C data excluded: 2,201 bytes.

Previous checkpoint: 145,981 compiler bytes at active second 58,305,
projecting about 41.3 active hours. Current acceptance uses active second
58,844; baseline remains 1,993 compiler bytes at active second 134. The
cumulative measured rate projects about 41.4 active hours remaining,
excluding the requested pause. Harder remaining MemCheck routines and pinned
objects make this approximate. Weekly usage remains 23%, outside the requested
below 1% or above 95% pause range.
Next: remaining MemCheck support and runtime shutdown assembly.
Evidence: work/handle-mutation-probe/*-original.asm/.bin/.lst/.dis, per-routine
.c/.pkl, profile logs, options.pkl, shift-refine.log, qualification-final.log,
integrated-spans.pkl, negative-guard-probes.log, negative-targets.log,
acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T16:46:14.278674+00:00 MemCheck settings and logging

Restore ten C entries covering 2,131 bytes and 160 LE identities: the empty
zero-result entry, two-space prefix writer, log open/close, settings reporter,
variadic print, plain write, flush, autoflush toggle, and end-of-run summary.

| Routine | Address | Bytes | Guards | Guard bytes |
| --- | --- | ---: | ---: | ---: |
| mc_log_noop | 0x81735 | 3 | 0 | 0 |
| mc_log_indent | 0x81738 | 32 | 1 | 26 |
| mc_log_open | 0x81767 | 42 | 2 | 33 |
| mc_log_settings | 0x81791 | 1462 | 9 | 274 |
| mc_log_close | 0x81d47 | 44 | 1 | 27 |
| mc_log_printf | 0x81d73 | 146 | 4 | 56 |
| mc_log_write | 0x81e05 | 83 | 1 | 17 |
| mc_log_flush | 0x81e58 | 36 | 2 | 30 |
| mc_log_autoflush | 0x81e7c | 41 | 0 | 0 |
| mc_log_summary | 0x81ea5 | 242 | 5 | 124 |

Credit 1,544 compiler-generated bytes. Zero-result and autoflush entries
match directly. Eight functions retain 25 complete-instruction guards totaling
587 bytes, maximum 91. No reference folds, operand copies, or new inline.
All 50 changed/duplicate preimage probes reject. Wrong flush-call and settings
format-string targets also reject after the final semantic correction.

The 1,462-byte settings reporter now credits 1,188 compiler bytes. Preserve
initialization and fallback stream, timestamp and compiler details, command
arguments, null-pointer extents, stack/profile settings, pointer-validation
options, environment/rocket mode, fill settings, exception-vector iteration,
banner/separators and optional flush. Keep the 7-byte exception-vector stride,
255 sentinel, byte/word promotions and original format-string bindings.
The summary preserves four stack queries, two error-bit reads, the original
index-to-mask calculation, error-name loop and its terminating message.

Audit the formatter's right-to-left argument pushes independently of the
byte guards. The original 0x878f format takes Search Heap first (DATA 0xd430),
Permit Code Writes second (DATA 0x14860). Initial descriptive global names
were bound in reverse; correct them before final acceptance. This semantic
correction also removes 49 guarded bytes, reducing the settings guard total
from 323 to 274. Broad relocation-preserving guards cannot alone establish
that a draft's named options have the correct meaning.

Use Watcom 10.5 /4r /s /or /zp1. Most entries add /of+ /os; the zero-result
entry omits /of+ to yield its exact three bytes. Log open uses /of+ without
/os. Size/base/speed and /5r /os variants are bounded and recorded. Replacing
flag-mask expressions with byte bitfields produced identical output and was
reverted. Preserve Pascal uppercase linkage and callee stack cleanup with
#pragma aux (__pascal), rather than a bare aux declaration that resets the
calling convention. Variadic print retains the stack argument cursor passed
by address to the formatter and its cleanup store. Autoflush returns the
previous bit value in AL and cleans its four-byte argument slot.

Retain the 15-byte mc_log_detail.asm entry at 0x81758, with its one LE site.
It jumps into the two-space writer's frame at 0x81745. An ordinary independent
C body adds two calls absent from that span and fails identity balancing;
keep the original shared-frame entry in assembly. The CODE inventory retains
all 2,146 original bytes and 161 LE identities across ten C entries and that
residual. Flush's original tail transfer to 0x5aedd is the specifically bound
normal-returning helper, not a nonreturning context jump.

The pinned NBlood game reference does not provide this private MemCheck
logger. Original instructions, strings and existing Watcom runtime contracts
remain authoritative. Runtime shutdown was inspected and remains separate;
its selector/interrupt and register-frame machinery needs its own restoration.

Final windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and all original loader/relocation bytes. All 42 regression tests pass.
The earlier acceptance compiler exited before launching the corrected run;
the final compiler also exited. Gameplay smoke was skipped.

Compiler lower bound: 148,170 / 513,948 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 71.170235%.
Standalone assembly upper bound: 22.829331%.
Verified inline remains 2,083 bytes; declared C data excluded: 2,201 bytes.

Previous checkpoint: 146,626 compiler bytes at active second 58,844,
projecting about 41.4 active hours. This final acceptance uses active second
59,731, baseline 1,993 compiler bytes at active second 134. The cumulative
measured rate projects about 41.4 active hours remaining, excluding the
requested pause. Remaining library objects and harder low-level machinery
make this approximate. Weekly usage is 24%, outside the below 1% or above 95%
pause range.
Next: remaining MemCheck trace/heap support and runtime shutdown assembly.
Evidence: work/memcheck-settings-probe/*-original.asm/.bin/.lst/.dis,
per-routine .c/.pkl, profiles.log, bitfields.log, options.pkl,
qualification-final.log, integrated-spans.pkl, semantic-audit.log,
negative-guard-probes.log, negative-targets.log, acceptance-final.log,
attribution.json and checkpoint.json.


## 2026-12-02T16:58:04.016053+00:00 MemCheck operation tracing and buffer validation

Restore seventeen C entries covering 1,972 bytes and 103 LE identities:
operation callbacks, activity predicates, initialization/entry/exit wrappers,
small-pointer and stack tests, allocation-range validation, combined buffer
validation, allocation-size forwarding, and checked reallocation.

| Routine | Address | Bytes | Guards | Guard bytes |
| --- | --- | ---: | ---: | ---: |
| mc_begin_operation | 0x61ff8 | 62 | 0 | 0 |
| mc_end_operation | 0x62036 | 35 | 0 | 0 |
| mc_is_nested | 0x62059 | 24 | 0 | 0 |
| mc_is_active | 0x62071 | 55 | 2 | 39 |
| mc_is_logging | 0x620a8 | 64 | 2 | 42 |
| mc_is_checking | 0x620e8 | 55 | 2 | 39 |
| mc_ensure_initialized | 0x62144 | 28 | 0 | 0 |
| mc_enter | 0x62160 | 102 | 2 | 86 |
| mc_leave | 0x621c6 | 98 | 2 | 13 |
| mc_enter_preserved | 0x62228 | 20 | 1 | 5 |
| mc_leave_preserved | 0x6223c | 16 | 1 | 5 |
| mc_check_small_pointer | 0x6224c | 60 | 2 | 14 |
| mc_in_stack | 0x62288 | 31 | 0 | 0 |
| mc_check_record_range | 0x622a7 | 198 | 4 | 139 |
| mc_check_buffers | 0x6236d | 789 | 22 | 452 |
| mc_checked_size | 0x626b2 | 12 | 0 | 0 |
| mc_checked_realloc | 0x626be | 323 | 10 | 264 |

Six entries match directly. Eleven retain 50 complete-instruction guards /
1,098 bytes, maximum 65. Two realloc guards fold repeated references; none
copy operands. Credit 874 compiler-generated bytes and no new inline. All
100 altered/duplicate preimage probes reject. Shifted guard-width DATA and
allocation-registration CODE targets also reject.

Watcom 10.5 uses /4r /s /or /zp1. Frameless callback and activity entries,
plus operation exit, omit /of+ and select /os. Entry and realloc select
/of+ /5r /otexan; other framed entries use /of+ /os. Size/base/speed probes
are bounded and retained. Preserve byte predicates returning AL and the
Pascal stack order/cleanup explicitly via #pragma aux (__pascal).

The allocation descriptor is packed to 22 bytes; the original 0x18-byte
stack scratch reservation rounds it to 24. The heap constructor confirms
the 22-byte clear/copy size. Address is at 0, flags at 4, tag at 6, size at 10.
Flags 0x400/0x800 control guard margins/scanning. Range validation preserves
unsigned offset/end wrap and the zero-length boundary exception. Combined
validation retains small-pointer checks, the signed source/destination
overlap test, the special source sentinel -6, byte operation code, optional
0x8000 overlap flag, limit exceptions 0/2/4, strict stack bounds, frame checks,
lookup/access checks, original severity assignments, and reentrancy flag.
The callback receives the captured result/destination/length with recursion
depth incremented; the return value remains the captured result.

Decode diagnostic arguments from the original right-to-left pushes. The
0x6398f context-string builder takes no explicit arguments: values queued
before its call belong to the later variadic diagnostic call. It is not a
number formatter. Preserve context/role/pointer ordering, destination/source
operation labels, bound lengths, and stack displacement reports. The private
MemCheck library is absent from the pinned NBlood game source; use the original
instructions and observed Watcom runtime contracts.

Checked realloc preserves operation 20 entry/exit, suppression restoration
before delegating a null pointer to allocation, two guard margins, unsigned
0xffffffdf size threshold, allocation lookup states 1/2, raw realloc path,
record removal/registration, returned pointer adjustment, failure reporting,
reallocation counter and trace bit 0x10. Keep all original early exits.

Retain mc_slow_active.asm, 37 bytes / three LE sites at 0x6211f. Its branches
enter existing predicate bodies at 0x6211c and 0x620fa; preserve these addresses
in the qualified C output. The CODE inventory retains all 2,009 original
bytes and 106 LE identities across the two former units. Shared preserved
entry/exit wrapper epilogues remain at their original addresses.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including all loader and relocation bytes. All 42 regression tests pass.
The previous compiler exited before acceptance; acceptance compiler also
exited. Gameplay smoke was skipped.

Compiler lower bound: 149,044 / 513,948 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 71.000179%.
Standalone assembly upper bound: 22.374130%.
Verified inline remains 2,083 bytes; declared C data excluded: 2,201 bytes.

Previous checkpoint: 148,170 compiler bytes at active second 59,731,
projecting about 41.4 active hours. Current acceptance uses active second
60,443, baseline 1,993 compiler bytes at active second 134. The cumulative
measured rate projects about 41.6 active hours remaining, excluding the
requested pause. Harder support functions and pinned objects make this an
estimate. Weekly usage is 24%, outside the requested below 1% or above 95%
pause range.
Next: MemCheck allocation/heap hooks, tree startup/files, and register reports;
low-level shutdown/stack machinery remains separate.
Evidence: work/memcheck-trace-probe/*-original.asm/.bin/.lst/.dis, per-routine
.c/.pkl, profiles.log, options.pkl, qualification-final.log,
integrated-spans.pkl, negative-guard-probes.log, negative-targets.log,
acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T17:14:20.698419+00:00 MemCheck allocation and heap hooks

Restore twenty-six C entries, 2,413 bytes and 102 LE identities, covering
allocation/free, checked formatting, heap callbacks, record construction,
registration/removal/lookup, guard tests, record adjustment, error bits,
context/location formatting and allocation descriptions.

| Routine | Address | Bytes | Guards | Guard bytes |
| --- | --- | ---: | ---: | ---: |
| mc_allocate | 0x61ace | 214 | 7 | 175 |
| mc_free | 0x61ba4 | 134 | 2 | 32 |
| mc_checked_format | 0x63543 | 124 | 4 | 34 |
| mc_set_heap_mode | 0x635ca | 89 | 4 | 54 |
| mc_set_heap_handler | 0x63623 | 15 | 0 | 0 |
| mc_basename | 0x63632 | 37 | 1 | 8 |
| mc_initialize_allocation | 0x63657 | 106 | 1 | 19 |
| mc_add_allocation | 0x636c1 | 236 | 8 | 163 |
| mc_remove_allocation | 0x637ad | 217 | 4 | 102 |
| mc_find_record | 0x63886 | 103 | 3 | 69 |
| mc_mark_allocation | 0x638ed | 31 | 2 | 22 |
| mc_uses_guards | 0x6390c | 37 | 1 | 12 |
| mc_describe_allocation | 0x63931 | 15 | 0 | 0 |
| mc_origin_prefix | 0x63940 | 36 | 0 | 0 |
| mc_format_location | 0x63964 | 43 | 2 | 13 |
| mc_context | 0x6398f | 85 | 3 | 34 |
| mc_record_text | 0x639e4 | 110 | 3 | 32 |
| mc_adjust_allocation | 0x63a52 | 39 | 1 | 29 |
| mc_unadjust_allocation | 0x63a79 | 35 | 1 | 25 |
| mc_raise | 0x63a9c | 36 | 1 | 29 |
| mc_write_guard | 0x63ac0 | 27 | 1 | 20 |
| mc_write_end_guard | 0x63adb | 30 | 2 | 25 |
| mc_test_guard | 0x63af9 | 66 | 1 | 25 |
| mc_test_end_guard | 0x63b3b | 30 | 1 | 17 |
| mc_check_guards | 0x63b59 | 199 | 6 | 103 |
| mc_lookup_allocation | 0x63c20 | 319 | 11 | 200 |

Three entries match directly; twenty-three retain 70 complete-instruction
guards / 1,242 bytes, maximum 48. Two guards fold repeated references; none
copy operands. Credit 1,171 compiler-generated bytes. All 140 changed/duplicate
preimage probes and two shifted guard-pattern/tree-insertion target probes
reject. No new inline assembly; far memory calls use C __far arguments with
explicit Watcom register/stack declarations.

Correct the allocation descriptor to 22 packed bytes, not the 24-byte rounded
stack reservation inferred earlier. Constructor clear and lookup copies use
0x16 bytes. Fields are address 0, flags 4 (operation low byte/state high byte),
tag 6, size 10, filename 14 and line 18. Update the previous seventeen trace C
sources and their guard-check return declaration. All seventeen recompile
and link exactly with their existing guards/fixups; there is no coverage
credit for this declaration correction. Correct the earlier progress notes.

Preserve operation codes, two guard margins, shared allocation sequence,
registration states, counters, callbacks and their recursion/adjustment
order, guard-pattern CODE binding at object offset 0x529b5, the direct two-byte
guard test and far comparisons for other widths. Basename scanning deliberately
truncates strlen to a byte and recognizes only backslash. Heap callback requests
are twelve bytes: mode, busy-state pointer and zero reserved word. Location
formatting returns the formatter result; do not invent a buffer-pointer return.
Context formatting keeps queued diagnostic arguments outside its zero-argument
context builder.

Allocation retains the original overflow failure path's uninitialized raw
scratch declaration, documented in source; do not silently introduce a
behavioral fix into the exact restoration. Raw allocator/free prologues confirm
preserved EBX/ECX/EDX contracts. Preserve record adjustment's original 0x600
mask, including the unadjust test, and callback state sequencing. The pinned
NBlood game reference has no private MemCheck implementation; original code
and observed runtime interfaces remain authoritative here.

Most functions select Watcom 10.5 /4r /s /or /of+ /os /zp1. Checked formatting,
record marking and end-guard writing select /5r /otexan; the origin-prefix
entry omits /of+. Bounded size/base/speed probes and final selected options
are retained. Constructor qualifies all 106 bytes with only 19 guarded bytes.

Retain mc_runtime_thunks.asm at 0x635bf: one zero alignment byte followed by
two five-byte near jumps to 0x759de/0x75b63. These eleven bytes were decoded
across incorrect instruction boundaries in the old broad listing; reconstruct
them explicitly and verify frozen bytes. They are not an embedded data table
or eleven bytes of alignment. The following heap callback function starts at
0x635ca. The CODE inventory preserves all 2,424 original bytes and 102 LE sites
across the two former units, retaining shared return targets.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and all original loader/relocation bytes. All 42 regression tests pass. Prior
compiler exited before acceptance and acceptance compiler exited. Gameplay
smoke was skipped.

Compiler lower bound: 150,215 / 513,948 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 70.772335%.
Standalone assembly upper bound: 21.764243%.
Verified inline remains 2,083 bytes; declared C data excluded: 2,201 bytes.

Previous checkpoint: 149,044 compiler bytes at active second 60,443,
projecting about 41.6 active hours. Current acceptance uses active second
61,393, baseline 1,993 compiler bytes at active second 134. The cumulative
measured rate projects about 41.8 active hours remaining, excluding the
requested pause. Harder remaining support and pinned objects make this
approximate. Weekly usage is 25%, outside the below 1% or above 95% pause range.
Next: MemCheck tree startup/files, register reports and stack support.
Evidence: work/memcheck-heap-probe/*-original.asm/.bin/.lst/.dis, per-routine
.c/.pkl, profiles.log, options.pkl, qualification-final.log,
descriptor-correction.log, integrated-spans.pkl, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json.


## 2026-12-02T17:35:21.472139+00:00 MemCheck tree startup and file wrappers

Restore thirty-two C entries / 2,614 bytes / 211 LE identities, covering null
assignment checks, stack profiling/callbacks, environment/bootstrap logic,
startup/shutdown sequencing, pointer checks, allocation-size queries and
memory-tree wrappers with their temporary-file naming interface.

| Routine | Address | Bytes | Guards | Guard bytes |
| --- | --- | ---: | ---: | ---: |
| mc_reset_near_null | 0x73657 | 41 | 0 | 0 |
| mc_reset_far_null | 0x73680 | 41 | 0 | 0 |
| mc_heap_trace | 0x736a9 | 182 | 6 | 124 |
| mc_reset_nulls | 0x7375f | 10 | 0 | 0 |
| mc_check_nulls | 0x73769 | 44 | 1 | 16 |
| mc_signal_stack_failure | 0x73795 | 19 | 0 | 0 |
| mc_mark_stack_failure | 0x737a8 | 32 | 1 | 32 |
| mc_clear_stack_failure | 0x737c8 | 8 | 0 | 0 |
| mc_stack_failed | 0x737d0 | 14 | 0 | 0 |
| mc_stack_trace | 0x737de | 144 | 4 | 52 |
| mc_set_stack_callback | 0x7386e | 21 | 1 | 18 |
| mc_get_stack_callback | 0x73883 | 6 | 0 | 0 |
| mc_has_environment | 0x73889 | 60 | 4 | 39 |
| mc_initialize_runtime | 0x738c5 | 444 | 11 | 353 |
| mc_start_runtime | 0x73a81 | 561 | 10 | 185 |
| mc_stop_runtime | 0x73cb2 | 205 | 4 | 123 |
| mc_near_pointer_small | 0x73d7f | 20 | 0 | 0 |
| mc_far_pointer_small | 0x73d93 | 12 | 1 | 2 |
| mc_check_access | 0x73d9f | 95 | 2 | 15 |
| mc_allocation_size | 0x73dfe | 79 | 1 | 20 |
| mc_make_tree_filename | 0x75cdd | 119 | 1 | 22 |
| mc_tree_open | 0x75d54 | 145 | 2 | 36 |
| mc_tree_close | 0x75de5 | 20 | 0 | 0 |
| mc_tree_insert | 0x75df9 | 61 | 2 | 37 |
| mc_tree_delete | 0x75e36 | 74 | 2 | 43 |
| mc_tree_find | 0x75e80 | 44 | 1 | 26 |
| mc_tree_read_current | 0x75eac | 22 | 1 | 21 |
| mc_tree_step | 0x75ed0 | 36 | 1 | 26 |
| mc_tree_disk_rocket | 0x75ef4 | 26 | 0 | 0 |
| mc_tree_error_text | 0x75f0e | 17 | 0 | 0 |
| mc_tree_count | 0x75f1f | 6 | 0 | 0 |
| mc_tree_status | 0x75f25 | 6 | 0 | 0 |

Thirteen entries match directly. Nineteen retain 56 complete-instruction guards /
1,190 bytes, maximum 80. Four guards fold repeated references; one copies a
preserved reference. Credit 1,424 compiler-generated bytes. All 112 changed/
duplicate preimage probes and two shifted shared-dispatch/override-data target
probes reject. No new inline assembly.

Correct two previously uncertain interfaces. 0x75eac reads the current tree
record via update_handle_record; rename mc_tree_at_end to mc_tree_read_current.
The 0x626b2 wrapper forwards an EAX pointer and returns an EAX allocation size
from 0x73dfe; rename the void mc_trace_shutdown/mc_raw_shutdown declarations
to typed mc_checked_size/mc_allocation_size. Their actual EAX argument/result
is now represented in C. Also declare the null-assignment checker returning
its original EAX status. Recompile the renamed size forwarder and current-
record caller: both retain identical bytes/fixups. Full acceptance includes
all corrected existing headers; no extra coverage credit for these corrections.

Preserve near/far word checks and first-error priority, flag-latched reports,
operation entry/exit around manual checking, stack scan cadence and wrapping
byte counter, signed remainder, minimum stack position, one-shot failure
callback, callback replacement return value and recursion depth. Retain the
shared failure-dispatch entry at 0x73847 and its preserved EBX contract.

Bootstrap keeps preferred environment then PATH fallback, the twenty-attempt
latch, exact byte/word override sentinels 26/27/0xff1a, and minimum danger zone
80. Compute the stack threshold before the original option-dependent field
clears. Preserve recursive initialization/reference counts, configuration
application, branding failure and its early exit, source file/line state,
exception and stack hooks, tree status branches, license diagnostics and
operation-depth changes. Shutdown keeps its original busy/flag gates, callback
order, log close, vector restoration and final error mask. Do not add cleanup
to original early-return paths.

Tree wrappers retain full record-size state with word-sized handle arguments,
signed AX status extension, insertion/deletion counters, shared key/value/flag
storage, filename sequence, duplicate-file probing and original .BTR/name
formats. The handle open call retains its ignored historical filename argument.
The DiskRocket query retains the original mark_handle_store flag test. The
private runtime has no implementation in the pinned NBlood game reference;
use frozen Deer bytes and the already restored handle-store contracts.

Size/base/speed variants are bounded. Most entries select /os; heap trace,
bootstrap initialization and shutdown select /5r /otexan. Keep /of+ only on
originally framed entries. Using signed % directly expresses the original
single division/remainder scan. An attempted ES clobber declaration for the
insert helper is rejected by Watcom E1122; revert it and count the retained
segment-save sequence in guards.

Retain mc_tree_first.asm, 14 bytes / one LE site at 0x75ec2. Its short jump
enters the status tail at 0x75ebb. A C helper call introduces a four-byte
relative field that cannot map to the original one-byte jump displacement;
reject it rather than weakening relocation accounting. The CODE inventory
preserves all 2,628 original bytes / 212 LE identities from the two units,
including the shared return/dispatch targets.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and all original loader/relocation bytes. All 42 regression tests pass. Prior
compiler exited before acceptance; acceptance compiler also exited. Gameplay
smoke was skipped.

Compiler lower bound: 151,639 / 513,948 code-bearing bytes.
Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 70.495264%.
Standalone assembly upper bound: 21.022588%.
Verified inline remains 2,083 bytes; declared C data excluded: 2,201 bytes.

Previous checkpoint: 150,215 compiler bytes at active second 61,393,
projecting about 41.8 active hours. Current acceptance uses active second
62,596, baseline 1,993 compiler bytes at active second 134. The cumulative
measured rate projects about 42.0 active hours remaining, excluding the
requested pause. Remaining support and pinned library code make this an
estimate. Weekly usage was 26%, outside the below 1% or above 95% pause range.
Next: MemCheck register reports, stack walking, banner and event formatting;
configuration chooser and low-level runtime shutdown remain.
Evidence: work/memcheck-tree-probe/*-original.asm/.bin/.lst/.dis, per-routine
.c/.pkl, profiles.log, options.pkl, stack-refine.log, es-compile.log,
interface-correction.log, qualification-final.log, integrated-spans.pkl,
negative-guard-probes.log, negative-targets.log, acceptance.log,
attribution.json and checkpoint.json.

## 2026-12-02T17:55:26+00:00 — MemCheck banner, counters and trace formatting

Restore 16 C functions covering 616 original bytes and 45 LE sites. Fourteen
compile directly; the severity getter retains a two-byte shared-tail branch
guard and the trace event formatter retains six complete-instruction guards
(131 bytes, maximum 54). Compiler attribution increases by 483 bytes to
152,122 / 513,948. No new inline assembly. The CODE inventory splits and
preserves all 917 bytes of the two original units, including the seven-entry
28-byte relocated jump table and the 273-byte stack-metrics routine. Correct
the initially misdecoded getter boundary to 0x88cf4.

Preserve signed depth/repeat counters, low-word event/selector comparisons,
far-frame selector substitution, trace begin/end flushing, repeated-frame
suppression, depth-limit warnings, original signed error-index comparison
(including negative values), and the severity getter's shared return at
0x88d19. A local frame selector keeps Watcom's original EBX/ESI allocation.
Use /of+ /os for framed helpers and the formatter, /os for simple getters;
the severity getter uses /5r /otexan. Guard uniqueness checks must include
overlapping occurrences; non-overlapping bytes.count() is insufficient.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original LE loader/fixups. All 42 regression tests pass. Fourteen altered
or duplicated guard-preimage probes and two shifted data/call-target probes
reject. Prior and acceptance compiler processes exited. Gameplay smoke skipped.

Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 70.401286%. Standalone upper bound:
20.771030%. Verified inline remains
2,083 bytes; declared C data excluded: 2,201 bytes.

Previous checkpoint: 151,639 compiler bytes at active second 62,596, projecting
42.0 active hours. Current acceptance uses active second 63955; cumulative
measured extrapolation from 1,993 compiler bytes at active second 134 gives
about 42.7 active hours remaining, excluding the requested pause.
Weekly usage is 28%, outside the below 1% or above 95% pause range. Next:
register/exception reports, options parsing, stack walking and runtime shutdown,
then the remaining pinned-object code.
Evidence: work/memcheck-report-probe/*-original.asm/.bin/.lst/.dis,
.c/.pkl probes, profiles.log, qualification-final.log, integrated-spans.pkl,
negative-guard-probes.log, negative-targets.log, acceptance.log,
attribution.json and checkpoint.json.

## 2026-12-02T18:06:39+00:00 — MemCheck register/exception reports and options

Restore all 16 functions / 1,717 bytes / 108 LE sites from
memcheck_register_report.asm. Ten compile directly; six retain nine guards
covering 205 original instruction bytes (maximum 41). Compiler attribution
increases by 1,512 bytes to 153,634 / 513,948. No new inline assembly. The CODE
inventory preserves every byte, relocation and reachable entry, including
three one-byte callback stubs and the call to the shared RET at 0x75ec1.

Represent the register snapshot as 48 packed bytes with a volatile EFLAGS
union, preserving repeated byte reads and flag-argument order. The complete
570-byte register dump and 273-byte exception reporter compile directly.
Explicit cdecl/Pascal clobbers remove unnecessary GS saves. The 0x5ac04
variadic printer preserves all registers except EAX, matching the already
documented script parser ABI. Keep descriptor size 22 and configuration
block size 56 under /zp1. Mostly /of+ /os; frameless reporters/stubs use /os.
A /3r scheduling probe gives no advantage over the production /4r default.
Reverse the equality expression in the tick loop to match CMP EDX,EAX.

Preserve the original bad-configuration-signature behavior: report, wait for
the next tick and return the zero read status. Keep FAST handling, filename
punctuation checks, far string copy, low-byte operation classification,
original leak bookkeeping and phase handling. Correct the shared declarations
for the variadic diagnostic printer, previous-setting return value and
byte-phase allocation reporter with a status result. Full acceptance covers
all 32 affected existing C headers and their callers.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original LE loader/fixups. All 42 tests pass. Eighteen altered or duplicated
guard-preimage probes and two shifted data/call-target probes reject. Prior
and acceptance compiler processes exited. Gameplay smoke skipped.

Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 70.107093%. Standalone upper bound:
19.983542%. Verified inline remains
2,083 bytes; declared C data excluded: 2,201 bytes.

Previous checkpoint: 152,122 compiler bytes at active second 63,955, projecting
42.7 active hours. Current acceptance uses active second 64627; cumulative
measured extrapolation from 1,993 compiler bytes at active second 134 gives
about 42.6 active hours remaining, excluding the requested pause.
Weekly usage was 29%, outside the below 1% or above 95% pause range. Next:
the misleadingly named memcheck_stack_walk.asm actually contains allocation,
free and realloc wrappers; restore these before the remaining configuration,
stack metrics and low-level runtime/shutdown work, then pinned objects.
Evidence: work/memcheck-register-probe/*-original.asm/.bin/.lst/.dis,
.c/.pkl probes, profiles.log, 386-*.log, options.pkl, qualification-final.log,
integrated-spans.pkl, negative-guard-probes.log, negative-targets.log,
acceptance.log, attribution.json and checkpoint.json.

## 2026-12-02T18:16:57+00:00 — MemCheck allocation compatibility wrappers

Replace the misleadingly named memcheck_stack_walk.asm with five C spans
covering all 612 bytes and 14 LE sites: Pascal allocation/free, their
register-preserving adapters, and compatibility reallocation. One adapter
compiles directly. Four mixed spans retain 13 complete-instruction guards
covering 214 bytes (maximum 64), including the original shared epilogues
at 0x82742 and 0x82757. Compiler attribution increases by 398 bytes to
154,032 / 513,948. No new inline assembly.

Preserve operations 0x24/0x4d, 0x1c/0x4c and 0x4b, the zero-initialized
allocation scratch pointer, unsigned overflow threshold, guard adjustment,
allocation-sequence increments, failure reporting/cleanup, and the exact
foreign-pointer cases. Unlike the earlier realloc wrapper, this path leaves
the zero result for lookup statuses other than 1. The raw realloc target is
0x88ebf, distinct from the earlier 0x73e4d backend. Top-level volatile pointer
parameters preserve the original stack homes; explicit byte-selection branches
reduce free-wrapper guards. Retain /of+ /os /zp1 and precise helper clobbers.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original LE loader/fixups. All 42 tests pass. Twenty-six altered or
duplicated guard-preimage probes and two shifted data/call-target probes
reject. Prior and acceptance compiler processes exited. Gameplay smoke skipped.

Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 70.029653%. Standalone upper bound:
19.776253%. Assembly source upper bound
is 3,995 bytes; verified inline remains 2,083 bytes and declared C data
excluded remains 2,201 bytes. Six assembly spans larger than 30 bytes remain:
configuration selection, slow active check, stack metrics, runtime shutdown,
operation-name formatting and low-level frame walking. Smaller padding and
shared-tail spans also remain, together with pinned objects and guard bytes.

Previous checkpoint: 153,634 compiler bytes at active second 64,627, projecting
42.6 active hours. Current acceptance uses active second 65245; cumulative
measured extrapolation from 1,993 compiler bytes at active second 134 gives
about 42.8 active hours remaining, excluding the requested pause.
Weekly usage was 29%, outside the below 1% or above 95% pause range.
Evidence: work/memcheck-compat-probe/*-original.asm/.bin/.lst/.dis,
raw-realloc.dis, .c/.pkl probes, profiles.log, variants.py and variant logs,
qualification-final.log, integrated-spans.pkl, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json.

## 2026-12-02T18:28:05+00:00 — Configuration filename selection

Restore the complete 773-byte configuration chooser and all 40 LE sites
as compiler-generated C, with no instruction patches or inline assembly.
Retain the original three alignment bytes at 0x10325 as config_select_layout.
The CODE inventory preserves all 776 original bytes. Compiler lower bound
increases by 773 bytes to 154,805 / 513,948.

Adapt CONFIG_GetSetupFilename from the pinned NBlood/Redneck-Rampage-RE
CONFIG.C revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353. Preserve its
copyright, source credit and GPL-2.0-or-later notice in config_select.c.
Deer omits DOS file enumeration; numfiles remains zero, but Watcom retains
the original menu/countdown/single-file/cleanup paths. Preserve these paths,
the command-line override, extension preparation, debug line numbers,
unsigned clock comparisons and the 75-tick final wait. Use the original
checked copy, keyboard, comparison, clock, stream and free helpers with
verified ABI declarations. Compiler strlen intrinsic reproduces REPNE SCASB.

Watcom /of+ /5r /otexan reproduces all 773 bytes and LE identities directly.
The /of+ /os profile needs 315 guarded bytes and base needs 359; neither is
integrated. Two shifted data/call-target probes reject. Full windowless
DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original LE loader/fixups. All 42 tests pass. Prior and acceptance
compiler processes exited. Gameplay smoke skipped.

Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 69.879248%. Standalone upper bound:
19.373656%. Assembly source upper bound
is 3,222 bytes. Verified inline remains 2,083 bytes; declared C data excluded
remains 2,201 bytes.

Previous checkpoint: 154,032 compiler bytes at active second 65,245, projecting
42.8 active hours. Current acceptance uses active second 65914; cumulative
measured extrapolation from 1,993 compiler bytes at active second 134 gives
about 42.9 active hours remaining, excluding the requested pause.
Weekly usage was 30%, outside the below 1% or above 95% pause range. Next:
operation-name formatting, stack metrics, frame walking and runtime shutdown;
small shared tails, guards and pinned objects remain in scope.
Evidence: work/config-select-probe/config_select-original.asm/.bin/.lst/.dis,
helper .dis files, config_select.c/.pkl, profiles.log, options.pkl,
qualification-final.log, integrated-spans.pkl, negative-targets.log,
acceptance.log, attribution.json and checkpoint.json.

## 2026-12-02T18:40:52+00:00 — MemCheck operation names, stack metrics and calloc

Restore three C spans / 610 original bytes / 39 LE sites, replacing four
assembly sources. Stack metrics includes its exact seven-entry 28-byte CODE
pointer table and 273-byte body, both compiler-generated without patches.
The 77-byte operation-name formatter retains one 43-byte guard; the 232-byte
calloc wrapper retains six guards / 124 bytes (maximum 39). No new inline.
Compiler instruction attribution increases by 415 bytes to 155,220.

An explicit disabled Boolean preserves the original SETE/MOVZX/TEST sequence
before switch dispatch. The initial combined flag condition shortened the
body by eight bytes and moved every internal table target; reject that form.
/of+ /os /zp1 now reproduces all 301 bytes and 28 LE identities directly.
Keep all repeated current-stack queries, unsigned comparisons, zero clamps,
shared subtraction tail, and default case behavior. Verify the table's seven
pointers before classifying its 28 bytes as C data in code_attribution.py.
This increases excluded data from 2,201 to 2,229 and changes the whole
code-bearing denominator from 513,948 to 513,920; table bytes are not counted
as compiler instructions. Standalone code-bearing denominator is 191,975.

The routine at 0x8c024 is calloc, not frame walking: multiply count by size,
allocate, clear, and register the allocation when enabled. Preserve modulo
32-bit multiplication, original allocation/overflow flags, guard adjustment,
registration-failure behavior and active-only diagnostics. Local declaration
order with /of+ /5r /otexan /zp1 reduces initial 152 guarded bytes to 124.
Rename the existing 0x8bd7a/0x8bd8c adapters from trace-walk/free to mc_calloc16
and mc_free_forward, and correct the shared calloc and byte operation-name
interfaces. Both existing adapters remain direct C (18 and 12 bytes), and
full acceptance covers all other affected existing sources. The operation
formatter keeps far length/copy calls, 19-character cap, terminator and buffer;
its /os profile is preferable to the probed speed/base forms.

Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original LE loader/fixups. All 42 tests pass. Fourteen changed/duplicate
guard-preimage probes, four shifted data/call-target probes and one shifted
internal table-target probe reject. Prior and acceptance compiler processes
exited. Gameplay smoke skipped.

Whole assembly upper bound, including guards, inline and unattributed pinned
objects: 69.796856%. Standalone upper bound:
19.145722%. Assembly source upper bound
is 2,612 bytes. Verified inline remains 2,083 bytes.

Previous checkpoint: 154,805 compiler bytes at active second 65,914, projecting
42.9 active hours. Current acceptance uses active second 66681; cumulative
measured extrapolation from 1,993 compiler bytes at active second 134 gives
about 43.3 active hours remaining, excluding the requested pause.
The corrected data denominator is used above. Weekly usage was 30%, outside
the below 1% or above 95% pause range. Next: runtime shutdown and small shared
tails, followed by retained guards/inline and pinned object code.
Evidence: work/memcheck-metric-probe/*-original.asm/.bin/.lst/.dis,
original-rows.pkl, .c/.pkl probes, profiles.log, calloc-variants.py and variant
logs, qualification-final.log, interface-files.txt, integrated-spans.pkl,
negative-guard-probes.log, negative-targets.log, acceptance.log, attribution.json
and checkpoint.json.

## 2026-12-02T19:05:51+00:00 — First C replacements inside pinned CACHE1D

Restore initcache (93 bytes), agecache (127), kfilelength (65) and kclose
(45) from Ken Silverman's CACHE1D.C in the pinned Redneck Rampage reference.
Preserve BUILDLIC.TXT attribution and revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353 in each C source. These four spans
cover 330 bytes and 24 LE sites inside the previously opaque pinned object.
Eleven complete-instruction guards cover 172 bytes, maximum 34; no new inline.
Compiler gain is 158 bytes: initializer 39, aging 68, length 31, close 20.

Add split_registered_code to the pinned-object linker. It still verifies the
whole original object hash and linked bytes, then emits only intervals outside
registered replacements and retains only their disjoint LE sites. Each
replacement must stay within its module and declare exactly the original
relocation sites/classes/targets. Reject overlap, crossing module boundaries
and splitting a four-byte relocation operand. verify_control emits the
compiled C spans into the gaps; the final image coverage and loader-order
checks remain unchanged. Eight new tests cover this partitioning and verify
that every src C file has a registered CODE entry.

Use /ox for initializer/aging, default /4r /s /or for length, and /os for close.
Preserve public register clobbers, unsigned 255 group sentinel, negative-close
handling, original unchecked indices, cache aging arithmetic and native-file
paths. Explicit cold-path labels reproduce original branch layout more closely
without changing the algorithm. /ob is unsupported by Watcom 10.5 (E1074);
loop/return-type alternatives do not improve the final choices.

The first build exposed a registration error in attribution: the script used
a list delimiter for the tuple CODE inventory, so replacements were not yet
emitted. Correct it, assert the imported four rows and rerun acceptance. Only
acceptance-final.log and the final 330-byte attribution transfer support this
checkpoint. The new independent source-registration test prevents an omitted
C file from passing regression checks unnoticed.

Final windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original LE loader/fixups. All 50 tests pass. Twenty-two changed/duplicate
guard-preimage probes and four shifted external target probes reject. Prior
and final compiler processes exited. Gameplay smoke skipped.

Transfer 330 bytes from pinned-object attribution into the registered spans:
compiler lower bound 155,378, guarded upper bound 32,176; remaining pinned
object bytes 321,615. Whole denominator stays 513,920. The legacy standalone
field now includes registered replacements inside objects: 192,305 bytes.
Its upper bound 19.202309% rises because
the newly registered spans contain a larger guarded share; whole assembly
upper bound decreases to 69.766111%. Assembly
source upper bound remains 2,612, verified inline 2,083 and excluded C data
2,229 bytes. Do not count the transferred spans twice.

Previous checkpoint: 155,220 compiler bytes at active second 66,681, projecting
43.3 active hours. Current acceptance uses active second 68179; cumulative
measured extrapolation from 1,993 compiler bytes at active second 134 gives
about 44.2 active hours remaining, excluding the requested pause.
Infrastructure work and CI observation are included in measured active time.
Weekly usage was 32%, outside the below 1% or above 95% pause range. Next:
expand pinned cache/engine/library C restoration, reduce guards, and assess
the remaining hardware-dependent runtime assembly.
Evidence: work/cache-core-probe/*-original.bin/.dis, original-rows.pkl,
.c/.pkl probes, profiles.log, loop-profiles.log, branch-profiles.log, layouts.py,
qualification-final.log, integrated-spans.pkl, fix-registration.py,
check-registration.py, negative-guard-probes.log, negative-targets.log,
acceptance-final.log, attribution.json and checkpoint.json.

## 2026-12-02T19:27:49+00:00 — Cache block removal and grouped-file shutdown

Restore suckcache (307 bytes) and uninitgroupfile (78), covering 385 bytes
and 28 LE sites in CACHE1D. Preserve Ken Silverman's CACHE1D.C / PRAGMAS.H
reference revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353 and BUILDLIC.TXT
attribution. Both compile with /4r /ot, with eight complete-instruction guards
covering 318 bytes (maximum 122). Two guarded bytes are the original shared
REP MOVSD inline primitive: attribution reclassifies them rather than counting
them twice. Final distinct attribution is 67 compiler instruction bytes,
316 guarded bytes and two verified inline bytes.

Preserve the original copy count: (cacnum-i)*sizeof(cactype) is a DWORD count
for REP MOVSD, including its oversized forward-copy behavior. A C forward-copy
loop needs 301 guarded bytes; the two-byte reference primitive reduces this
to 280, including the primitive itself. Architecture, optimization-disable,
register-keyword and explicit-return probes do not improve the final result.
Keep the original cache scan and previous/next block merging, unchecked hand
loads, original scan continuation and shared return in reportandexit. Do not
change the copy count to bytes or add defensive checks absent in the original.

Grouped-file shutdown preserves descending iteration, -1 sentinels, two kfree
calls, native close and final sentinel store. The engine kfree wrapper at
0x336ad is a direct jump to the EAX-only MemCheck free entry at 0x61ba4.
Keep the index and byte offset live across calls. A sizeof assertion checks
the 12-byte cache descriptor in both new sources.

Add strict inline-copy attribution: validate the primitive body, registers,
two source invocations, unique original instruction at offset 0xdb, guarded
coverage and absence of relocation-field overlap. Six new negative/positive
tests exercise these conditions. All 56 tests pass. Sixteen changed/duplicate
guard-preimage probes and four shifted data/call-target probes reject.
Full windowless DOSBox Staging acceptance verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original LE loader/fixups. Compiler processes exited; gameplay smoke skipped.

Registered pinned-object replacements now cover 715 bytes; remaining pinned
object code is 321,230 bytes. Whole denominator stays 513,920. Compiler lower
bound 155,445; guarded upper bound 32,492; verified inline 2,085 bytes. The
legacy standalone field includes registered object replacements and totals
192,690 bytes; its upper bound is 19.328974%.
Whole assembly upper bound, including inline, guards and unattributed objects,
is 69.753074%. Assembly-source upper bound
2,612 and excluded C data 2,229 are unchanged.

Previous checkpoint: 155,378 compiler bytes at active second 68,179, projecting
44.2 active hours. Current acceptance uses active second 69498; cumulative
measured extrapolation from 1,993 compiler bytes at active second 134 gives
about 45.0 active hours remaining, excluding the requested pause.
Weekly usage was 33%, outside the below 1% or above 95% pause range. Next:
continue pinned cache/engine/library restoration and reduce guarded instruction
regions; low-level runtime assembly remains in scope.
Evidence: work/cache-next-probe/*-original.bin/.dis, original-rows.pkl,
.c/.pkl probes, profiles.log, arch-profiles.log, disabled-profiles.log,
register probes, suckcache-return-value.log, inline-coverage.py,
qualification-final.log, integrated-spans.pkl, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json.

### Grouped-file reads/seeks and engine allocation wrappers — 2026-12-02T19:39:10+00:00

Restore kread (0x31201, 261 bytes / 16 LE sites), klseek (0x31306,
125 / 8), kmalloc (0x336a8, 5 / 0) and kfree (0x336ad, 5 / 0)
inside pinned CACHE1D/ENGINE objects. Source algorithms come from Ken
Silverman's Build sources in NBlood/Redneck-Rampage-RE revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353; retain BUILDLIC.TXT attribution.
Native allocation/free tail jumps compile directly to 0x61ace/0x61ba4.

Preserve unsigned file-group 255 routing, signed native read results and
position updates, archive-header seek displacement, external min call,
missing archive return values and invalid-whence behavior. Native read,
seek and minimum helpers preserve all registers except EAX; public read/seek
may change EAX/EBX/EDX. Explicit native-file tails and reversed kread local
declaration order retain the original spill slots. Explicit unsigned seek
branches reduce remaining branch/register layout differences. Plain /4r /s
/or produces the best qualified output; /os, /4r /ot, /5r /otexan and /of+
profiles do not improve it.

Of 396 restored bytes, 267 are compiler generated, 129 remain conservatively
guarded (six complete-instruction guards, maximum 49 bytes), and no new
inline assembly is introduced. kread contributes 218 compiler / 43 guarded;
klseek 39 / 86; wrappers ten compiler bytes. Twelve changed/duplicate guard
preimages and six shifted data/call targets reject. All 56 regression tests
pass. Full windowless DOSBox Staging acceptance verifies 833,363 bytes and
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
including original LE loader/fixups; compiler exited, gameplay smoke skipped.

Registered pinned replacements: 1111 bytes;
remaining pinned object code: 320834.
Whole denominator remains 513920; compiler lower
bound 155712; guarded upper bound
32621; verified inline 2085.
Whole assembly upper bound including inline is
69.701121%. The legacy registered/standalone
ratio is 19.356142% and includes
new spans transferred from pinned objects; its denominator changes while
the whole-image denominator remains constant.

Previous checkpoint: 155,445 compiler bytes at active second 69,498 and
45.0 active hours projected. Current checkpoint: active second 70179;
using the measured baseline of 1,993 compiler bytes at active second 134,
cumulative linear extrapolation gives 45.3 active hours remaining.
Weekly usage 35%, outside the requested pause range. Parent bfb1237 CI
passed run 46949382992, attempt 1, build job 143706167570.
Evidence: work/cache-io-probe/source and OMF probes, profiles.log,
layouts.log, explicit.log, qualification-final.log, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json.
Continue compression/cache/engine restoration and reduction of guarded code.

### Build sprite-list management — 2026-12-02T19:52:40+00:00

Restore eight ENGINE object spans using Ken Silverman's ENGINE.C and packed
44-byte spritetype from the pinned NBlood/Redneck-Rampage-RE reference.
Keep upstream attribution and BUILDLIC.TXT.

| Routine | Logical address | Bytes | LE sites |
| --- | --- | --- | --- |
| insertsprite | 0x40d50 | 21 | 0 |
| insertspritesect | 0x40d65 | 190 | 13 |
| insertspritestat | 0x40e23 | 170 | 13 |
| deletesprite | 0x40ecd | 20 | 0 |
| deletespritesect | 0x40ee1 | 268 | 21 |
| deletespritestat | 0x40fed | 268 | 21 |
| changespritesect | 0x410f9 | 95 | 2 |
| changespritestat | 0x41158 | 95 | 2 |

Total 1,127 bytes / 72 LE sites. Both top-level insertion/deletion wrappers
compile directly (41 bytes). Insert helpers contribute 121 compiler bytes
each; deletion helpers 20 each; change helpers eight each. Total 339
compiler bytes and 788 conservatively guarded instruction bytes, in 22
guards with maximum 116. No inline assembly is added.

Preserve 1,024 sector/status lists, 4,096 sprites, signed short links,
free-list sentinels, mutation order, exact helper calls and public EAX-only
clobbers. The compiler must retain selected original DWORD loads whose high
half is the signed short value. Explicit C wide volatile reads preserve
those loads and their relocation bases; stores and short comparisons remain
16-bit. Preserve original shared return/error targets across span boundaries.
A sizeof assertion verifies the 44-byte packed descriptor. Base /4r /s /or
qualifies both wrappers, /ox is best for insert helpers, /4r /ot for deletion
helpers with explicit unlink/error tails, /5r /otexan for change helpers.
Large guarded regions remain, especially in deletion/change helpers; revisit
register allocation and branch layout rather than counting them as native C.

All 56 regression tests, 44 altered/duplicate preimages and eight shifted
data/call target negatives pass. Full windowless DOSBox Staging acceptance
verifies 833,363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
and original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered object replacements now cover 2238
bytes; remaining pinned object code 319707.
Whole denominator 513920, compiler lower bound
156051, guarded upper bound
33409, verified inline 2085.
Whole assembly upper bound including inline:
69.635157%. The registered/standalone
upper bound is 19.649560%; registering
object spans changes that denominator, while whole-image accounting stays
constant. Excluded C data and assembly-source bounds are unchanged.

Prior checkpoint: 155,712 compiler bytes at active second 70,179, ETA 45.3
active hours. Current active second 70989; cumulative projection from
1,993 compiler bytes at active second 134 gives 45.7 active hours
remaining. This includes probe time and excludes the requested pause.
Weekly usage at start of batch 35%, outside the requested pause range.
CI for fe3a618 passed run 46954563189 / attempt 1 / build 143725085697;
cache-removal ba74633 also passed run 46952622407 / build 143717938087.
Evidence: work/engine-sprite-lists-probe/original-rows.pkl, *-original.dis,
C/OMF probes, profiles.log, 386.py, typed-reads.py, layouts.py,
qualification-final.log, integrated-spans.pkl, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json.
Continue object restoration and reduction of guarded instruction regions.

### Sprite-list initializer — 2026-12-02T20:00:54+00:00

Restore initspritelists at 0x40c6e: 226 bytes / 14 LE sites inside ENGINE.
Adapt the pinned Ken Silverman ENGINE.C algorithm, retaining source and
BUILDLIC.TXT attribution. Preserve 1,024 sector/status heads, 4,096 sprites,
previous/next free-list links and -1 endpoints. EAX is the sole clobber.

The original increments the head/next array index before stores and links
through relocation bases two bytes before the arrays. Explicit before-array
aliases use indices 1..1024 or 1..4096, mapping exactly into the real arrays.
Sector/status field views bind at sprite+24/+26 with verified 44-byte stride.
A cached volatile short destination pointer keeps previous-link stores at
the original relocation base. Both packed sprite and field-view sizes are
asserted. No inline assembly is added.

Base /4r /s /or is best: 49 compiler bytes and 177 guarded bytes in six
complete-instruction guards (maximum 59). Ordinary aliases still fold the
previous-link base by two; volatile loop indices qualify but need 222
guarded bytes. A volatile old index needs 184; volatile previous stores
180; a cached volatile previous pointer reduces this to 177. Tested /os,
/4r /ot, /5r /otexan, /of+ and /ox profiles do not improve this result.
Further scheduling/register allocation work remains useful.

All 56 tests, 12 altered/duplicate preimage negatives and six independently
shifted alias/field targets reject as expected. Full windowless DOSBox
Staging acceptance verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered pinned replacements 2464 bytes;
remaining object code 319481. Whole
denominator 513920; compiler lower bound
156100; guarded upper bound 33586;
verified inline 2085. Whole assembly upper bound
including inline is 69.625623%.
The legacy registered/standalone upper bound is
19.717752% and its denominator
includes object spans transferred into the C inventory.

Previous checkpoint: 156,051 compiler bytes at active second 70,989,
projected 45.7 active hours. Current active second 71483; cumulative
linear projection from 1,993 compiler bytes at active second 134 gives
46.0 active hours remaining, excluding the requested pause. Weekly
usage 36%, outside the pause range. Previous 4a21bb9 passed CI run
46957192726, attempt 1, build job 143734715121.
Evidence: work/engine-sprite-init-probe/alias-initial.c, fields.py,
normal/old_volatile/index_volatile source/logs, stores.py, profiles.log,
separate_previous-base.log, integrated-spans.pkl, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json.
Next candidates lastwall, sectorofwall and loopnumofsector have frozen
369-byte / 13-LE-site probes in work/engine-wall-query-probe.

### Wall topology and sector queries — 2026-12-02T20:13:28+00:00

Restore lastwall (0x4309d, 86 bytes / 2 LE sites), sectorofwall (0x4dd29,
192 / 8), and loopnumofsector (0x50cce, 91 / 3), inside ENGINE. Adapt
Ken Silverman's ENGINE.C from pinned NBlood/Redneck-Rampage-RE revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353, retaining BUILDLIC.TXT attribution.

Preserve the 8,192-step last-wall bound and previous-element shortcut,
invalid wall return, adjacent-sector shortcut, binary/linear sector search,
and loop count based on backward point2 links. Lastwall/sectorofwall clobber
EAX only; loopnumofsector clobbers EAX and EDX, matching its original returns.
Assert 32-byte wall and 40-byte sector descriptors. Promoted short fields
and counts retain original DWORD reads and signed high-half extraction.
The lastwall previous-point2 view begins at wall-26 with stride 32 and is
used only when point>0, reading the previous wall's point2 exactly.

Explicit cold return/search tails reduce branch differences. Reorder the
two independent sector end-range field reads to match the original schedule;
addition is unchanged and neither read writes memory. Keep volatile wide
reads where necessary. The plain nonvolatile wide expressions in the loop
query retain every original fixup and reduce guards from 72 to 55 bytes.
All selected options are base /4r /s /or. Size/speed/frame/register-keyword/
local-order alternatives do not improve the selected qualified output.

Of 369 restored bytes / 13 LE sites, 131 are compiler generated: 42 lastwall,
53 sectorofwall and 36 loopnumofsector. Remaining 238 bytes are guarded in
16 complete-instruction regions, maximum 33. No inline assembly is added.
All 56 regression tests, 32 altered/duplicate guard-preimage negatives and
six shifted alias/data-target negatives pass. The final full windowless
DOSBox Staging rebuild verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered object replacements 2833 bytes;
remaining object code 319112. Whole
denominator 513920; compiler lower bound
156231; guarded upper bound 33824;
verified inline 2085. Whole assembly upper bound
including inline is 69.600132%.
Registered/standalone upper bound 19.802575%
uses a changing denominator as object spans transfer into the C inventory.

Previous checkpoint: 156,100 compiler bytes at active second 71,483,
ETA 46.0 active hours. Current active second 72237; cumulative linear
projection from 1,993 compiler bytes at active second 134 gives 46.4
active hours remaining, excluding the requested pause. Weekly usage 37%,
outside the pause range. Previous 9b26a91 passed CI run 46958764813,
attempt 1, build job 143740466243.
Evidence: work/engine-wall-query-probe/frozen source/OMF/expected bytes,
*-original.dis, profiles.log, layouts.log, sum-variants.log, nonvolatile.log,
batch-counts.json, update-loop.py, negative-guard-probes.log,
negative-targets.log, acceptance-final.log, attribution-final.json, checkpoint.json.
Next: apply the proven plain wide-load hypothesis to already restored sprite
routines in isolated work/engine-sprite-wide-opt-probe, then continue engine
restoration and guarded-layout reduction.

### Sprite placement, containment and sector updates — 2026-12-02T20:25:37+00:00

Restore four ENGINE routines from the pinned Ken Silverman ENGINE.C reference,
retaining NBlood/Redneck-Rampage-RE revision and BUILDLIC.TXT attribution.

| Routine | Address | Bytes | LE sites | Compiler bytes | Guarded bytes |
| --- | --- | --- | --- | --- | --- |
| setsprite | 0x40b6d | 118 | 5 | 75 | 43 |
| updatesector | 0x4500f | 202 | 5 | 43 | 159 |
| dragpoint | 0x42fe5 | 184 | 11 | 24 | 160 |
| inside | 0x3b442 | 186 | 6 | 80 | 106 |

New coverage totals 690 bytes / 27 LE sites and 222 compiler bytes. Preserve
sprite coordinate stores and sector-list changes, current/adjacent/fallback
sector searches, the bounded clockwise/counterclockwise point drag, and
inside's parity test with original low-32-bit cross products. Keep original
invalid-sector returns and no added geometry checks. Packed sector/wall/
sprite descriptors remain 40/32/44 bytes with compile-time size assertions.

Verify actual register contracts from original instructions: setsprite may
change EAX/EBX/ECX/EDX; updatesector, dragpoint and inside EAX/EBX/EDX.
Inside's pushed EAX/EDX values are stack arguments discarded at exit, not
restored registers. It preserves ECX, which updatesector relies on across
its calls. Lastwall and changespritesect retain EAX-only helper declarations.
Preserve original DWORD high-half reads, including setsprite's stack sector
temporary and the promoted sector/wall short fields. Plain nonvolatile
wide C reads reduce setsprite guards from 92 to 43 and inside from 174
to 106. Selected options: /5r /otexan setsprite; /4r /ot updatesector; /os
dragpoint; base /4r /s /or inside. Explicit cold tails and other tested
profiles do not improve these selected results. Large guarded branch and
register-layout regions remain and require further work.

Also integrate four qualified plain-wide-read improvements in existing
sprite list functions. Insert sector/status guards shrink 69->60 and 49->40;
delete sector/status guards 248->243 each. This transfers 28 guarded bytes
to compiler coverage. Their 896 bytes / 68 LE sites keep the same placement,
bindings, helper ABI and compiler flags; change helpers' regressing variants
are not selected. No inline assembly is added anywhere in this batch.

Net compiler increase 250. The new spans contain 468 guarded bytes in
16 guards, maximum 153. The four improved existing spans contain 586 guarded
bytes in 16 guards, maximum 60. All 56 tests, 64 altered/duplicate guard
preimages and 12 shifted data/call targets pass their checks. Full windowless
DOSBox Staging acceptance verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered object replacements 3523 bytes;
remaining object code 318422. Whole
denominator 513920; compiler lower bound
156481; guarded upper bound 34264;
verified inline 2085. Whole assembly upper bound
including inline is 69.551487%.
The registered/standalone upper bound is
19.957749%, with object spans
transferred into that inventory and no change to the whole denominator.

Previous checkpoint: 156,231 compiler bytes at active second 72,237,
ETA 46.4 active hours. Current active second 72965; cumulative linear
projection from 1,993 compiler bytes at active second 134 gives 46.8
active hours remaining, excluding the requested pause. Weekly usage 37%,
outside the pause range. Parent 88a73f7 passed CI run 46961163438, attempt 1,
build job 143749276735.
Evidence: work/engine-placement-probe/inside-original.dis and frozen
source/OMF/expected bytes, abi.py, profiles-initial.log, profiles.log,
layouts.log, qualification-final.log, integrated-spans.pkl, batch-counts.json,
negative-guard-probes.log, negative-targets.log, acceptance.log, attribution.json
and checkpoint.json; work/engine-sprite-wide-opt-probe/results.json,
qualified sources/OMFs/patches and negative-guard-probes.log. Next: animation
offsets (139-byte frozen candidate), larger engine/cache routines and reduction
of guarded layout regions.

### Grouped-file opening and tile animation — 2026-12-02T20:39:05+00:00

Restore kopen4load at 0x310bf (322 bytes / 14 LE sites) inside CACHE1D and
animateoffs at 0x40be3 (139 / 4) inside ENGINE. Adapt the pinned Ken Silverman
CACHE1D.C/ENGINE.C reference, retaining upstream revision and BUILDLIC.TXT
attribution. Both entries clobber EAX/EDX and preserve the other general
registers. The animation fakevar parameter is unused, as in the reference.

Kopen4load preserves 64-handle reverse allocation, native-file-first routing,
archive search order, searchfirst's group-zero behavior, case-table indices,
13-byte prefix comparison, group/file handle stores, zero positions and
original missing/fatal paths. Assert unsigned plain char for filename/table
indices. Keep stack-based variadic open/printf declarations, open mode
0x200|0 (observed in Deer), register-based exit(0), and the existing
fatal string at CACHE1D CONST+359. No string data is duplicated.
Original printf/open wrappers at 0x5ac04/0x61340 save EBX/EDX; printf's
formatter at 0x62aa0 saves ECX/ESI/EDI/EBP. Preserve the cached registers
used after open. Keep exit's original possible backedge in emitted code.

An ordinary reference body requires 292 guarded bytes. An explicit native
file tail reduces this to 242; explicit group/file/byte search phases reduce
it to 222. Selected base /4r /s /or yields 100 compiler bytes, eight guards,
maximum 133. Size/speed/frame, local-order, store-order and volatile flag
variants do not improve it. Keep the large layout guards visible for future
register-allocation and branch-scheduling work.

Animateoffs preserves the signed clock shift, low-six-bit frame count and
ping-pong/forward/backward modes with original signed remainder arithmetic.
Base /4r /s /or yields 76 compiler bytes, 63 guarded in five regions,
maximum 42; size/speed/frame/all profiles do not improve this result.
No inline assembly is added. Total new coverage 461 bytes / 18 LE sites,
176 compiler bytes and 285 guarded bytes in 13 regions.

All 56 regression tests, 26 altered/duplicate guard preimages and eight
shifted data/call targets pass their checks. Full windowless DOSBox Staging
acceptance verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered object replacements 3984 bytes;
remaining object code 317961. Whole
denominator 513920; compiler lower bound
156657; guarded upper bound 34549;
verified inline 2085. Whole assembly upper bound
including inline is 69.517240%.
Registered/standalone upper bound 20.056236%
includes transferred object spans; the whole denominator remains unchanged.

Previous checkpoint: 156,481 compiler bytes at active second 72,965,
ETA 46.8 active hours. Current active second 73774; cumulative linear
projection from 1,993 compiler bytes at active second 134 gives 47.3
active hours remaining, excluding the requested pause. Weekly usage 38%,
outside the pause range. Parent bd37032 passed CI run 46963486483, attempt 1,
build job 143757783291.
Evidence: work/cache-open-probe/original fixups/bytes/disassembly, source.py,
helper ABI disassemblies, profiles.log, layouts.log, phases.log,
qualification-final.log, integrated-spans.pkl, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json;
work/engine-animation-probe/source/OMF/qualified patches and negative logs.
Next: 541-byte initgroupfile, frozen with original fixups, signature checks,
allocation/error paths and its failed-open group-count behavior in
work/cache-group-init-probe; continue other engine/cache routines and guards.

### Grouped-file archive initialization — 2026-12-02T20:51:10+00:00

Restore initgroupfile at 0x30e54: 541 bytes / 31 LE sites inside CACHE1D.
Adapt the pinned Ken Silverman CACHE1D.C reference, retaining upstream
revision and BUILDLIC.TXT attribution. Public ABI clobbers EAX only.

Preserve the four-group cap, stack-based open(filename,0x202,0x100),
16-byte header read, twelve KenSilverman signature bytes, signed 32-bit
entry count, directory/offset allocations, entry+12 filename terminators,
cumulative offsets and final offset entry. Invalid signatures close the
file, set its sentinel and return -1. Preserve the original group-count
increment when native open fails. Allocation-failure paths keep their
original continuation if the exit helper returns. Use original native
read/close/allocator/printf/exit interfaces and bind the fatal memory string
to CACHE1D CONST+315 instead of emitting new string data.

The ordinary reference body under /os yielded only 17 compiler bytes.
Moving successful initialization to an explicit cold block, with the early
count increment/return before it, resolves the strict groupfil return-target
mapping issue and yields 67 compiler bytes. Explicit directory/error phases
raise that to 308. Retaining original parenthesized allocation assignment
and test expressions yields the selected 386 compiler bytes / 155 guarded
bytes in ten complete-instruction guards, maximum 22. Base /4r /s /or is
best; size/speed/frame/all profiles and other tested layouts do not improve
it. No inline assembly is added. Keep the guarded regions visible for
further scheduling/register-allocation work.

All 56 regression tests, 20 altered/duplicate guard preimages and all 13
shifted external data/call targets pass their checks. Full windowless DOSBox
Staging acceptance verifies 833,363 bytes and SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered object replacements 4525 bytes;
remaining object code 317420. Whole
denominator 513920; compiler lower bound
157043; guarded upper bound 34704;
verified inline 2085. Whole assembly upper bound
including inline is 69.442131%.
Registered/standalone upper bound 20.079898%
uses the changing inventory of transferred object spans; the whole
denominator remains unchanged.

Previous checkpoint: 156,657 compiler bytes at active second 73,774,
ETA 47.3 active hours. Current active second 74499; cumulative linear
projection from 1,993 compiler bytes at active second 134 gives 47.5
active hours remaining, excluding the requested pause. Weekly usage 39%,
outside the pause range. Parent d88f4bb passed CI run 46966046519, attempt 1,
build job 143767147498.
Evidence: work/cache-group-init-probe/reference-body.c and original bytes/
fixups/disassembly, profiles-initial.log, layouts.log, phases.log,
phases_old_assignment-base.log, profiles.log, qualification-final.log,
integrated-spans.pkl, negative-guard-probes.log, negative-targets.log,
acceptance.log, attribution.json and checkpoint.json. Next: remaining cache
allocation/LZW/file transfer routines, other pinned engine/library code and
reduction of existing guards. Completion remains unproven.

### Cache allocation and strict primitive attribution - 2026-12-02T21:31:39+00:00

Restore allocache at 0x3085c, 879 bytes / 44 LE sites inside CACHE1D.
Adapt Ken Silverman's pinned CACHE1D.C/PRAGMAS.H with upstream revision and
BUILDLIC.TXT attribution. Preserve 16-byte request rounding, unsigned size
comparison, zero-lock rejection, backward best-candidate selection, weighted
lock cost, locked-block cutoff, eviction/free-handle order, forward overlapping
compaction, leftover/free-block merging and the 9216-descriptor capacity checks.
Keep original continuations after diagnostics. Public clobbers EAX/EBX/EDX;
ECX/ESI/EDI/EBP stay preserved. Descriptor size remains 12 bytes. Original
format/error strings are bound to CACHE1D CONST rather than duplicated.

Select base /4r /s /or with explicit C allocation/error phases. The accepted
span contains 161 compiler bytes, 655 guarded assembly bytes in 17 regions
(maximum 281), and 63 verified inline bytes: two for signed high multiplication
and 61 for the reference alignment-aware forward copy. The source/ABI/opcode
and guard-map attribution checks fail closed if either primitive or its
placement changes. Both primitives are disjoint from all guards. The ADD ESI
at 0x204 is compiler-generated; copy instructions start at 0x206. Eight new
regression tests cover boundaries, altered opcodes, ABI changes, extra calls,
extra assembly bodies, changed guard maps and missing guards.

Pure-C signed high-product arithmetic passes 100196 host input pairs but
causes worse compiler scheduling/frame output. Across explicit-phase variants,
guarded bytes are 810 with multiply plus C byte copy, 739 with multiply plus
C descriptor copies, 655 with both reference primitives, 817 with all-C
arithmetic and copy, and 725 with C arithmetic plus reference copy. Earlier
ordinary layouts/profiles were also worse. A bulk memcpy candidate yielding
712 guarded bytes is explicitly rejected because source/destination may
overlap. Legal per-entry memcpy with zero-shift skip yields 775 guarded bytes.
Keep the selected reference copy until a better defined C form qualifies.

All 64 regression tests, 34 altered/duplicate guard preimages and 15 shifted
external targets pass. Full windowless DOSBox Staging acceptance verifies
833363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.
Registered object replacements now 5404 bytes; remaining pinned code 316541.
Whole denominator 513920; compiler lower bound 157204; guarded upper bound
35359; verified inline 2148; uncertain inline-containing bytes 56. Whole
assembly upper bound including inline is 69.410803%.

Previous checkpoint: 157043 compiler bytes at active second 74499, ETA 47.5
active hours. Current active second 76871; cumulative linear projection
from 1993 compiler bytes at active second 134 gives 49.0 active hours
remaining, excluding the requested pause. This is a rough throughput estimate
for the entire goal, including unresolved engine/library code and guards.
Weekly usage 42%, outside the requested pause range. Parent e21d793 passed
CI run 46968448146 attempt 1, build job 143775968604.
Evidence: work/cache-allocation-probe sources/frozen rows and bytes,
combinations.log, nonoverlapping-entry-copy.log, rejected-overlap-memcpy.txt,
high-product-test.log, integrated-spans.pkl, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json.
Next: remaining cache/LZW/file transfers, other pinned engine/library code
and reduction of existing guards. Completion remains unproven.

### LZW dictionary search and expansion C restoration - 2026-12-02T21:48:17+00:00

Restore compress at 0x31ae0 (558 bytes / 10 LE sites) and uncompress at
0x31d0e (363 / 9), inside CACHE1D: 921 bytes / 19 sites. Adapt pinned Ken
Silverman CACHE1D.C, preserving upstream revision and BUILDLIC.TXT attribution.
Both public entries clobber EAX/EBX/EDX and preserve ECX/ESI/EDI/EBP. Require
32-bit long and 16-bit short. Preserve dictionary initialization, signed
short links, variable-width code masks/correction, final code emission,
compressed/raw headers, bit-count cutoffs and original padded copy lengths.

Explicit C search/record/compressed-result phases improve compression from
534 guarded bytes in the earlier intrinsic baseline to 494. A short prefix
assignment/test improves this to 459, and explicit byte-offset dictionary
addressing yields the selected 447 guarded / 111 compiler bytes, in 18 guards
(maximum 62). C memset intrinsics clear the dictionary/output; there are no
source assembly bodies. Size/speed profiles and cached prefix/sibling pointer
variants are worse. Unsigned-byte wrapping gives 449 guarded; explicit fallback
copy layout ties 447. Select base /4r /s /or.

Decompression's prior pure-C baseline /ox gives 284 guarded bytes. Reading the
signed header count from the high half of its original DWORD gives 275.
Explicit decode/expand/raw-copy/shorten/output phases initially give 297 at
base; a shared return alone worsens this to 308. Adding the explicit reverse
output loop selects base /4r /s /or at 242 guarded / 121 compiler bytes, in
12 guards (maximum 48). Offset expansion and other tested layouts/profiles
are worse. The forward DWORD copy stays C, preserving overlapping-copy order
and the padded word count rather than replacing it with bulk memcpy.

All 64 regression tests, 60 changed/duplicate guard preimages and six shifted
external dictionary targets pass. A separate host differential check compares
reference and candidate compression/decompression plus round trips in 180
cases: six patterns and 30 lengths from 1 to 16384. Use unsigned char and
32-bit long/16-bit short; only widen explicit pointer-to-integer casts for
the host's 64-bit pointers. This supplements the authoritative Watcom gate.
Full windowless DOSBox Staging acceptance verifies 833363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered pinned replacements now 6325 bytes; remaining object code 315620.
Whole denominator 513920; compiler lower bound 157436; guarded upper bound
36048; verified inline 2148; uncertain inline-containing bytes 56. Whole
assembly upper bound including inline is 69.365660%.
Previous checkpoint: 157204 compiler bytes at active second 76871, ETA 49.0
active hours. Current active second 77866; cumulative linear projection
from 1993 compiler bytes at active second 134 gives 49.5 active hours
remaining for the entire goal, excluding the requested pause. Weekly usage
42%, outside the pause range. Parent 35bf01c passed CI run 46975340686,
attempt 1, build job 143801070015.
Evidence: work/cache-lzw-phases-probe sources/OMFs and frozen payloads,
phases.log, extra.log, pointers.log, host-test.log, negative-guard-probes.log,
negative-targets.log, acceptance.log, attribution.json and checkpoint.json.
Next CACHE1D scope: kdfread, dfread, dfwrite and reportandexit (1990 bytes).
The remaining engine/library objects and existing guards also remain in scope;
completion remains unproven.

### Shared-tail cache file transfers in C - 2026-12-02T22:06:50+00:00

Restore kdfread (0x313f1, 537 bytes), dfread (0x3160a, 555) and dfwrite
(0x31835, 683) together as cache_transfers: 1775 bytes / 92 LE sites.
Keep all three entries in one C translation unit because the two readers
branch to the writer's original unlock/return tail. Preserve their original
entry bytes and public EAX/EBX/ECX/EDX clobbers. Compare native fread/fwrite
prologues before declaring their four-register clobbers; these are register
interfaces, not stack-based stdio calls. allocache/kread/compress/uncompress
retain their established EAX/EBX/EDX contracts.

Adapt pinned Ken Silverman CACHE1D.C with revision/license attribution.
Keep five buffers and their allocation sizes, lock transitions 200 to 1,
the readers' distinct lock addresses, and the writer's original use of
lock[0] for all allocations. Preserve unsigned size/count comparisons,
oversized-record normalization, initial transfer even at zero count,
signed 16-bit block lengths, delta addition/subtraction, block boundaries,
read/write ordering and final partial-block flush. All initial copies use
forward C loops. No inline assembly is added.

Ordinary C at base /4r /s /or guards 1763 bytes; /ox gives 1732 and /os
1773. Moving reader allocation/normalization/refill and delta paths into
explicit phases reduces base guards to 1497. The equivalent writer phases
reduce this to the selected 1276 in 20 regions (maximum 168): 499 compiler
bytes. /ox and /os guard 1369/1412. First-flush expression variants tie;
volatile spill/length/explicit-pointer and reference-copy alternatives do
not improve the selected result. Keep shared-tail scheduling/frame/guard
work visible; a C source file alone does not make its guarded bytes C.

All 64 regression tests, 40 changed/duplicate guard preimages and 12 shifted
external targets pass. Host differential checks pass 60 writer streams and
120 file/archive-reader round trips across four patterns and 15 size/count
pairs, including zero count, block boundaries and record sizes above 16384.
Compare output bytes, decoded bytes, allocation lock addresses, I/O call
counts and final positions. Host adaptations preserve unsigned char and
32-bit sizes/longs, widening only the allocation-handle write for host
pointers; actual Watcom output is checked by the production acceptance gate.

The first compiler run terminated at its three-minute execution limit;
confirm its process exited and keep acceptance-timeout.log. With unchanged
sources the retry passes full windowless DOSBox Staging acceptance:
833363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered pinned replacements now 8100 bytes; remaining object code 313845.
Whole denominator 513920; compiler lower bound 157935; guarded upper bound
37324; verified inline 2148; uncertain inline-containing bytes 56. Whole
assembly upper bound including inline is 69.268563%.
Previous checkpoint: 157436 compiler bytes at active second 77866, ETA 49.5
active hours. Current active second 78962; cumulative linear projection
from 1993 compiler bytes at active second 134 gives 50.0 active hours
remaining for the entire goal, excluding the requested pause. Weekly usage
43%, outside the pause range. Parent 0903610 passed CI run 46978341838,
attempt 1, build job 143812081769.
Evidence: work/cache-transfer-probe original bytes/disassemblies, source/
OMF/frozen qualification rows, cache_transfers-*-*.log, alternatives.log,
spill-layouts.log, write-phases.log, host-test.log, integrated-spans.pkl,
negative-guard-probes.log, negative-targets.log, acceptance.log, attribution.json
and checkpoint.json. Next: 215-byte reportandexit, existing cache guards,
remaining engine/library objects. Completion remains unproven.

### Cache diagnostics C source and complete CACHE1D registration - 2026-12-02T22:18:59+00:00

Restore reportandexit at 0x30d7d, 215 bytes / 15 LE sites. Adapt pinned Ken
Silverman CACHE1D.C with revision and BUILDLIC.TXT attribution. Keep the
12-byte cache descriptor, original formatting and error strings bound to
CONST, signed descriptor iteration, unsigned lock promotion, length sum,
text-mode request and exit(0). Public clobber is EAX only; printf is stack
cdecl and EAX-only; the exit helper is register-based and EAX-only.
Preserve the branch to initgroupfile's shared register-restore tail if the
exit helper returns; do not mark the helper as nonreturning to simplify code.

Explicit test/summary/entry C phases with /od select 39 compiler bytes and
174 guarded bytes in five intervals (maximum 79), plus the two-byte BIOS
INT 10 at original offset 0xd. Keep the mode argument setup in C. Strict
attribution pins the instruction body/ABI, helper call count, opcode position
and complete guard maps; the interrupt lies outside every guard. Six new
regression tests reject changed ABI/opcodes, extra assembly/calls, moved
instructions, changed guards/masks and missing guards.

Ordinary/phase base /4r /s /or guards 200 bytes; /os gives 211. Reversed
initialization yields 196, while /od preserves the original broad layout
with 174 despite different stack/register allocation. Reenabling reorder,
loop or intrinsic passes after /od ties 174; speed/size restore the worse
optimized layout. Explicit register hints, loop/control forms and volatile
count do not improve it. Cached descriptor pointers and /ox violate strict
field-target identity and are rejected. /or- and /ol- are unsupported by the
pinned compiler; do not treat them as valid optimization profiles. Keep the
remaining counter-register/loop-layout mismatch visible for future reduction.

All 70 regression tests, ten guard preimage negatives, 13 shifted targets and
20 host reference-output/mode/exit cases pass. Host cases cover descriptor
counts -1/0/1/3/17 and lock values 0/1/200/255, including a returning exit
stub. Widen host descriptor pointers and remove only its 12-byte layout
assertion; actual descriptor layout and instructions are checked by Watcom.
Full windowless DOSBox Staging acceptance verifies 833363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

All 5754 CACHE1D code bytes now lie in 15 registered C intervals: 1899
compiler bytes, 3788 guarded assembly bytes and 67 verified inline bytes.
Registration of the complete module does not mean its guards are C. The
whole-image gate still verifies the pinned object and all original coverage.
Registered pinned replacements now 8315 bytes; remaining object code 313630.
Whole denominator 513920; compiler lower bound 157974; guarded upper bound
37498; verified inline 2150; uncertain inline-containing bytes 56. Whole
assembly upper bound including inline is 69.260974%.

Previous checkpoint: 157935 compiler bytes at active second 78962, ETA 50.0
active hours. Current active second 79694; cumulative linear projection
from 1993 compiler bytes at active second 134 gives 50.4 active hours
remaining for the entire goal, excluding the requested pause. Weekly usage
44%, outside the pause range. Parent 03b04ac passed CI run 46981617758,
attempt 1, build job 143823959113.
Evidence: work/cache-report-probe frozen original bytes/fields and CONST,
source/OMF rows, phases.log, register-layouts.log, optimizer-passes.log,
control-forms.log, host-test.log, negative logs, acceptance.log,
attribution.json and checkpoint.json. Next engine inventory is frozen in
work/engine-next-probe/remaining-publics.txt. Cache guards, engine/library
objects and hardware boundaries remain in scope; completion is unproven.

### Engine collision, generator, queue reset and cleanup C helpers - 2026-12-02T22:34:07+00:00

Restore clipinsidebox (0x3ac11, 248 bytes), clipinsideboxline (0x3ad09, 229),
krand (0x46fa0, 20), flushperms (0x47f72, 17) and uninitengine (0x3a1f0,
192): 706 bytes / 18 LE sites inside ENGINE. Adapt pinned Ken Silverman
ENGINE.C with revision and BUILDLIC.TXT attribution. No inline assembly.

Both collision helpers retain AABB rejection order, front/back tests and
0/1/2 results with target 32-bit arithmetic. Keep 32-byte wall layout and
original signed high-half DWORD read of point2. Wall-box uses /5r /otexan:
37 compiler / 211 guarded bytes in six guards (max 63). Plain base source
guards 220; original wide field read gives 217; speed gives 211. Explicit
products/phases and volatile products do not improve it. Line-box explicit
product/front/back phases with /ox give 65 compiler / 164 guarded bytes in
six guards (max 98), versus 212 ordinary base and 198 ordinary /ox. Unsigned
multiplication for the three exposed products ties the selected result.
Other phase/volatile layouts are worse. Retained native instructions still
have to match the original bytes regardless of the selected CPU profile.

krand is exactly 20 compiler bytes: unsigned 32-bit recurrence modulo 2^32
and high-half result. flushperms is exactly 17 compiler bytes: clear both
32-bit queue positions and preserve all registers (empty public clobber set).
Both select base /4r /s /or, without any code guards.

uninitengine selects base explicit video/screen/palette phases: 92 compiler /
100 guarded bytes in six guards (max 46), versus 179 guarded ordinary source.
Preserve conditional video teardown, open art-file close, stereo disable,
translucency/picture frees, screen ownership behavior, all 256 palette slots
and pointer clearing. Public clobber is EAX only. Inspect uninitvesa/setstereo
save/restore conventions before narrowing their helper clobbers to EAX;
keep kclose and the established kfree wrapper EAX-only too. Do not free
cache-owned screen storage merely because its pointer is nonzero. The
uninitvesa standalone probe guards 31/32 bytes and remains unintegrated.

All 70 regression tests, 36 changed/duplicate guard preimages and 16 shifted
targets pass. Host differential checks pass 100000 paired wall/line collision
cases (77508 zero, 13568 front, 8924 back), including degenerate/boundary and
wrapping arithmetic cases; 576 cleanup state/call-order combinations;
100000 generator steps against a 64-bit modulo reference; and queue reset.
Host uses unsigned char, 32-bit long and -fwrapv/-fno-strict-aliasing for the
pinned target arithmetic/memory model; widen only cleanup pointers naturally
on the host. Full windowless DOSBox Staging acceptance verifies 833363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Registered pinned replacements now 9021 bytes; remaining object code 312924.
Whole denominator 513920; compiler lower bound 158205; guarded upper bound
37973; verified inline 2150; uncertain inline-containing bytes 56. Whole
assembly upper bound including inline is 69.216026%.
Previous checkpoint: 157974 compiler bytes at active second 79694, ETA 50.4
active hours. Current active second 80588; cumulative linear projection
from 1993 compiler bytes at active second 134 gives 50.9 active hours
remaining for the entire goal, excluding the requested pause. Weekly usage
45%, outside the pause range. Parent 3d62c9b passed CI run 46983754105,
attempt 1, build job 143831705250.
Evidence: work/engine-helper-probe sources/frozen rows and disassemblies,
phases.log, layouts.log, wide-products.log, cpu-video.log, unsigned-products.log,
host-collision.log, host-state.log, negative logs, acceptance.log,
attribution.json and checkpoint.json. Next: engine board I/O/color helpers,
other pinned objects and existing guards. Completion remains unproven.

### Engine board loading and saving in verified C - 2026-12-02T22:56:24+00:00

Restore loadboard at 0x39535 (483 bytes / 15 LE sites) and saveboard at
0x39718 (388 / 12), totaling 871 bytes / 27 sites. Adapt pinned Ken Silverman
ENGINE.C with revision and BUILDLIC.TXT attribution. Preserve 40-byte sectors,
32-byte walls and 44-byte sprites, signed 16-bit counts and slots, native
header/payload field order, bitmap clears, sprite-list initialization and
reconstruction, player-sector update and linked status-list serialization.
Do not write inactive sprites or change per-record I/O granularity.

Preserve the trailing filename byte 255 marker and its removal before group
open, the full promoted 0/1 search flag, failed-open mapversion reset to 7,
version-7 acceptance and original unsupported-version return without closing
the handle. The caller-view board_open_group alias passes its full register
flag while the pinned kopen4load consumes DL. Save open remains stack cdecl
with flags 0x261 and mode 0x80. Both public entries clobber EAX/EBX/ECX/EDX.
Inspect native helpers: strlen/open/close preserve other general registers;
write preserves ECX/ESI/EDI/EBP but clobbers EAX/EBX/EDX. The initial EAX-only
write hypothesis is explicitly superseded; no such candidate was integrated.

Original DWORD high-half views of packed count and sprite fields resolve
strict field-target mismatches in ordinary source. With corrected helper
ABIs, the loader guards 251 bytes; explicit promoted group-open flag reduces
that to the selected 199 in ten guards (max 76), 284 compiler bytes. Full
phase/cold-marker, local short-word and explicit sprite-address variants are
worse. Saver corrected ordinary C guards 126 bytes; count/write list phases
give 123, and spelling out the original 44-byte sprite address arithmetic
gives the selected 68 in five guards (max 24), 320 compiler bytes. Both use
base /4r /s /or; tested size/speed/all profiles do not improve the selection.
Use C memset intrinsics for bitmap clears. No inline assembly is added.

All 70 regression tests, 30 changed/duplicate guard preimages and 27 shifted
external targets pass. Host differential comparisons pass 21 writer and 98
loader stream/state/I/O-trace scenarios. Cover 0/1/2/17/256/1025/4096 active
sprites, linked status ordering, successful handles 3/63 and failed opens,
filename markers, supported version 7 and unsupported 6/8, byte-exact streams,
bitmap/state/list effects and native open flags. The host models adjacent
short-count storage explicitly and retains 32-bit long, unsigned char and
packed wire sizes. No game/DOSBox gameplay smoke is run.
Full windowless DOSBox Staging acceptance verifies 833363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including original LE loader/fixups. Compiler process exited.

Registered pinned replacements now 9892 bytes; remaining object code 312053.
Whole denominator 513920; compiler lower bound 158809; guarded upper bound
38240; verified inline 2150; uncertain inline-containing bytes 56. Whole
assembly upper bound including inline is 69.098498%.
Previous checkpoint: 158205 compiler bytes at active second 80588, ETA 50.9
active hours. Current active second 81876; cumulative linear projection
from 1993 compiler bytes at active second 134 gives 51.4 active hours
remaining for the entire goal, excluding the requested pause. Weekly usage
46%, outside the pause range. Parent 7f47208 passed CI run 46986328604,
attempt 1, build job 143840953648.
Evidence: work/engine-board-probe sources/frozen rows/disassemblies,
corrected-abi.log, load-layouts.log, locals-save-layouts.log,
load-byte-layouts.log, superseded-write-abi.txt, host-test.log, native helper
ABI dumps, negative logs, acceptance.log, attribution.json and checkpoint.json.

Native helper audit follow-up: read_ and lseek_ also clobber EAX/EBX/EDX.
The current cache_read/cache_lseek declarations in initgroupfile/kread/klseek
and seek_scores in load_best_scores/save_best_scores require requalification
with accurate clobber sets. Existing read_scores/write_scores/mc_io_read are
already declared correctly. The rebuilt image remains original byte for byte;
correct source contracts and reduce their guards next. Evidence is frozen in
native-io-callers.json, read-abi-full.dis and close-abi-full.dis (lseek starts
after the five-byte close thunk). Engine/color/library and other guarded
restoration remain in scope; completion is unproven.

### Accurate native I/O register contracts and regression coverage - 2026-12-02T23:20:44+00:00

Correct 14 read/seek declarations in 13 C sources, including unused copies
of the shared score declarations. Native read_ (0x615b2), lseek_ (0x616b2)
and write_ (0x61c43) may change EAX/EBX/EDX and preserve ECX/ESI/EDI/EBP.
The earlier EAX-only cache_read/cache_lseek/seek_scores declarations were
incomplete. Keep the existing accurate read_scores/write_scores/mc_io_read
contracts and verified EAX-only open/close/strlen interfaces.

A controlled two-call compiler probe is 25 bytes with the narrow EAX-only
seek declaration and 29 with the observed clobbers. The latter reloads both
outgoing zero arguments in EBX/EDX before the second call. This demonstrates
why these declarations must describe the actual helper rather than merely
fit a current caller's live values. Neither probe is production code.

Requalify initgroupfile, kread, klseek, save_best_scores and load_best_scores
using their current profiles. All five existing guard specifications remain
identical: 155/43/86/0/35 guarded bytes respectively. Alternative cold-return,
shared-result, score else/public-declaration and profile layouts do not
reduce these guards. Integrate only the contract corrections, leaving
algorithms, profiles, registration and all code/fixup guards unchanged.
There is no measured assembly reduction in this batch.

Add two regression checks against native symbol bindings and copied foreign
declarations, preventing narrower or inconsistent register contracts from
returning. All 72 tests, 38 changed/duplicate guard preimages and 55 shifted
targets pass. Full windowless DOSBox Staging acceptance verifies 833363 bytes,
SHA-256 6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including original LE loader/fixups. Compiler exited; gameplay smoke skipped.

Attribution is exactly equal to the preceding board checkpoint: compiler
lower bound 158809, guarded upper bound 38240, verified inline 2150,
uncertain inline-containing 56, registered pinned replacements 9892,
remaining pinned code 312053, whole denominator 513920. Whole assembly upper
bound including inline remains 69.098498%.
Previous checkpoint: active second 81876, ETA 51.4 active hours. Current
active second 83322; cumulative linear projection from 1993 compiler
bytes at active second 134 gives 52.3 active hours remaining for the
entire goal, excluding the requested pause. Weekly usage 47%, outside the
pause range. Parent 8044879 passed CI run 46989964560, attempt 1, build job
143853946594.
Evidence: work/native-io-abi-probe frozen original rows/disassemblies,
changed-declarations.json, current.log, layouts.log, clobber-microprobe.log,
negative logs, acceptance.log, attribution.json and checkpoint.json;
native ABI evidence and caller audit remain in work/engine-board-probe.
Next: engine fast-color lookup, table/palette loading, remaining pinned
objects and guard reduction. Completion remains unproven.

### Palette lookup initialization and nearest color in verified C - 2026-12-02T23:32:47+00:00

Restore initfastcolorlookup at 0x4a65b (484 bytes / 23 LE sites) and
getclosestcol at 0x4a83f (491 / 19), totaling 975 bytes / 42 sites.
Adapt Ken Silverman's ENGINE.C from pinned NBlood/Redneck-Rampage-RE
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353 with upstream/license attribution.
Preserve weighted symmetric distance tables, 8-cell grid addressing with
border offset 73, 125-byte occupancy and 1000-byte head arrays, unsigned
palette/head bytes, signed long next links, reverse palette insertion,
27-neighbor scan with swapped slots 13/26, strict distance comparisons and
descending exhaustive fallback. Public entries preserve ECX/ESI/EDI/EBP.
Use void for the initializer and ordinary C memset for its two buffer clears;
use a side-effect-free C minimum expression instead of a runtime call.

Select /os for initializer: 45 compiler bytes and 439 guarded in eight ranges
(max 163). Base guards 444; /3r guards 467. /ox and speed/frame variants
fail strict relocation identity after reassociation of distance-table
addresses; reject them without changing qualification. Select /5r /otexan
for lookup: 96 compiler bytes and 395 guarded in ten ranges (max 74).
Base guards 398, /ox 430, /os 480, /3r 445, frame 454. Explicit minimum
locals give 432-467 guarded and do not improve selection. The original
inline buffer-clear instructions remain conservatively guarded assembly;
no inline assembly is added. Net compiler increase is 141 bytes.

Host checks pass 32 palette/table initializations and 131072 queries against
both the source reference and an independent all-256-colors weighted-distance
oracle. Check exact returned index against reference (including ties), RGB
corners, uniform black/white palettes, zero weights, standard 30/59/11 and
random weights/palettes. Both nearby-grid and exhaustive fallback paths run.
Host uses 32-bit long, unsigned char, wrapping arithmetic and independent
reference/candidate global storage. All 72 regression tests, 36 altered or
duplicate guard preimages and 19 shifted external targets pass.
Full windowless DOSBox Staging acceptance passes at 833363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including the original loader and LE fixups. Compiler process has exited.
No gameplay smoke is run.

Whole denominator 513920; compiler lower bound 158950; guarded upper bound
39074; verified inline 2150; uncertain inline-containing bytes 56; assembly
source upper bound 2612; remaining pinned code 311078. Registered pinned
replacements total 10867. Whole assembly upper bound including inline is
69.071062%, down from 69.098498%.
Previous acceptance: active second 83322, 158809 compiler bytes, ETA 52.3
active hours. Current active second 84148; cumulative linear projection from
1993 compiler bytes at active second 134 gives 52.8 active hours
remaining for the entire goal, excluding the explicit pause. Weekly usage
49%, outside the pause range. Parent 528bcd90 passed CI run 46993824672,
attempt 1, build job 143867689999. Entire-goal completion remains unproven.
Evidence: work/engine-color-probe frozen spans/rows/disassemblies, selected
sources and profile logs, host-test.c/log, negative logs, acceptance.log,
attribution.json and checkpoint.json.

### Engine table and palette loading in verified C - 2026-12-02T23:42:47+00:00

Restore loadtables at 0x3989c (225 bytes / 11 LE sites) and loadpalette at
0x3997d (584 / 31), totaling 809 bytes / 42 sites. Adapt pinned Ken Silverman
ENGINE.C from NBlood/Redneck-Rampage-RE 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353
with attribution and BUILDLIC.TXT reference. Preserve loaded flags and early
returns, table initialization before failed open, all original file read
sizes/order, radar-angle mirroring, malloc/cache fallbacks and permanent lock,
renderer update calls, palette-count high-half DWORD loads, global palette
state, color-table initialization and special mode-6 grayscale/translucence.
Both public entries preserve all general registers except EAX.

Use an ordinary unsigned 32-bit quotient/remainder decomposition for
(2048<<30)/(i+2048), avoiding a new inline assembly division. The mode-6
scaled product uses ordinary C: unsigned palette bytes bound dist to 0..2550
and multiplier to 0..32, so signed 32-bit multiplication is exact. The original
IDIV/IMUL/SHRD instruction sequences remain conservatively guarded assembly.
No inline assembly is added. Verify literal path targets in original object-3
data. Native initksqrt preserves EBX/ECX/EDX/ESI/EDI through shared epilogue
0x39993 inside loadpalette; preserve that reachable interior entry. Renderer
setpalookupaddress/fixtransluscence preserve every register and retain their
two relative LE relocations to object 4 offsets 320/1344. The scratch qualifier
uses LE kind-8 identities for these calls, rather than interpreting zero disk
displacements as local calls. Production relocation verification is unchanged.

Select base /4r /s /or for tables: 122 compiler bytes, 103 guarded in three
ranges (max 58). /os gives 172 guarded; /3r ties base. /ox and speed/frame
profiles shift the radarang target by two bytes and fail strict qualification.
Select /ox for palette: 247 compiler bytes, 337 guarded in five ranges
(max 221). Base/size/speed/frame/386 give 380/356/367/356/395 guarded.
Net compiler increase 369 bytes.

All 72 regression tests, 16 altered/duplicate guard negatives and 30 shifted
targets pass. Host tests pass 18 table state/I/O scenarios and all 2048
reciprocal values against a 64-bit oracle, plus 720 full palette state,
I/O/allocation/renderer traces: loaded/unloaded, failed/successful handles,
counts 0/1/32/64/256, all four malloc outcomes, sparse palette slots and video
modes 1/6/255. Check all 84183 scaled-product inputs against signed 64-bit
arithmetic. Host storage explicitly models the adjacent short count and uses
32-bit long, unsigned char and wrapping arithmetic. Full windowless DOSBox
Staging acceptance passes: 833363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including loader and LE fixups. Compiler exited; no gameplay smoke run.

Whole denominator 513920; compiler lower bound 159319; guarded upper bound
39514; verified inline 2150; uncertain inline-containing bytes 56; assembly
source upper bound 2612; remaining pinned code 310269. Registered pinned
replacements total 11676. Whole assembly upper bound including inline is
68.999261%, down from 69.071062%.
Previous acceptance: 158950 compiler bytes at active second 84148, ETA 52.8
active hours. Current active second 84752; cumulative projection from 1993
compiler bytes at active second 134 gives 53.0 active hours remaining for
the entire goal, excluding explicit pause. Weekly usage 49%, outside pause
range. Parent 2b86b00 passed CI run 46995644482, attempt 1, job 143874162272.
Evidence: work/engine-palette-io-probe frozen rows/disassemblies, source and
profile logs, abi-and-path-audit.json, host-test.c/log, negative logs,
acceptance.log, attribution.json and checkpoint.json. Goal remains incomplete.

### Tile loading and permanent allocation in verified C - 2026-12-02T23:52:51+00:00

Restore loadtile at 0x3a5f3 (380 bytes / 25 LE sites) and
allocatepermanenttile at 0x3a76f (204 / 12), totaling 584 bytes / 37 sites.
Adapt pinned Ken Silverman ENGINE.C from NBlood/Redneck-Rampage-RE revision
4109fb04260eaaddf9ccfcd5ef42bcd355b5f353 with attribution/BUILDLIC.TXT reference.
Preserve Deer's 9216-tile bound, signed dimensions, byte file numbers,
filename digits, failed-open continuation, debug printing, cache reuse and
locks 199/255, relative seek, timer callback order, final position update,
short size truncation and two-nibble power-of-two encoding. Use original
high-half DWORD views for loaded short dimensions. Preserve loadtile's
shared return entry 0x39992. Verify timer helper's shared epilogue 0x11fa5
restores EBP/EBX/ECX/EDX/ESI/EDI. Loadtile modifies EAX; allocation modifies
EAX/EBX/EDX. No inline assembly added.

Select base /4r /s /or for both. Loader: 109 compiler bytes, 271 guarded in
11 ranges (max 97). Size/speed/frame/386 profiles guard 303/281/339/287;
/ox ties base. Allocation: original loop guards 123; checking pow2long[j]
before the j<=1 exit matches native comparison order and reduces to 107 in
four ranges (max 57), 97 compiler bytes. This remains within the valid
pow2long array and preserves j's minimum 1. Ordered speed/frame candidates
fail strict target identity; ordered /3r guards 175. Net C increase 206 bytes.

Pass 3456 host tile state/I/O/cache/callback cases and 1710 permanent-tile
state/allocation/size-encoding cases. Cover signed/out-of-range indices,
zero and negative dimensions (including positive products of two negatives),
large dimensions and wrapping products, file switches, failed/successful
opens, cache hits/misses, debug output, relative seeks and callback mutations
that test later global reloads. Host keeps 32-bit long/unsigned char and
explicit adjacent short storage. Stub I/O records synthetic 32-bit buffer
addresses without dereferencing them. All 72 regression tests, 30 altered/
duplicate guards and 27 shifted targets pass. Full windowless DOSBox Staging
acceptance verifies 833363 bytes, SHA-256
6b72d5979d5fb308079f79707ffb3c3a59f43615fd875f6ed8b3bc4b8e462298,
including original loader/LE fixups. Compiler exited; no gameplay smoke run.

Whole denominator 513920; compiler lower bound 159525;
guarded upper bound 39892; verified inline 2150;
uncertain inline-containing bytes 56; assembly source upper bound 2612;
remaining pinned code 309685; registered
pinned replacements 12260. Whole assembly upper
bound including inline 68.959177%, down from 68.999261%.
Previous checkpoint: 159319 compiler bytes at active second 84752, ETA 53.0
active hours. Current active second 85378; cumulative whole-goal projection
from 1993 compiler bytes at active second 134 gives 53.3 active hours,
excluding explicit pauses. Weekly usage 50%, outside the limit pause range.
Parent 2855140 passed CI run 46997129929, attempt 1, job 143879471477.
User requested wrap-up and pause during acceptance; finish this batch and CI,
then pause without starting another restoration. Completion remains unproven.
Evidence: work/engine-tile-probe frozen rows/disassemblies, source/profile
logs, abi-and-path-audit.json, host-test.c/log, negative logs, acceptance.log,
attribution.json and checkpoint.json.
