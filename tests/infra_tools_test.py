import importlib.util
import tempfile
import unittest
from unittest import mock
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
def load(name, rel):
    spec=importlib.util.spec_from_file_location(name, ROOT/rel); mod=importlib.util.module_from_spec(spec); spec.loader.exec_module(mod); return mod
video=load("video_query", "tools/video_reconstruction/query.py")
view=load("view_registry", "tools/view/view.py")
visual=load("visual_compare", "tools/visual_qa/compare.py")

class InfraToolsTests(unittest.TestCase):
    def test_timestamp_parser(self):
        self.assertEqual(video.timestamp_seconds("01:02:03.5"),3723.5)
        self.assertEqual(video.timestamp_seconds("12:30"),750)

    def test_inventory_hashes_and_marks_missing_probe(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp); source=root/"src"; source.mkdir(); item=source/"sample.mkv"; item.write_bytes(b"test fixture")
            with mock.patch.object(video.shutil,"which",return_value=None):
                result=video.inventory(source,root/"index.json")
            self.assertEqual(result["source_files"],1)
            self.assertEqual(result["videos"][0]["sha256"],video.sha256(item))
            self.assertEqual(result["videos"][0]["probe_status"],"BLOCKED")
            self.assertFalse(result["videos"][0]["duration_seconds"] is not None)

    def test_registry_atomic_per_agent_and_unique_event(self):
        with tempfile.TemporaryDirectory() as tmp:
            view.DATA=Path(tmp); view.AGENTS=view.DATA/"agents"; view.EVENTS=view.DATA/"events"
            view.register("Codex","INFRA-001","ACTIVE")
            view.event("test","Codex",{"message":"fixture"})
            state=view.snapshot()
            self.assertEqual(state["agent_records"][0]["agent_id"],"Codex")
            self.assertEqual(len(state["recent_events"]),2)

    def test_conflict_report_finds_duplicate_active_file_owner(self):
        with tempfile.TemporaryDirectory() as tmp:
            view.DATA=Path(tmp); view.AGENTS=view.DATA/"agents"; view.EVENTS=view.DATA/"events"
            view.register("Codex","INFRA-001","ACTIVE",files=["tools/view/view.py"])
            view.register("TestAgent","INFRA-002","ACTIVE",files=["tools/view/view.py"])
            with mock.patch.object(view.subprocess,"run",return_value=mock.Mock(stdout="",returncode=0)):
                report=view.conflict_report()
            self.assertTrue(any(w["type"]=="shared_active_file" for w in report["warnings"]))

    @unittest.skipIf(visual.Image is None,"Pillow unavailable")
    def test_visual_comparison_fixture(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp); a=root/"a.png"; b=root/"b.png"
            visual.Image.new("RGB",(8,8),(20,30,40)).save(a)
            visual.Image.new("RGB",(8,8),(21,30,40)).save(b)
            report=visual.compare(a,b,root/"diff.png")
            self.assertEqual(report["validation_status"],"REVIEW_REQUIRED")
            self.assertTrue((root/"diff.png").exists())

if __name__=="__main__": unittest.main()
