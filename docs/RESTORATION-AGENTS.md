# Restoration agents

The integrator handles triage, ready probes, deterministic checks, CI observation, and small documentation edits. Delegate when independent judgment or useful overlap warrants it.

| Profile | Model and reasoning | Assignment |
| --- | --- | --- |
| [deer-research](../.codex/agents/deer-research.toml) | GPT-6.2 Sol, high | One unresolved Watcom, ABI, or register-allocation hypothesis |
| [deer-review](../.codex/agents/deer-review.toml) | GPT-6.2 Sol, medium | One focused C, ABI, or verifier review |

## Assignment and ownership

Use fresh bounded context (`fork_turns="none"`) with the selected profile's model and reasoning. Supply the absolute checkout and runtime, one question, frozen inputs, owned scratch if needed, a variant budget, and required output. Give reviewers raw evidence. Follow the [coordination skill](../.agents/skills/deer-restoration-coordination/SKILL.md) for compiler ownership and handoff.

The integrator owns shared changes and the [exact acceptance gate](../.agents/skills/deer-exact-restoration/SKILL.md). Serialize windowless DOSBox compiler runs. Match complete spans, including padding and reachable entry points, and preserve LE fixup sites, types, and targets. Use separate measured figures for compiler-generated instructions, inline instructions, and data when reporting attribution.

## CI observation

Observe only an authorized push. Query the GitHub Actions API for the exact pushed SHA and inspect the jobs from the current attempt.

```text
GET /repos/fgsfds/Deer-RE/actions/runs?head_sha={sha}&event=push&per_page=100&page={page}
GET /repos/fgsfds/Deer-RE/actions/runs/{run_id}/attempts/{attempt}/jobs?per_page=100&page={page}
```

Follow pagination. Verify the SHA and push event, then observe the [Build and verify Deer workflow](../.github/workflows/build.yml) and its `build` job. Keep the run and job handles and poll every 30–60 seconds until terminal or the stated deadline. A pending, missing, or skipped expected job leaves verification incomplete. An aggregate pending status with zero status contexts supplies no evidence of a pending check. Report any additional failing checks and their known required or optional status. If observation ends at a deadline, report the live handles and latest state.
