---
name: deer-compiler-research
description: Investigate Watcom C32 10.5 code generation and ABI questions for exact Deer-RE rewrites.
---

# Compiler research

Use the [exact rewrite workflow](../deer-exact-restoration/SKILL.md) for the repository's compiler, verification commands, and production acceptance.

- Start with the tracked source span, original instructions, caller and consumer evidence, and the [attempt log](../../../docs/C-REWRITE-ATTEMPTS.md). Record the reference hash, logical address, flags, complete span, and expected relocations. Treat uncertain names and layouts as hypotheses.
- Frame one compiler question with a predicted instruction or fixup change and a bounded variant budget. Test small stand-alone idioms where practical. Stop at the first useful result and save the exact candidate before another probe.
- Separate algorithm changes from ABI, register allocation, scheduling, and instruction encoding. Check signedness, integer widths, shift and overflow behavior, pointer bounds, volatile ordering, and complete stack and register contracts. Document the inputs, outputs, and clobbers of Watcom ABI pragmas.
- For reordered instructions, prove register, flags, and memory independence. For a patched instruction that contains an OMF fixup, prove that relocation remapping preserves the referenced target and rejects an unexpected compiler encoding.
- Run the assigned probe in its ignored scratch directory with the pinned windowless compiler. Preserve candidate source, commands, flags, hashes, logs, and the first mismatch. Return the exact span and fixup evidence or a concrete blocker and the next distinct hypothesis. The integrator owns production edits and whole-image acceptance.
