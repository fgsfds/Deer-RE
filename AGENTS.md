# Deer-RE agent instructions

- Keep repository instructions, rewrite notes, and reports in English.
- Work on the requested branch. Use `fgsfds <4870330+fgsfds@users.noreply.github.com>` for commits and sign them with key `141D19E46490A9B1`.
- For exact C rewrites, read the [deer-exact-restoration skill](.agents/skills/deer-exact-restoration/SKILL.md) once per task and consult its references as needed.
- Keep triage, ready probes, deterministic checks, CI observation, and small documentation edits with the integrator. Delegate only an independent compiler hypothesis or a concrete C, ABI, or verifier question. Follow the [routing guide](docs/RESTORATION-AGENTS.md) and the selected profile.
- Keep experiments and logs under ignored `work/`. Give delegated work disjoint scratch directories and serialize windowless DOSBox compiler runs.
- Prefer compiler-generated C and avoid hand-written inline assembly where possible. Integrate exact replacements into the production build. Preserve original bytes, LE relocation sites and targets, alignment, and reachable labels.
- Follow the [documentation rules](#documentation-rules) for every tracked documentation edit.
- Keep changes focused. Update the standalone span inventory when placement, source registration, or relocations change. Back coverage claims with measured attribution for compiler-generated code, inline assembly, and data.
- From the repository root on Windows, run `python tools/verify_ci_build.py --dosbox work/dosbox-staging/dosbox.exe` for local acceptance with DOSBox Staging. Confirm this checkout’s previous compiler process has exited before launching another run. It verifies pinned inputs and rebuilds the complete production `RDH.EXE` to check the original size and SHA-256, including the LE loader and fixups. See [exact build and verification](docs/EXACT-BUILD.md) for comparisons against an original copy. Use DOSBox for windowless compilation and skip gameplay smoke.
- After an authorized push, the integrator observes the `Build and verify Deer` workflow and its `build` job for the exact pushed SHA. Use the [CI observation procedure](docs/RESTORATION-AGENTS.md#ci-observation).

- Use NBlood/Redneck-Rampage-RE as an active source reference for restoration. Compare candidate routines with the original Deer instructions before reuse, and preserve upstream attribution and licenses.

## Documentation rules

- Add information only if it helps someone reproduce a build, avoid a known
  mistake, choose the next restoration experiment, or understand an unresolved
  constraint. Do not update docs merely because a batch finished.
- Update the relevant existing note in place. Merge duplicates and remove
  superseded conclusions; do not append dated progress reports or changelogs.
  Do not create recap, handoff or summary documents for completed batches.
- Keep [research notes](docs/C-REWRITE-ATTEMPTS.md) to one entry per unresolved
  question or reusable finding. Failed attempts get at most three sentences:
  routine and hypothesis/flags; meaningful byte/fixup mismatch and outcome;
  next distinct hypothesis or a scratch path. Merge repeated failed variants;
  retain only what rules out a plausible approach or guides a different retry.
- For accepted work, document only a non-obvious invariant, retained workaround,
  or useful retry clue. Source, verifier metadata and Git history already record
  implementation details; link to them instead of restating them.
- Keep [status](docs/C-RESTORATION-PROGRESS.md) to the current coverage, resume
  points and estimate method. Retain at most the baseline and two recent
  comparable ETA checkpoints; replace older measurements.
- Keep raw logs, exhaustive flag matrices, disassembly, test counts, CI run/job
  IDs, routine success reports, process-exit notices, account usage and session
  narration in ignored `work/` or the chat. Do not copy them into tracked docs.
  A diagnostic excerpt belongs in docs only when needed to explain a finding.
- Keep build commands, provenance and license requirements in their canonical
  documents. Link rather than repeat hashes, commands, ABI tables or policies.
  Preserve copyright and license notices.
- Default to no documentation change. Add the shortest useful finding, not an
  experiment narrative or a per-routine inventory; put reproducible detail in
  source, verifier metadata or ignored scratch files and link when needed.
- Keep total documentation size stable or smaller when updating existing work.
  Consolidate related findings before adding a section; retain detail only when
  removing it would lose evidence needed for a future restoration decision.
- Before committing, review the documentation diff as a pruning pass: remove
  repetition, stale claims and details already recoverable from code or Git.
  Every new paragraph must answer a specific future restoration question.
  Verify retained facts and links; if an experiment produced no reusable
  finding, make no documentation change.

## Source code references

Consult historical Build Engine sources for algorithms, types, and compiler idioms. Start with the pinned Rides Again input revision in [build input provenance](docs/EXACT-BUILD.md#input-provenance). Preserve attribution and applicable licenses. Confirm any proposed match against Deer-RE's pinned executable and relocation evidence.

- <https://github.com/fabiensanglard/vanilla_duke3D>
- <https://github.com/NBlood/Redneck-Rampage-RE/>
- <https://github.com/videogamepreservation/dukenukem3d>
- <https://github.com/commercial-game-sources/duke_nukem_3d>
- <https://github.com/NBlood/Blood-RE>
