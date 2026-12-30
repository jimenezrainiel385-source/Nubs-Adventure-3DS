#!/usr/bin/env python3
"""Compare two explicitly paired images and write a difference map/report."""
from __future__ import annotations
import argparse, json, math
from datetime import datetime, timezone
from pathlib import Path

try:
    from PIL import Image, ImageChops, ImageStat
except ImportError:
    Image = None


def compare(reference: Path, candidate: Path, diff_path: Path) -> dict:
    if Image is None:
        raise RuntimeError("Pillow is required for visual comparisons")
    a, b = Image.open(reference).convert("RGB"), Image.open(candidate).convert("RGB")
    if a.size != b.size:
        raise ValueError(f"Image dimensions differ: {a.size} vs {b.size}; align intentionally before comparison")
    delta = ImageChops.difference(a, b)
    stats = ImageStat.Stat(delta)
    mae = sum(stats.mean) / (3 * 255)
    hist_a, hist_b = a.histogram(), b.histogram()
    hist_l1 = sum(abs(x-y) for x, y in zip(hist_a, hist_b)) / (3 * a.width * a.height * 255)
    # Global SSIM uses luminance mean/variance/covariance; it is a review metric, not equivalence proof.
    la, lb = a.convert("L"), b.convert("L")
    sa, sb = ImageStat.Stat(la), ImageStat.Stat(lb)
    ma, mb = sa.mean[0], sb.mean[0]
    va, vb = sa.var[0], sb.var[0]
    product_mean = ImageStat.Stat(ImageChops.multiply(la, lb)).mean[0]
    cov = product_mean - ma * mb
    c1, c2 = (0.01*255)**2, (0.03*255)**2
    ssim = ((2*ma*mb+c1)*(2*cov+c2))/((ma*ma+mb*mb+c1)*(va+vb+c2))
    diff_path.parent.mkdir(parents=True, exist_ok=True)
    delta.save(diff_path)
    return {"schema_version": 1, "created_at": datetime.now(timezone.utc).isoformat(),
            "reference": str(reference.resolve()), "candidate": str(candidate.resolve()),
            "dimensions": list(a.size), "mae_normalized": mae, "histogram_l1_normalized": hist_l1,
            "global_ssim": ssim, "difference_map": str(diff_path.resolve()),
            "validation_status": "REVIEW_REQUIRED", "interpretation": "Metrics do not establish visual equivalence; confirm same scene/state and inspect regions."}


def main() -> int:
    p=argparse.ArgumentParser(description=__doc__); p.add_argument("reference",type=Path); p.add_argument("candidate",type=Path); p.add_argument("--diff",type=Path,required=True); p.add_argument("--report",type=Path)
    args=p.parse_args(); report=compare(args.reference,args.candidate,args.diff)
    out=json.dumps(report,indent=2); print(out)
    if args.report:
        args.report.parent.mkdir(parents=True,exist_ok=True); args.report.write_text(out+"\n",encoding="utf-8")
    return 0
if __name__=="__main__": raise SystemExit(main())
