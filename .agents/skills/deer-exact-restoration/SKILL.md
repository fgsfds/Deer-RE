---
name: deer-exact-restoration
description: Replace Deer-RE assembly spans with C using pinned Watcom 10.5 and verify the complete DOS executable and its LE relocations.
---

# Exact C rewrite

For independent compiler or ABI work, see the [compiler research skill](../deer-compiler-research/SKILL.md) and the [coordination skill](../deer-restoration-coordination/SKILL.md).

1. Confirm the branch and working tree. Locate the routine in `src/` and search `tools/verify_control.py` and [rewrite attempts](../../../docs/C-REWRITE-ATTEMPTS.md) for its name or address. Read the relevant span and ABI details, including callers, padding, and interior entry points.
2. Use a unique directory under `work/` for candidate probes and logs. Use bundled Watcom C32 10.5 and its DOS loader with the windowless DOSBox runner. Record the flags, entry point, original bytes, and expected LE fixups before changing the candidate. Verify the size and SHA-256 of any local reference against [RDH.EXE 1.06](../../../docs/RDH.md).
3. Compare compiled CODE and linked bytes with the original span. Verify each relocation's site, class, target object, and target offset. Inspect the first meaningful instruction or fixup mismatch. Keep the original assembly in production until the replacement qualifies.
4. Integrate the C source in `src/` with the corresponding `CODE` entry in [verify_control.py](../../../tools/verify_control.py). Use the existing `C_SYMBOL_BINDINGS`, `C_COMPILE_OPTIONS`, and `C_PADDING_SYMBOLS` where needed. Preserve adjacent data and reachable labels. Prefer ordinary C and accurate ABI declarations. If exact output needs a narrow `C_CODE_PATCHES` entry, guard the input byte pattern and account explicitly for affected OMF fixup offsets.
5. From the repository root on Windows, run the exact acceptance gate against the current sources.

   ```powershell
   python tools/verify_ci_build.py
   ```

   The command verifies the input hashes, compiles and links the production image, checks the pinned size and SHA-256, and writes `work/ci-build/RDH.EXE` on success. Use the current run's result. Keep the working inputs stable while the build runs.
6. For additional diagnostics with a verified reference, run `python tools/verify_control.py <original.exe> tools/inputs/nasm/nasm.exe` for standalone spans. The [exact build guide](../../../docs/EXACT-BUILD.md#comparing-with-an-original-copy) gives the loader-prefix comparison, stored-payload report, and full byte-comparison option. Use a distinct output path when comparing directly.
7. Report changed spans, bytes, LE sites, and the whole-image result. Update the [attempt log](../../../docs/C-REWRITE-ATTEMPTS.md) when findings guide a retry or explain a retained workaround. The stored-payload report measures layout and padding. A C or assembly coverage claim requires measured instruction attribution, with mixed spans and embedded data accounted for.
