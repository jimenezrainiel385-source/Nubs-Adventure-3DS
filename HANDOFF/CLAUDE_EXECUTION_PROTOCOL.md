# Claude Execution Protocol — Checkpoints, Recovery and Handoff

**Purpose:** Ensure work can resume after Claude stops, crashes, loses context, or reaches a usage limit.

## 1. Source of truth

The GitHub repository is the durable project record. Claude must work in the repository and commit completed, coherent increments. Chat messages and verbal summaries are not the source of truth.

- Never leave a completed task only in chat.
- Never overwrite or discard user changes.
- Never commit secrets, credentials, private keys, or machine-specific absolute paths.
- Do not claim a task is complete unless its acceptance checks have passed.
- Keep original game data immutable.

## 2. Mandatory checkpoint files

Claude must maintain these files:

### `HANDOFF/CLAUDE_CURRENT_STATE.md`
A concise live handoff, updated at the start and end of every work session and before any long-running operation.

It must contain:
1. Current date/time and session identifier.
2. Current task ID and objective.
3. Last completed task and commit SHA.
4. Exact files created/modified/deleted.
5. Work completed, with evidence and commands.
6. Current work in progress.
7. Last successful test/build and exact command.
8. Failures, warnings and unresolved questions.
9. Next exact action to take.
10. Whether there are uncommitted changes and why.

### `HANDOFF/CLAUDE_WORK_LOG.md`
Append-only chronological log. Each entry records:
- timestamp;
- task ID;
- action performed;
- files changed;
- command/tool used;
- result;
- evidence or output location;
- commit SHA if committed;
- next step.

Do not rewrite previous entries except to correct an explicitly marked factual error.

### `HANDOFF/CLAUDE_BLOCKERS.md`
List blockers with status OPEN / INVESTIGATING / RESOLVED, impact, evidence, and next action. Remove nothing silently; mark resolved with date and resolution.

## 3. Checkpoint cadence

Claude must:
- Read `README.md`, `PROJECT_STATUS.md`, `TASKS/ACTIVE_TASKS.md` and `HANDOFF/CLAUDE_CURRENT_STATE.md` before starting.
- Create a checkpoint before risky operations, bulk edits, extraction, cleanup, or long builds.
- Commit after each small, coherent, validated increment. Prefer several small commits over one giant commit.
- Update the current-state file and work log after each meaningful milestone.
- At the end of a session, stop only after writing a handoff with the exact next action.
- If nearing a usage/time limit, stop starting new work; write the checkpoint, commit safe work, and report what remains.
- Never make destructive cleanup changes without a verified backup and an explicit file-by-file plan.

### 3.1 Remote durability requirements

A checkpoint is durable only after its commit is pushed to the shared GitHub repository and the remote commit SHA is recorded in the handoff.

- Before starting implementation, confirm `git status --short`, current branch, and remote URL. Do not assume local and remote are synchronized.
- After each coherent increment: run the relevant tests, commit, push the commit, then update the remote handoff with the commit SHA and test evidence.
- At session end, push all safe completed work and handoff changes. If a push fails, record the exact error and leave local work intact.
- Never claim remote recovery is possible for uncommitted or unpushed work.
- Do not commit large original-game archives, APKs, extracted proprietary assets, credentials, or generated binaries without explicit authorization and a licensing/storage review.
- Keep source code and project artifacts in the repository only when their size and licensing permit it. For large/private build artifacts, use an approved shared storage location and record its stable reference and checksum.

## 4. Required status vocabulary

Use only these labels per feature:
- INVESTIGADO
- IMPLEMENTADO
- COMPILADO
- EJECUTADO
- PROBADO EN EMULADOR
- VERIFICADO EN HARDWARE

A later state does not automatically follow from an earlier one. Compilation is not execution; emulator testing is not hardware verification.

## 5. Task completion template

Every task must have:
- **Task ID**
- **Objective**
- **Scope**
- **Files changed**
- **Evidence**
- **Commands run**
- **Tests and exact results**
- **Status labels**
- **Known limitations**
- **Commit SHA**
- **Next task**

If a test was not run, write NOT RUN and explain why. If evidence is missing, write NOT VERIFIED.

## 6. Crash / interruption recovery procedure

When resuming after interruption:

1. Read the three project status/task files and the latest Claude current-state and work-log entries.
2. Run `git status --short` and `git diff --stat`.
3. Inspect `git diff` before changing anything. Do not reset, clean, checkout over, or discard uncommitted work.
4. Run `git log -8 --oneline --decorate` to identify the last durable commit.
5. Compare the current working tree with the last checkpoint.
6. If uncommitted changes are coherent and safe, preserve them and continue; otherwise ask before discarding or restructuring.
7. Verify the last reported test/build before relying on its result.
8. Update the handoff with the recovered state before continuing.

If Claude stopped abruptly before writing a checkpoint, recover what is actually present from Git history, working-tree diffs and files. Never invent a claim about lost or unrecorded work.

## 7.1 Agent handoff ownership

Every agent that changes project files must maintain its own handoff and append-only work log. The current-state file must identify the actual executor; never attribute another agent's work to Claude or Codex. If an agent did not change anything, record that explicitly.

## 8. Mandatory final response to the user

At the end of every session, report briefly:
- what was actually completed;
- commit SHA;
- tests actually run and results;
- what remains unfinished;
- exact next action.

Do not say “done” for partially completed work. If Claude cannot continue, provide the handoff state and stop cleanly.

## 9. Non-negotiable project constraints

- ChatGPT owns research, reverse-engineering direction, documentation, GitHub organization and audits.
- Claude is responsible only for programming/implementation when given a sufficiently specific task.
- Do not assign work to Codex.
- Old Nintendo 3DS is the primary target.
- Preserve original gameplay and visual identity.
- The lower touchscreen is contextual and interactive when justified by original gameplay; never turn it into a generic tab menu.
- Do not delete either port tree or original/extracted evidence without a verified backup and an approved migration plan.
