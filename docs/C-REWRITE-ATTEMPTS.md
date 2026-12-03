# Restoration research notes

This retry index records reusable findings and unresolved constraints.
Source and [verifier metadata](../tools/verify_control.py) define current flags,
bindings and guards; scratch paths refer to ignored local evidence. Follow the
[documentation rules](../AGENTS.md#documentation-rules) and keep current coverage
and ETA in [restoration status](C-RESTORATION-PROGRESS.md).

## Reusable compiler and verifier findings

- `B` means Watcom 10.5 `/4r /s /or`; `P` adds `/of+ /5r /otexan /zp1`.
  Check production overrides: ENGINE often prefers B; `/os` helps MemCheck
  and prevents constant hoisting in A's mode setters.
  P did not remove guards in `code_5d8cc`, `get_inc_angle` or `code_629c5`.
- Pinned Watcom rejects `long long`, `__int64`, `__inline`, `_inline`, `/ob`,
  `/or-` and `/ol-`. Static helpers can remain out of line even with `/oe=100`.
  Ordinary 32-bit decompositions can model bounded wide arithmetic; qualify
  their generated code separately.
- Plain `char` is unsigned; `long`/`int` are 32-bit, but swapping their source
  declarations can still change output. B return-only int variants in getangle,
  drawmasks and loadpics leave CODE/fixups/externals identical
  (`work/engine-return-type-probe/`). Match narrow formals/results: AX-only
  results must not become full-EAX Boolean values. E1121 can indicate a result
  type/register mismatch. Bare `#pragma aux` can reset cdecl/Pascal conventions;
  preserve them explicitly. ES in the attempted clobber list was rejected.
- Derive clobbers from native save/restore paths, including shared epilogues.
  Do not infer them from argument count. Empty register identities emit no
  instructions but still need accurate widths/clobbers. Extra constraints or
  blanket volatility often worsen allocation; retain only measured benefits.
- Optimized short reads commonly load a DWORD at `field-2`, then SAR 16.
  A clean short load changes the LE target. Explicit wide views can retain it;
  test ordinary and volatile forms in the whole routine. Small load probes do
  not predict full-function allocation. Preserve native short stores elsewhere.
- Intrinsic memset/memcpy can emit shorter word/byte templates than reference
  clear/copy pragmas. CPU and `/oi` variants did not recover FIFO clears;
  `__STOSD` and `.stosd` aliases stayed external calls. A C loop may be scalar.
  Preserve forward-copy overlap and padded counts; bulk memcpy is not a valid
  substitute when ranges overlap.
- `/or` shares returns across functions. Keep shared compilation units or use
  verified discarded context with frozen hashes/public placements/fixups.
  Never move reachable interior entries or label the whole source span pure C
  merely because its remaining assembly is held in guards.
- Match complete instructions and full fixup identities/addends. Guards must
  stay unique after earlier replacements; detect overlapping occurrences with
  `find(pattern, first+1)`, not `bytes.count`. Frame permutations need exact
  instruction occurrence counts. Explicit operand copies/folds require the
  original complete identity, not just the same eventual address.
- Object-1 offsets are relative to `0x10000`; distinguish them from logical
  addresses. Cross-object E8 calls have zero disk displacements and kind-8 LE
  targets: do not classify them as local calls. Verify table bases, every case
  target and original alignment before splitting; NASM listing fixup bytes can
  confuse label extraction. CODE is a tuple: confirm imported registration and
  pinned-byte transfer, since a hash pass can still be using the old object.
- Guard qualification does not validate semantic names or a transplanted
  algorithm. Audit Deer behavior independently. Preserve original oddities,
  debug metadata, callback order and continuations after fatal helpers that
  can return. Do not run a generic whitespace formatter over C literals/comments.

## ABI and layout reference

| Interface/layout | Confirmed detail |
| --- | --- |
| Native read/lseek/write | Modify EAX/EBX/EDX; preserve ECX/ESI/EDI/EBP. Narrow declarations can reuse stale outgoing arguments (two-call probe: 25 vs correct 29 bytes). |
| Native open/close/strlen; printer `0x5ac04`; formatter `0x5d8cc` | EAX-only clobber. Preserve stack cdecl for open/variadic calls. Do not apply this to unrelated debug wrappers or stdio helpers. |
| Native strcpy `0x61e18` | EAX return and EDX clobber; restores destination EAX and saves ECX, leaving other general registers unchanged. |
| Checked memcpy `0x61e3b` | EAX-only clobber: restores source/size after tracing; raw backend preserves EDX/EBX, trace leave restores other registers. |
| Engine containment/sector update | inside/updatesector modify EAX/EBX/EDX; setsprite also ECX. kopen4load modifies EAX/EDX. |
| Renderer palette setters | setpalookupaddress/fixtransluscence preserve all general registers; object 4 offsets 320/1344. |
| Deer records | Player 1,571 (`0x623`), sprite 44, sector 40, wall 32, hit state 71, input 10 bytes. Check actual member offsets in production types. |
| Packed metadata | Sound record 13 bytes (count +9); score slot 15 bytes although copy writes four score bytes plus three initials. |
| DPMI | Registers 28, segments 12, memory info 48 bytes. FP_SEG uses original far-pointer pragma, not direct __segment casts. |
| MemCheck | Descriptor 22 bytes, stack reservation 24; filename/line +14/+18. Register snapshot 48 bytes; volatile EFLAGS member only. |

## Game, configuration and sound

- **Early diagnostics** (`code_5d849`, `code_5d8a9`, `code_88d83`,
  `code_5d8cc`, `code_629c5`, `code_88e27`, `code_88da6`, `code_75f93`):
  remaining guards cover Boolean expansion, direct memory pushes, save/restore,
  segment values, immediate stores and scheduling. Preserve Pascal argument
  order and cdecl cleanup sharing. `code_629c5` starts after a 16-byte data
  prefix. `code_75f93` needs early returns and native DS-to-EAX width;
  binding nheapwal as an absolute offset added an erroneous `0x10000`.
- **Interpolation/configuration**: upstream assignment order and P removed
  early registration/sector-predicate guards. Config defaults needed the
  measured packed aggregate; early short drafts were superseded. Mouse,
  joystick and gamepad retain only independent setup-order guards. Setup reader
  needs LOAD_SCRIPT EAX-only and destination/source append-extension order;
  writer needs original aim-byte lifetime. Evidence: `work/read-setup-probe/`;
  early details also live in source/commit history.
- **get_inc_angle**: short EAX/EDX parameters, int EAX result. Full-width
  formals or production speed flags alone do not recover BH/EBX masking.
  Accepted guards retain that allocation; changing return to short gives E1121.
- **Sound panning**: P leaves EDX distance-copy/ECX traversal differences.
  Divider, angle ABI and empty EDX identities did not remove them; isolate
  temporary-distance lifetime next. `work/sound-control-probe/`.
- **Playback sound**: compute pitch difference/absolute value in 32 bits before
  narrowing. FX callback is unsigned long; an int declaration changes output.
  abs/labs, qualifiers and identities did not recover the saved pitch-start
  lifetime. `work/play-sound-probe/`.
- **Positional sound**: explicit EAX-only klabs contract avoids GS saves and
  restores frame size; pointer/volatile pitch probes were worse. Remaining
  targets are AX/DX pitch loads, EDX index and single owner-count read. Preserve
  original CX pitch reuse before visibility/angle work. `work/xyz-sound-probe/`.
- **Level/player reset**: reset_stats uses zero locals and empty AH/BL/ECX
  constraints rather than scalar immediate stores. resetprestat's extra zero
  constraints spill. prelevel uses volatile mode at EBP-24 and only an ESI
  player-index identity; memset templates remain guarded. `work/player-reset-probe/`,
  `work/prelevel-probe/`, `work/level-init-probe/`.
- **Entry/cache helpers**: cacheit needs AX-to-AX tile arguments, not EAX-to-AX;
  preserve duplicated overlay guard. enterlevel needs nested if/else, EBX
  connection index, normal-path *7 vs error-path *8 filename indexing.
  clearfifo CPU/intrinsic experiments did not reproduce original clears.
  `work/level-cache-probe/`, `work/entry-state-probe/`, `work/fifo-probe/`.
- **Remaps/player spawn**: read_game_file modifies three caller registers,
  make_lookup four. debug_copy must allow ECX modification; narrower exact
  lists broke resetpspritevars allocation. `work/entry-helpers-probe/`,
  `work/player-spawn-probe/`.
- **Display/view**: fog needs signed-char RGB; text shade stays plain char.
  Inventory returns short. get_zs_of_slope's first formal is full-width.
  tics retains a ten-byte independent print-setup guard; flags/barrier/pointer
  identities did not help. Chase-camera int/long/local-order/register probes
  failed to remove 15 frame-slot differences. `work/bridge-probe/`,
  `work/display-probe/`, `work/view-probe/`.
- **EGS/spawn/animation**: EGS caller is int insert_sprite(int,int), modify
  EAX/ECX/EDX. Spawn's local short j=source declared last fixes stack slots;
  SI/self-ABI hints regress. Animation needs separate short daang, cstat's sign
  bit and slope-based shadow filter; remaining guards are frame displacements.
  `work/spawn-probe/`, `work/animation-probe/`.
- **Startup/main/playback**: retain unused argc/argv formals in defaults,
  three CONTROL_Startup arguments and original readiness loop. Main needs
  volatile clock/keys and only argv-in-ESI identity. Playback's foundemo=0
  belongs inside RECHECK after pub/pus setup; outside it loop optimization
  deletes demo branches. A void copy interface changes allocation.
  `work/startup-probe/`, `work/main-probe/`, `work/playback-probe/`.
- **Prediction/tick**: short get_angle result plus empty AX-to-EAX identity
  retains angle 0..2047; int/unsigned/cast alternatives differ. Keep short
  locals first; all 24 permutations failed to remove residual frame guards.
  do_move_things is now Deer-adapted (old upstream-transplant rejection is
  superseded): preserve toggle byte, hunting callbacks and process_input at
  `0x2a0f0`; copy helper's EAX preservation matters. `work/predict-probe/`,
  `work/tick-probe/`.
- **Lexer/vertical movement**: P resolved old get_global_z draft failures;
  its two extra historical bytes were alignment. translate_number needs long
  i/l. get_label needs unsigned-char results and flattened pointer sum; static
  helpers/identities did not remove its last ADD-register guard.
  `work/lexer-probe/`.
- **Steering/movement/collision**: WindDir is long; unsigned division is an
  invalid negative-velocity shortcut. Actor movement needs a shared sector
  trace tail and short DI/DI classification identity (AX result has undefined
  upper bits). This reduces guards to 1,217; 24 local permutations and broad
  volatility did not help. wall_normal requires X/Y snapshot order;
  random_spot still has six frame-slot differences. Preserve original pointer
  comparisons and sector-as-Z call. `work/actor-move-probe/`,
  `work/actor-move-final/`, `work/diagnostics-probe/`.
- **Hunting audio/input**: keep gunfire fallthrough, sound-99's read of
  sound_sizes[98] and ambient bound >500. AX/DX/BX identities must be narrow;
  full-width constraints add extensions. Static footstep classifiers stay
  out of line; volatile saved-next index and separate aliases improve lifetime.
  Sound loader needs count-before-list and list_si(list)+1. Hidden key action
  is not population randomization. Initializer keeps deletion zero across
  calls and volatile width/repeat stack homes; forcing status invariants grows
  output. `work/hunt-audio-probe/`.
- **Exit/text/overlay**: shutdown needs volatile final text read, not ESI-only
  hints. Text entry needs volatile keys and keypad Enter index 104. Overlay
  consumes display_weapon(short view_player), not a pointer. Invented clobbers
  were worse. `work/exit-overlay-probe/`.

## Networking, menus and script execution

- **Shared networking returns**: quit_wait owns `0x11fa5`, also reached by
  get_packets and sample_and_send_input. Keep gametext/gametext2 together for
  the same optimizer sharing reason. `work/packet-probe/`, `work/text-probe/`.
- **Input timer**: isolated C changes shared exits. A frozen 680-byte discarded
  context retains near branches; original klabs/ksgn pragmas recover the body.
  Extraction validates nine return operands and all prefix metadata. Pure C
  copy/abs and a 32-byte prefix alone did not qualify. `work/input-timer-probe/`.
- **Packet receiver**: /d1 did nothing; /d2 adds debug fixups/GS saves. Volatile
  other/length and counter-order probes worsened output. Production freezes a
  140-byte context, applies counted complete-instruction frame permutations,
  then 732 bytes of scheduling guards; seven copy expansions remain inline.
  Reduce those frame/lifetime costs next. `work/receiver-final-probe/`.
- **Menu helpers/dispatcher**: promote shade/palette/tile arguments; narrow
  angle only. Volatile keys/clock restore input/reset order. Keep per-case
  locals rather than one shared tile/angle slot. Dispatcher keeps 494 guarded
  instruction bytes plus separately verified tables. `work/menu-helper-probe/`,
  `work/menus-probe/`.
- **Menu animation**: DX identities must wrap both raw RNG and full expressions
  to stop byte narrowing. Preserve clock lifetimes; trigger helper actually
  returns ambient sound result, not a key predicate. Two setup/store guards
  remain. `work/menu-main-probe/`.
- **Script loading/parser**: preserve warning/error polling's opposite polarity,
  diagnostic source lines, RRRA copy tests, no-op opcode 122 and 147-keyword/
  34-startup-setting selection. printf EAX-only removed most differences;
  startup loop still has 195 register-permutation guard bytes. Extra CX/ESI
  hints regress. `work/script-parser-probe/`, `work/command-parser-probe/`.
- **Runtime interpreter**: frozen 56-byte helper precedes six tables; extraction
  rebases 185 internal operands (179 cases, six table bases). Keep guards
  within opcode handlers; do not balance missing loads against unrelated
  handlers. Volatile pointer aliases can disable conditional-helper inlining;
  /oe=100 does not restore it. Explicit identity-checked copies recover CSE'd
  loads; current 4,007 instruction guard bytes remain a reduction target.
  `work/runtime-execute-probe/`.
- **Actor helpers/map**: rotation helper uses EAX/EDX/ECX/EBX plus promoted
  stack angle. move_actors needs a sectnum local before tests. Overhead map
  includes Deer's extra status-1 loop and unusual picnum-as-sprite-index reads;
  twelve full-width draw arguments plus three-long coordinate struct reduced
  guards 3,404 -> 3,130. Local renaming/int substitutions did not help.
  `work/actor-update-probe/`, `work/actor-movers-probe/`, `work/map-sector-probe/`.
- **Player input/movement**: getinput keeps helper context, delayed bits store,
  volatile sneak declared first and long/short mulscale9 formals. Long/long
  changes sine fixup bases. Movement ksgn formal must be signed char: long
  changed byte-load targets and inflated guards 1,440 -> 2,412. Preserve Deer
  health/shield, jump threshold, callbacks and both sector checks.
  `work/player-input-probe/`, `work/player-move-probe/`.

## Hunting and runtime support

- **Trophies/scope**: direct sprite indexing preserves field relocation targets;
  caching pointers loses them. key translator needs volatile last_scan.
  Summary keeps independent returns: else-if merges original drawing calls.
  `work/trophy-probe/`, `work/trophy-display-probe/`.
- **Weapons/tracks**: reload writes frame.next (+16), not duration. Keep
  unsigned rifle vs signed shotgun sector backups, all nine pellet cases,
  pistol RNG mask 0x2000 and bow equal-state return. Explicit shotgun X/Y
  lowers guards; volatile rifle parameters regress. Snow head is status 801
  (DWORD operand +2), not 800; volatile creation stores preserve order.
  `work/hunt-actions-probe/`, `work/hunt-weapons-probe/`, `work/hunt-tracks-probe/`.
- **World/projectiles/map**: keep unwrapped wind tests, unsigned timers and
  constant boar tile with redundant level test. Wide/pointer formals change
  original targets. Stepwise score arithmetic helps; volatile arrows/score
  regress. Arrow notice target is `0x5a250`, not `0x59304`. Direct map wall
  coordinates reduce guards 902 -> 623; pointer loops change targets. Signed
  short abs must preserve -32768. `work/hunt-world-probe/`,
  `work/hunt-projectiles-probe/`, `work/hunt-map-hit-probe/`.
- **Feedback/bait/mirrors**: draw_kill_info needs ordinary kill_icon for the
  original high-half read; other dead reads remain volatile. Feedback uses
  seven distinct aliases for nine source calls to retain seven emitted calls;
  one or nine aliases merge/add calls. Staged bait distance sums help; wind
  stays in memory with high-byte masking. Deer mirrors floor tile 7059, not
  upstream's wall mirror path. `work/hunt-status-probe/`, `work/hunt-bait-probe/`.
- **CD/DPMI**: preserve size+16 rounding, EDX free selector, MSCDEX drive in
  request ECX/version in EBX. Callback offset `0x4a2f0` means logical `0x5a2f0`.
  int386 preserves ECX; pointer-segment identity modifies none. Audit semantics
  separately from guarded qualification. `work/hunt-mirror-cd-probe/`.
- **Handle store/tree**: private pool did not match the pinned source search.
  Packed layouts 300/252/6; blocks 2048 bytes, owner +240, free link +8,
  capacity 2024/record_size. Keep context tails `0x8a1d1`, `0x8a3f9`, `0x8a98e`,
  negative search slots, split 54 and 24/30, widths 2/3, depth limit 5 and
  left-merge parent restoration/right-sibling preference. Int-wide search and
  cached-node variants regress; path pointers with short indexing improve
  shift guards 60 -> 48. Search/deletion remain heavily guarded.
  `work/handle-runtime-probe/`, `work/handle-storage-probe/`,
  `work/handle-mutation-probe/`.
- **MemCheck diagnostics/heap/tree**: use Pascal auxiliary convention, original
  far pointers and zero-argument context builder `0x6398f`; preceding pushes
  belong to the enclosing variadic call. Preserve unsigned range/overflow,
  signed overlap, zero-length exceptions, -6 sentinel and callback order.
  Search Heap/Permit Code Writes are DATA `0xd430`/`0x14860`; reversing their
  names hid a semantic error. Whole-snapshot volatility adds MOV/PUSH pairs;
  only EFLAGS needs it. Byte operation locals and volatile operation-name
  parameters regress. `work/memcheck-settings-probe/`,
  `work/memcheck-trace-probe/`, `work/memcheck-heap-probe/`,
  `work/memcheck-tree-probe/`, `work/memcheck-register-probe/`.
- **MemCheck residuals/metrics**: mc_log_detail (15 bytes) enters frame
  `0x81745`; mc_slow_active (37) shares `0x6211c/0x620fa`; mc_tree_first (14)
  cannot substitute a near helper call for its short tail. Keep these until a
  context solution qualifies. Metrics need explicit local disabled Boolean to
  preserve SETE/MOVZX/TEST and table targets; combined flag test shifts targets
  eight bytes. Compatibility realloc `0x88ebf` differs from `0x73e4d` for
  foreign pointers; volatile pointer parameters help its stack homes. calloc
  keeps modulo product; operation name has far ABI and 19-character cap.
  `work/memcheck-report-probe/`, `work/memcheck-compat-probe/`,
  `work/memcheck-metric-probe/`.
- **Config chooser**: `/of+ /5r /otexan` matches directly where
  `/of+ /os` needs 315 guarded bytes. Keep
  numfiles=0 and unentered menu/cleanup paths. `work/config-select-probe/`.

## CACHE1D and ENGINE

- **Cache core/I/O**: explicit cold paths improve agecache/kfilelength/kclose.
  kread's reversed local order/native tail gives 43 guarded bytes; klseek's
  unsigned whence branches give 86. Preserve invalid-whence/missing-file
  behavior. Corrected native read/seek clobbers requalified existing guards
  unchanged; score-header copies were corrected too. Cold-return/shared-result
  and score profiles offered no improvement. `work/cache-core-probe/`,
  `work/cache-io-probe/`, `work/native-io-abi-probe/`.
- **suckcache/allocache**: descriptor is 12 bytes. Keep suckcache's oversized
  DWORD forward-copy count. Its C loop needs 301 guarded bytes vs 280 with
  original REP helper. allocache pure C high-product model passes arithmetic
  checks but guards 817 vs selected 655; bulk memcpy's 712-guard result is
  invalid for overlap, legal per-entry memcpy needs 775. Retain forward copy
  and original failure continuations. `work/cache-next-probe/`,
  `work/cache-allocation-probe/`.
- **Archive open/init**: kopen4load keeps 64 handles, unsigned case bytes,
  13-byte prefix comparison, flag 0x200 and exit(0). Explicit file/group phases
  reduce guards to 222. initgroupfile counts failed opens, flags 0x202/0x100,
  signature/truncation and cumulative offsets. Moving initialization after
  count/return and parenthesized allocation tests reduces guards to 155;
  changing fatal-helper continuations is invalid. `work/cache-open-probe/`,
  `work/cache-group-init-probe/`.
- **LZW**: selected B compress/uncompress guards 447/242. Short prefix
  assignment/test plus dictionary byte offsets beat cached prefix/sibling
  pointers. Decoder needs high-half header read, explicit reverse output and
  shared return. Preserve raw/compressed headers, mask correction, padded
  forward DWORD copy, bit stopping and ECX preservation. Initial inline REP
  experiments were worse and were not integrated. `work/cache-lzw-phases-probe/`.
- **Transfers/report**: kdfread/dfread/dfwrite stay together for writer unlock
  tail. Explicit allocation/refill/delta phases reduce guards 1763 -> 1276;
  /ox and /os are worse. Writer uses lock[0] for all allocations; readers use
  distinct locks. Preserve initial zero-count processing. reportandexit /od
  reduces guards 200 -> 174 and must preserve continuation if exit returns.
  `work/cache-transfer-probe/`, `work/cache-report-probe/`.
- **Sprite lists/init**: wide comparisons and normal narrow stores preserve
  target identity. Initialization uses head/next aliases at array-2 only for
  indices 1..length; volatile short destination pointer retains previous-link
  bases. Plain reads improve inserts/deletes but regress change helpers.
  `work/engine-sprite-lists-probe/`, `work/engine-sprite-init-probe/`,
  `work/engine-sprite-wide-opt-probe/`.
- **Walls/placement**: wide high-half reads preserve point2/sector targets.
  Explicit search tails/field-read order help lastwall/sectorofwall; plain
  wide reads help loopnumofsector, setsprite and inside. Bit-field views,
  extra cold tails and broad profile probes did not improve the selected
  output. `work/engine-wall-query-probe/`, `work/engine-wide-load-research/`,
  `work/engine-placement-probe/`.
- **Collision/cleanup**: clipinsidebox/line need original wide point2 reads
  and unsigned product ties; explicit front/back phases help. uninitengine
  keeps native open-resource conditions/order; uninitvesa C probe still needs
  31/32 guarded bytes and was not integrated. `work/engine-helper-probe/`.
- **Board I/O**: preserve byte-255 filename marker, promoted group-open flag,
  mapversion=7 on open failure and unsupported-version return without close.
  Packed count/sprite high-half views and explicit 44-byte writer addressing
  reduce guards to 199/68 under B. Local-short/cold-marker layouts were worse.
  Save opens cdecl with flags 0x261/mode 0x80. `work/engine-board-probe/`.
- **Palette search**: initializer /os guards 439; getclosestcol /5r /otexan
  guards 395. Explicit minimum locals regress; fast initializer profiles
  reassociate distance-table targets and fail qualification. Keep unsigned
  palette/head bytes, signed next links, border offset 73 and swapped neighbor
  slots 13/26. `work/engine-color-probe/`.
- **Table/palette loaders**: tables B guards 103; palette /ox guards 337.
  Speed/frame tables shift radarang targets by two bytes. Ordinary quotient/
  remainder decomposition models scaled division; bounded dist 0..2550 and
  multiplier 0..32 permits C scaled product. Keep initksqrt return entry
  `0x39993` and both object-4 palette calls. `work/engine-palette-io-probe/`.
- **Tile load/allocation**: B guards 271/107. Allocation comparison-first loop
  reduces 123 -> 107 without indexing outside pow2long. Ordered speed/frame
  variants change targets and are rejected. Preserve bound 9216, signed size
  loads, failed-open continuation, timer callbacks, locks 199/255, short size
  truncation and shared return `0x39992`. `work/engine-tile-probe/`.
- **Tile view/rotation**: selected B / `/ox` / `/5r /otexan` retain
  386/300/180 guarded bytes in setviewtotile/setviewback/squarerotatetile;
  ordinary C swaps preserve the native word snapshot and store order.
  An instruction-free post-copy clobber boundary reduces view-switch guards
  403 -> 386; size-type changes, broad profiles and volatile rotation locals
  do not improve the selections.
  Next isolate copy setup and rotation stack lifetimes rather than adding
  inline primitives; evidence: `work/engine-tile-view-probe/`.
- **Palette generation/brightness**: B with explicit signed-byte views and
  a word divisor qualifies makepalookup at 709 guarded bytes; brightness B
  retains 219, with ordinary bounded C scale arithmetic in both.
  Treating every count read as wide loses the divisor target; phase/clamp,
  volatility and speed profiles do not improve compiler credit, and reference
  scale primitives add inline bytes without a net gain.
  Next isolate palette loop/frame lifetimes and brightness output-address
  scheduling; evidence: `work/engine-palette-build-probe/`.
- **Renderer clears/pixels**: preserve alignment-dependent byte/word/DWORD
  fill patterns for arbitrary colors, mode-1 fallthrough to mode 2, and
  page/timer order; getpixel matches directly with an empty EDI address identity.
  Scalar loops guard 379/194 bytes versus reference primitives at 321/193;
  the selected 246 inline bytes are already inside those guards and must be
  reclassified once, with pinned primitive/guard contracts.
  Next target scalar fill register lifetimes and plotpixel's remaining
  24-byte setup guard; evidence: `work/engine-clear-probe/`.
- **Wall reordering**: B retains 144 compiler bytes and 542 guarded in
  setfirstwall, preserving checked copy calls, scratch-wall staging and paired
  nextwall repairs.
  Volatile loop locals and widened parameter reads regress; `/ox` reassociates
  point2 addresses by one 32-byte record and fails target identity.
  Next isolate the cold copy-loop layout and stack slots; evidence including
  the checked-copy ABI audit: `work/engine-wall-order-probe/`.
- **View setup/aspect**: B with reference divscale32/divscale16/scale primitives
  qualifies setview with 155 guarded bytes and setaspect without guards;
  the 44 inline math bytes are disjoint from guards and remain assembly.
  Software two-word C division/product models preserve valid signed results
  but need 371/91 guarded bytes (size profiles 364/90), while the speed profile
  shifts setview array targets and fails relocation identity.
  Next isolate viewport clipping-loop layout and the early return before
  revisiting scalar math; evidence: `work/engine-view-setup-probe/`.
- **Slope height/alignment**: preserve signed high-half packed-field loads and
  shared getter returns at `0x4def0` / `0x4557a`; B retains 450 compiler bytes
  across the five routines.
  Fully C math yields 88 compiler bytes and C square root alone yields 71;
  size/speed profiles regress, while the reference primitives retain 313 inline
  bytes, including 40 already covered by guards that must be counted once.
  Next isolate getter frames and cold-branch layout before retrying arithmetic;
  evidence: `work/engine-slope-probe/`.
- **Math tables/angles**: B retains 179 compiler bytes in getangle/ksqrt/initksqrt;
  preserve signed high-half radarang reads, unsigned square-root table shifts,
  native division faults and initksqrt's shared return at `0x39993`.
  Scalar arithmetic, square-root word stores and size/debug/speed profiles lose
  compiler credit; an empty EBX return boundary yields 49 compiler bytes in
  getangle versus 52 with the reference absolute-value contract.
  Next isolate angle boolean-branch lowering and square-root initializer loop
  state; evidence: `work/engine-math-probe/`.
- **Tile copying/neighbor lookup**: B retains 42/80 compiler bytes and 322/121
  guarded bytes in copytilepiece/nextsectorneighborz without inline assembly;
  preserve dimensions cached before loads, column-major overlap order,
  transparent byte 255 and strict neighbor-height bounds with first-tie selection.
  Volatile copy indices/dimensions and a factored neighbor branch regress, as do
  size/speed profiles.
  Next isolate tile-copy stack lifetimes and neighbor cold-branch scheduling;
  evidence: `work/engine-tile-copy-probe/`.
- **Masked sprite sorting**: preserve equal-depth/status passes and owner-hole
  compaction; C swaps and word mask-count tests retain 96 compiler bytes in drawmasks, while a two-word C
  predicate retains 23 in spritewallfront versus 11 with its multiply primitive.
  Volatile indices, register-bound swaps and size profiles regress in drawmasks;
  conservative call clobbers, count promotion and broader packed-field views do
  not shrink its 1,437-byte guard, and drawing helpers share the verified restore
  tail at `0x39992`.
  Next isolate sorter frame and branch lifetimes;
  evidence: `work/engine-mask-sort-probe/`.
- **ART initialization**: a wide short-counter view and cold ART-read block
  retain 116 compiler bytes with two inline clear bytes; preserve first-missing
  file termination, bad-version return without close, allocation retries and
  16-byte cache alignment.
  The straight-line body and intrinsic memset retain only 53/26 compiler bytes;
  native strcpy advances EDX (see ABI reference), and ENGINE/CACHE1D cache-size
  globals are distinct.
  Next isolate file/cache stack lifetimes;
  evidence: `work/engine-art-init-probe/`.
- **Visibility/wall ordering**: preserve cansee's same-position sector test and
  strict portal-height bounds, wallfront's collinear/straddling `-1`/`-2` cases,
  and bunchfront's first-overlap selection.
  Native math plus a cold same-position return retain 44/192/74 compiler bytes;
  full C arithmetic retains only 16/56 in the first two, while forced casts,
  volatile counters and bunch size/speed profiles regress.
  Next isolate cansee's 561-byte frame/branch guard and wallfront allocation;
  evidence: `work/engine-visibility-probe/`.
- **2D line/text rendering**: preserve palette-mapped line colors, clipped
  exclusive endpoints, wide clip-limit loads, fontsize-dependent glyph shifts
  and negative-background transparency.
  Full C line arithmetic/stores and alternative register lifetimes regress;
  text cursor constraints, fixed font extents and cold foreground blocks do not
  improve the selected speed profile.
  Next isolate frame/branch lifetimes; evidence: `work/engine-2d-draw-probe/`.
- **Polygon scan conversion**: preserve preclipped vertices, 21-node halves,
  paired minima, decremented right edges and texture steps on empty rows.
  C arithmetic, profiles and broader clobbers do not help; min/max functions
  stay external with `/oi`, while declaration order/extents leave CODE/fixups
  unchanged.
  Speed shifts dotp2's target by four bytes; next isolate node-loop lifetimes,
  using `work/engine-polygon-probe/` and `work/engine-polygon-intrinsic-probe/`.
- **Overhead-map grid**: preserve the VGA latch read, low-length-byte stores
  and unconditional first four-row group (counts below four underflow);
  horizontal Y multiplication wraps at 32 bits, unlike the six mulscale14 sites.
  Register-bound C writes and C color setup replace two assembly primitives;
  full C arithmetic, size/speed profiles and wide grid-level views do not improve
  total assembly attribution.
  Next isolate grid-level and stack lifetimes; evidence: `work/engine-grid-probe/`.
- **Polygon clipping**: each clipstat mask group clips both axes, and p2 stores
  as well as loads use a `p2-2` relocation; preserve that alias with the
  pre-incremented store and instruction-free counter identity.
  Full C arithmetic, size/speed profiles and a cold rejection tail do not reduce
  total assembly.
  Next isolate pass-local lifetimes; evidence: `work/engine-clip-probe/`.
- **Renderer shift setup**: keep `setuphlineasm4+2` writable by sethlinesizes
  and retain x86 five-bit shifts. Byte formals, delayed calculations and an EDX
  identity reduce guards; profiles and union/bitfield merges do not.
  Retry count/frame encoding: `work/asm-shift-setup-probe/`.
- **Sprite/slope setup**: retain live raster fragments after sprite setup RETs
  and slope's signed-integer-to-float FPU rounding. Delayed temporaries and an
  EDI identity recover stores; profiles and packed-byte helpers leave slope
  guards. Retry mask registers: `work/asm-init-probe/`.
- **Packed drawing state**: columns retain index high bits after byte loads,
  draw count+1 pixels and require paired translucency mode bytes; slope palette
  and counter bytes feed later phase carries. RAM reads help opaque columns and
  `/os` helps paired slopes; byte overlays/rotate intrinsics regress or tie.
  Retry palette/index/carry lifetimes: `work/asm-column-probe/` and
  `work/asm-paired-slope-probe/`.
- **Slab grouping**: aligned column groups include a width-zero byte path;
  exact boundaries return the end pointer, otherwise the last packed color.
  Low-byte packing helps; RAM reads tie, register bindings regress and an EBP
  result fails E1122. Retry saved phase/row lifetimes: `work/asm-slab-probe/`.
- **Stretch counters**: a zero low counter byte adds 256 groups; fractional steps
  have zero low bits, so a separate counter preserves borrows. Separate counting
  plus byte packing beats packed-phase counters and profiles.
  Retry pointer/borrow lifetimes: `work/asm-stretch-probe/`.
