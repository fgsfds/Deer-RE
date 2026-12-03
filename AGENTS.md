# Deer-RE agent instructions

- Keep repository instructions, rewrite notes, and reports in English.
- Work on the requested branch. Use `fgsfds <4870330+fgsfds@users.noreply.github.com>` for commits and sign them with key `141D19E46490A9B1`.
- For exact C rewrites, read the [deer-exact-restoration skill](.agents/skills/deer-exact-restoration/SKILL.md) once per task and consult its references as needed.
- Keep triage, ready probes, deterministic checks, CI observation, and small documentation edits with the integrator. Delegate only an independent compiler hypothesis or a concrete C, ABI, or verifier question. Follow the [routing guide](docs/RESTORATION-AGENTS.md) and the selected profile.
- Keep experiments and logs under ignored `work/`. Give delegated work disjoint scratch directories and serialize windowless DOSBox compiler runs.
- Prefer compiler-generated C and avoid hand-written inline assembly where possible. Integrate exact replacements into the production build. Preserve original bytes, LE relocation sites and targets, alignment, and reachable labels.
- Keep [research notes](docs/C-REWRITE-ATTEMPTS.md) as a brief retry index: hypothesis/flags, meaningful mismatch, outcome and next useful probe. Replace superseded notes; keep raw logs and exhaustive variants in ignored `work/`. Keep only current status and a few comparable ETA checkpoints in [restoration status](docs/C-RESTORATION-PROGRESS.md); do not append per-batch test counts, CI IDs or chronological reports.
- Keep changes focused. Update the standalone span inventory when placement, source registration, or relocations change. Back coverage claims with measured attribution for compiler-generated code, inline assembly, and data.
- From the repository root on Windows, run `python tools/verify_ci_build.py --dosbox work/dosbox-staging/dosbox.exe` for local acceptance with DOSBox Staging. Confirm this checkout’s previous compiler process has exited before launching another run. It verifies pinned inputs and rebuilds the complete production `RDH.EXE` to check the original size and SHA-256, including the LE loader and fixups. See [exact build and verification](docs/EXACT-BUILD.md) for comparisons against an original copy. Use DOSBox for windowless compilation and skip gameplay smoke.
- After an authorized push, the integrator observes the `Build and verify Deer` workflow and its `build` job for the exact pushed SHA. Use the [CI observation procedure](docs/RESTORATION-AGENTS.md#ci-observation).

- Use NBlood/Redneck-Rampage-RE as an active source reference for restoration. Compare candidate routines with the original Deer instructions before reuse, and preserve upstream attribution and licenses.

## Source code references

Consult historical Build Engine sources for algorithms, types, and compiler idioms. Start with the pinned Rides Again input revision in [build input provenance](docs/EXACT-BUILD.md#input-provenance). Preserve attribution and applicable licenses. Confirm any proposed match against Deer-RE's pinned executable and relocation evidence.

- <https://github.com/fabiensanglard/vanilla_duke3D>
- <https://github.com/NBlood/Redneck-Rampage-RE/>
- <https://github.com/videogamepreservation/dukenukem3d>
- <https://github.com/commercial-game-sources/duke_nukem_3d>
- <https://github.com/NBlood/Blood-RE>
