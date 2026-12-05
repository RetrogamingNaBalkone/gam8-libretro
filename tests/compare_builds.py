"""Compare video checkpoints, PCM and PSG writes from two Gam8 frontends."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import shutil
import subprocess
from uuid import uuid4


CAPTURES = ("frames.raw", "audio.pcm", "psg.txt")
FRAME_BYTES = 160 * 150 * 4


def run_frontend(executable, system, bios, rom, checkpoints, test_mode, target):
    target.mkdir()
    video, audio, psg = (target / name for name in CAPTURES)
    command = [executable, system, bios, rom, str(checkpoints[-1]), video, test_mode]
    result = subprocess.run(
        command, env=dict(os.environ, GAMATE_PSG=str(psg), GAMATE_PCM=str(audio)),
        capture_output=True,
    )
    if result.returncode:
        output = (result.stdout + result.stderr).decode(errors="replace").strip()
        raise RuntimeError(f"{executable} exited with status {result.returncode}: {output}")
    expected = len(checkpoints) * FRAME_BYTES
    actual = video.stat().st_size
    if actual != expected:
        raise RuntimeError(f"{video}: expected {expected} bytes, got {actual}")


def first_difference(base, new):
    offset = 0
    with base.open("rb") as before, new.open("rb") as after:
        while True:
            left = before.read(65536)
            right = after.read(65536)
            if left != right:
                for index, (old, value) in enumerate(zip(left, right)):
                    if old != value:
                        return offset + index
                return offset + min(len(left), len(right))
            if not left:
                return None
            offset += len(left)


def compare_game(root, base, new, game, bios):
    name = game["shortname"]
    checkpoints = [60, 180, 300, 360, 600, 900, 1200]
    if name in ("cubeup", "4in1", "1milwhys"):
        checkpoints.append(1800)
    test_mode = "1" if name == "cubeup" else "0"
    target = root / f"compare-{name}-{bios}-{uuid4().hex}"
    target.mkdir()
    differences = []
    try:
        for label, executable in (("base", base), ("new", new)):
            run_frontend(executable, root / "system", bios, game["path"], checkpoints,
                         test_mode, target / label)
        for filename in CAPTURES:
            offset = first_difference(target / "base" / filename, target / "new" / filename)
            if offset is None:
                continue
            detail = f"byte {offset}"
            if filename == "frames.raw":
                frame, frame_offset = divmod(offset, FRAME_BYTES)
                detail = f"frame {checkpoints[frame]}, byte {frame_offset}"
            differences.append(f"{filename}: first difference at {detail}")
    except (OSError, RuntimeError) as error:
        differences.append(str(error))
    finally:
        if not differences:
            shutil.rmtree(target)
    if differences:
        return f"{name} ({bios}): " + "\n  ".join([*differences, f"Captures: {target}"])
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("workspace", type=Path)
    parser.add_argument("base", type=Path)
    parser.add_argument("new", type=Path)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--game", metavar="SHORTNAME")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")

    root = args.workspace.resolve()
    base = args.base.resolve()
    new = args.new.resolve()
    try:
        games = json.loads((root / "collection.json").read_text(encoding="utf8"))
    except (OSError, ValueError) as error:
        parser.error(str(error))
    if args.game:
        games = [game for game in games if game["shortname"] == args.game]
    if not games:
        parser.error(f"no games selected for {args.game!r}" if args.game else "collection is empty")

    def run(case):
        game, bios = case
        return compare_game(root, base, new, game, bios)

    cases = [(game, bios) for game in games for bios in ("umc", "bit")]
    failures = 0
    with ThreadPoolExecutor(max_workers=args.jobs) as executor:
        for difference in executor.map(run, cases):
            if difference:
                print(difference, flush=True)
                failures += 1
    print(f"Runs: {len(cases)}; identical: {len(cases) - failures}; failed: {failures}")
    return int(failures != 0)


if __name__ == "__main__":
    raise SystemExit(main())
