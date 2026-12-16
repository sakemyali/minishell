import glob
import json
import os
import shutil
import subprocess

from fuzz.gen import generate, render
from fuzz.runner import TIMEOUT, base_env, reset, run

BUILD = "/opt/build/cov"
BINARY = "/opt/bin/minishell-cov"
DATA = "/scratch/cov"


def prepare():
    shutil.rmtree(DATA, ignore_errors=True)
    os.makedirs(DATA)
    for gcno in glob.glob(BUILD + "/**/*.gcno", recursive=True):
        dest = os.path.join(DATA, os.path.relpath(gcno, BUILD))
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        shutil.copy(gcno, dest)


def sources():
    flat = glob.glob(BUILD + "/*.c")
    nested = glob.glob(BUILD + "/src/**/*.c", recursive=True)
    return sorted(flat + nested)


def object_dir(src):
    rel = os.path.relpath(os.path.dirname(src), BUILD)
    if rel == ".":
        return DATA
    return os.path.join(DATA, "obj", os.path.relpath(rel, "src"))


def run_cov(script):
    env = base_env()
    env.update({"GCOV_PREFIX": DATA, "GCOV_PREFIX_STRIP": "3"})
    reset()
    run([BINARY], script, env, TIMEOUT)


def measure():
    lines = [0, 0]
    branches = [0, 0]
    unrun = []
    for src in sources():
        out = subprocess.run(["gcov", "--json-format", "--stdout", "-b",
                              "-o", object_dir(src), src], capture_output=True,
                             text=True, cwd=DATA).stdout
        for doc in out.splitlines():
            for f in json.loads(doc)["files"]:
                if not f["file"].endswith(os.path.basename(src)):
                    continue
                for ln in f["lines"]:
                    lines[0] += ln["count"] > 0
                    lines[1] += 1
                    if ln["count"] == 0:
                        unrun.append("%s:%d" % (os.path.basename(src), ln["line_number"]))
                    for br in ln["branches"]:
                        branches[0] += br["count"] > 0
                        branches[1] += 1
    return lines, branches, unrun


def report(label, lines, branches):
    print("%-12s lines %4d/%4d %5.1f%%   branches %4d/%4d %5.1f%%" % (
        label, lines[0], lines[1], 100.0 * lines[0] / lines[1],
        branches[0], branches[1], 100.0 * branches[0] / branches[1]), flush=True)


def main(a):
    prepare()
    if a.cases == 0:
        for path in sorted(glob.glob(os.path.join(a.dir, "*.txt"))):
            with open(path) as f:
                run_cov(f.read())
        lines, branches, unrun = measure()
        report("corpus", lines, branches)
    else:
        marks = [int(x) for x in a.checkpoints.split(",") if int(x) <= a.cases]
        for index in range(a.cases):
            run_cov(render(generate("%d:%d" % (a.seed, index))))
            if index + 1 in marks:
                lines, branches, unrun = measure()
                report("%d cases" % (index + 1), lines, branches)
    if a.verbose:
        print("never run: " + " ".join(unrun))
    return 0
