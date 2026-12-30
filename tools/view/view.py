#!/usr/bin/env python3
"""Small local project activity registry and read-only dashboard.

Each agent has its own atomically replaced state file; event records are unique
files, avoiding shared-file overwrite races. This is cooperative observability,
not a process monitor or proof that an agent is currently running.
"""
from __future__ import annotations

import argparse
import json
import os
import secrets
import shutil
import subprocess
import threading
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DATA = REPO / "analysis" / "view"
AGENTS = DATA / "agents"
EVENTS = DATA / "events"
_lock = threading.Lock()


def now() -> str:
    return datetime.now(timezone.utc).isoformat()


def atomic_json(path: Path, data: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = path.with_name(path.name + f".{os.getpid()}.{secrets.token_hex(4)}.tmp")
    temp.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    os.replace(temp, path)


def register(agent: str, task: str, status: str, result: str = "", files: list[str] | None = None,
             errors: list[str] | None = None, blockers: list[str] | None = None,
             commit: str | None = None) -> dict:
    prior_path = AGENTS / f"{agent}.json"
    try: prior = json.loads(prior_path.read_text(encoding="utf-8"))
    except (OSError, ValueError): prior = {}
    item = {"agent_id": agent, "task": task, "status": status, "result": result,
            "started_at": prior.get("started_at", now()), "updated_at": now(), "files_modified": files or [],
            "errors": errors or [], "blockers": blockers or [], "commit": commit}
    atomic_json(AGENTS / f"{agent}.json", item)
    event("agent_status", agent, {"task": task, "status": status, "result": result})
    return item


def event(kind: str, agent: str, details: dict) -> dict:
    item = {"event_id": secrets.token_hex(12), "timestamp": now(), "kind": kind,
            "agent_id": agent, "details": details}
    atomic_json(EVENTS / f"{item['timestamp'].replace(':','-')}-{item['event_id']}.json", item)
    return item


def snapshot() -> dict:
    agents = []
    for path in sorted(AGENTS.glob("*.json")):
        try: agents.append(json.loads(path.read_text(encoding="utf-8")))
        except (OSError, ValueError): continue
    events = []
    for path in sorted(EVENTS.glob("*.json"), reverse=True)[:100]:
        try: events.append(json.loads(path.read_text(encoding="utf-8")))
        except (OSError, ValueError): continue
    return {"updated_at": now(), "agent_records": agents, "recent_events": events,
            "limitations": ["Manual cooperative registry; it does not observe unregistered work.",
                            "State is local and gitignored until a permitted metadata export is made."]}


def conflict_report() -> dict:
    state = snapshot(); active = [a for a in state["agent_records"] if a.get("status") == "ACTIVE"]
    warnings = []
    task_owners: dict[str, list[str]] = {}
    file_owners: dict[str, list[str]] = {}
    for agent in active:
        if agent.get("task"):
            task_owners.setdefault(agent["task"], []).append(agent["agent_id"])
        for path in agent.get("files_modified", []):
            file_owners.setdefault(path.casefold(), []).append(agent["agent_id"])
    for task, owners in task_owners.items():
        if len(owners) > 1: warnings.append({"type": "duplicate_active_task", "task": task, "agents": owners})
    for path, owners in file_owners.items():
        if len(owners) > 1: warnings.append({"type": "shared_active_file", "path": path, "agents": owners})
    git = shutil.which("git")
    if os.name == "nt" and Path(r"C:\Program Files\Git\cmd\git.exe").exists():
        git = r"C:\Program Files\Git\cmd\git.exe"
    if git:
        try:
            dirty = subprocess.run([git, "status", "--short"], cwd=REPO, capture_output=True, text=True, check=True).stdout.splitlines()
            if dirty: warnings.append({"type": "uncommitted_changes", "count": len(dirty), "paths": dirty[:100]})
        except (OSError, subprocess.SubprocessError) as exc:
            warnings.append({"type": "git_status_unavailable", "detail": str(exc)})
    events = state["recent_events"]
    for item in events:
        if item.get("kind", "").casefold() in {"test", "build", "validation"}:
            details = item.get("details", {})
            if not details.get("evidence"):
                warnings.append({"type": "result_without_evidence", "event_id": item["event_id"], "kind": item["kind"]})
    return {"checked_at": now(), "warnings": warnings,
            "not_checked": ["commit ancestry/compatibility", "documentation freshness", "test regressions unless outcomes are recorded", "agent activity outside VIEW"]}


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        state = snapshot()
        if self.path == "/api/state":
            body = json.dumps(state, indent=2, ensure_ascii=False).encode()
            self.send_response(200); self.send_header("Content-Type", "application/json; charset=utf-8")
        else:
            body = ("<!doctype html><meta charset='utf-8'><title>Nubs VIEW</title>"
                    "<style>body{font:16px system-ui;max-width:900px;margin:2rem auto;background:#101820;color:#eef}"
                    "pre{white-space:pre-wrap;background:#1d2c38;padding:1rem;border-radius:8px}</style>"
                    "<h1>Nubs project activity</h1><p>Cooperative records; not live process monitoring.</p>"
                    f"<pre>{json.dumps(state, indent=2, ensure_ascii=False)}</pre>").encode()
            self.send_response(200); self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(body))); self.end_headers(); self.wfile.write(body)

    def log_message(self, *_args): pass


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="cmd", required=True)
    sub.add_parser("status")
    reg = sub.add_parser("register"); reg.add_argument("--agent", required=True); reg.add_argument("--task", required=True); reg.add_argument("--status", choices=["ACTIVE", "IDLE", "BLOCKED", "DONE"], required=True); reg.add_argument("--result", default=""); reg.add_argument("--files", nargs="*", default=[]); reg.add_argument("--error", action="append", default=[]); reg.add_argument("--blocker", action="append", default=[]); reg.add_argument("--commit")
    log = sub.add_parser("log"); log.add_argument("--agent", required=True); log.add_argument("--kind", required=True); log.add_argument("--message", required=True); log.add_argument("--files", nargs="*", default=[]); log.add_argument("--evidence", nargs="*", default=[]); log.add_argument("--result"); log.add_argument("--error", action="append", default=[]); log.add_argument("--blocker", action="append", default=[]); log.add_argument("--commit")
    serve = sub.add_parser("serve"); serve.add_argument("--host", default="127.0.0.1"); serve.add_argument("--port", type=int, default=8765)
    sub.add_parser("check", help="report known assignment/file collisions and metadata limitations")
    args = parser.parse_args()
    if args.cmd == "status": print(json.dumps(snapshot(), indent=2, ensure_ascii=False))
    elif args.cmd == "register": print(json.dumps(register(args.agent, args.task, args.status, args.result, args.files, args.error, args.blocker, args.commit), indent=2))
    elif args.cmd == "log": print(json.dumps(event(args.kind, args.agent, {"message": args.message, "files": args.files, "evidence": args.evidence, "result": args.result, "errors": args.error, "blockers": args.blocker, "commit": args.commit}), indent=2))
    elif args.cmd == "check": print(json.dumps(conflict_report(), indent=2, ensure_ascii=False)); return 1 if conflict_report()["warnings"] else 0
    elif args.cmd == "serve":
        server = ThreadingHTTPServer((args.host, args.port), Handler)
        print(f"VIEW listening on http://{args.host}:{args.port}/ (Ctrl+C to stop)")
        try: server.serve_forever()
        except KeyboardInterrupt: pass
        finally: server.server_close()
    return 0


if __name__ == "__main__": raise SystemExit(main())
