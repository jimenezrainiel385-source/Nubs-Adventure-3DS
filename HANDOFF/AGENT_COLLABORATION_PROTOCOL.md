# Shared Multi-Agent Collaboration Protocol

**Applies to:** ChatGPT, Claude, Codex, Hermes and human contributors.  
**Canonical branch for current integration work:** `integration/port3ds-source`.  
**Rule:** Do not silently create parallel project copies or switch branches without recording the reason and intended merge path.

## 1. Mandatory startup

Before any project work:

1. Read `README.md`, `PROJECT_STATUS.md`, this protocol, `HANDOFF/AGENT_STATUS.md`, and the latest entries in `HANDOFF/AGENT_ACTIVITY_LOG.md`.
2. Read your own `HANDOFF/<AGENT>_CURRENT_STATE.md` and `HANDOFF/<AGENT>_WORK_LOG.md`, if present.
3. Read `TASKS/ACTIVE_TASKS.md` and the relevant task/evidence documents.
4. Inspect Git branch, remote, `git status --short`, and recent commits.
5. Preserve all existing uncommitted changes. Never reset, clean or overwrite work you cannot attribute.
6. Add a session-start entry to the shared activity log and set your row in `AGENT_STATUS.md` to ACTIVE, including task ID and intended scope.

If you cannot write to the repository, state that immediately and keep a local handoff. Do not claim the shared registry was updated.

## 2. Work boundaries

- Respect the role and assignment recorded in `PROJECT_STATUS.md` and the programming handoff.
- Claude is the implementation agent when assigned a concrete programming task.
- ChatGPT handles research, reverse-engineering direction, documentation, repository coordination and audits.
- Codex has no standing assignment unless the project owner explicitly assigns one.
- Hermes has no standing assignment unless the project owner explicitly assigns one.
- Agents must not overwrite each other's files or claim another agent's work.
- Use task IDs and coordinate changes to shared files. If two agents need the same file, serialize edits or use a separate branch and PR.

## 3. Required records for every session

Each agent maintains:

- `HANDOFF/<AGENT>_CURRENT_STATE.md`: current task, progress, changed paths, tests, blockers, commit and exact next action.
- `HANDOFF/<AGENT>_WORK_LOG.md`: append-only detailed activity.
- `HANDOFF/AGENT_ACTIVITY_LOG.md`: shared summary entry.
- `HANDOFF/AGENT_STATUS.md`: current recorded status.

At task start, record the objective and scope. At each meaningful milestone, checkpoint. At task end or interruption, record what actually happened.

Every completion report must identify:
- task ID and objective;
- exact files created/modified/deleted;
- commands/tools actually used;
- tests actually run and full relevant result;
- evidence path or link;
- limitations and unverified assumptions;
- commit SHA and branch;
- exact next action.

Use `NOT RUN` and `NOT VERIFIED` where appropriate. Do not fabricate missing details.

## 4. Durable publication

A checkpoint is shared only when its commit is pushed to the canonical remote branch and the remote SHA is confirmed.

1. Run relevant tests.
2. Review `git diff` and `git status`.
3. Commit one coherent increment.
4. Push the commit.
5. Confirm remote branch/commit.
6. Update shared and agent-specific handoffs; commit and push those updates too.

If push fails, preserve local changes, report the exact error, and mark the work LOCAL ONLY / NOT SHARED. Never claim that other agents can access unpushed files.

Do not upload original APKs, extracted copyrighted assets, secrets or large binaries without explicit authorization and a storage/licensing review.

## 5. Evidence and validation language

Classify research as CONFIRMED, PROVISIONAL, INFERRED, CONFLICTING or UNKNOWN.

For technical work, report these independently:
- INVESTIGADO
- IMPLEMENTADO
- COMPILADO
- EJECUTADO
- PROBADO EN EMULADOR
- VERIFICADO EN HARDWARE

Compilation is not execution. A host test is not a 3DS build. Emulator testing is not hardware verification. A test failure with mismatched or unverified resources is not automatically a confirmed engine defect.

## 6. Interruption and recovery

On resume:
1. Read shared status and activity log.
2. Inspect own current state and work log.
3. Run `git status --short`, `git diff --stat`, and recent `git log`.
4. Inspect all diffs before editing.
5. Preserve uncommitted changes.
6. Verify any previously reported test before relying on it.
7. Update status and continue from the last evidenced point.

Never silently delete or discard another agent's work.

## 7. Session close

Before stopping:
1. Finish or safely checkpoint current changes.
2. Update own current state and append-only work log.
3. Append shared activity entry.
4. Update shared agent status to IDLE, BLOCKED or DONE as appropriate.
5. Update `PROJECT_STATUS.md` only if project-level facts changed.
6. Commit and push all safe handoff changes.
7. Report the remote commit SHA and exact next action to the user.

## 8. Meaning of this system

This protocol creates a shared, auditable reporting process. It does **not** automatically observe an agent's private/local work, detect whether an agent is currently running, or force external tools to obey the protocol. Reliability depends on each agent reading and following these instructions and publishing its checkpoints.
