# VIEW System — INFRA-001

VIEW is a local, cooperative registry. It records only claims submitted by an agent; it does not inspect other agents' processes or prove that an agent is active.

## Start

From the repository root, run `python tools/view/view.py serve`. Open `http://127.0.0.1:8765/`; `/api/state` returns JSON. The registry lives in gitignored `analysis/view/` so local session metadata is not published by accident.

## Record activity

```powershell
python tools/view/view.py register --agent Codex --task INFRA-001 --status ACTIVE
python tools/view/view.py log --agent Codex --kind test --message "Infra test suite passed"
python tools/view/view.py status
python tools/view/view.py check
```

Every agent has its own atomically replaced JSON record. Each activity event uses a unique file and ID. `register` accepts `--files`, repeatable `--error`/`--blocker`, and `--commit`; `log` also accepts evidence paths and result. `check` warns about duplicate active tasks/files, current uncommitted Git changes, and test/build/validation events with no evidence pointer. This is metadata-based warning only: it cannot inspect other machines, establish commit ancestry, infer whether documentation is stale, or detect unreported test regressions. Records do not coordinate work across separate machines.

## Scope and validation

The dashboard currently shows agent records and recent events. Build/test/evidence integration is a manual event record; the dashboard does not execute builds, open protected frames, or verify external agent access. JSON snapshots are local and are not automatically published.
