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
