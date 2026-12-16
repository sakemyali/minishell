import argparse
import glob
import json
import os
import sys
import time

from fuzz import report
from fuzz.gen import generate, render
from fuzz.minimize import minimize
from fuzz.norm import normalise_minishell, normalise_stderr
from fuzz.runner import SAN, SAN_OPTS, check, failed

ASAN = "/opt/bin/minishell-asan"


def emit(obj):
    sys.stdout.write(json.dumps(obj) + "\n")
    sys.stdout.flush()


def shrink(case, v, binary, budget):
    def still_fails(cand):
        w, _, _ = check(render(cand), binary)
        return w["kind"] == v["kind"] and w["sig"] == v["sig"]
    small, tries = minimize(case, still_fails, budget)
    return render(small), tries


def campaign(a):
    start = time.monotonic()
    shrink_time = 0.0
    shrunk = {}
    found = 0
    for index in range(a.worker, a.cases, a.workers):
        case_id = "%d:%d" % (a.seed, index)
        case = generate(case_id)
        script = render(case)
        v, _, _ = check(script, a.binary)
        if not failed(v):
            continue
        found += 1
        fuzz_time = time.monotonic() - start - shrink_time
        rec = {"type": "failure", "case": case_id, "index": index,
               "t": round(fuzz_time, 2), "script": script}
        rec.update(v)
        key = v["kind"] + "|" + v["sig"]
        if shrunk.get(key, 0) < a.shrink:
            shrunk[key] = shrunk.get(key, 0) + 1
            began = time.monotonic()
            rec["min"], rec["tries"] = shrink(case, v, a.binary, a.budget)
            shrink_time += time.monotonic() - began
        emit(rec)
    total = time.monotonic() - start
    emit({"type": "done", "worker": a.worker,
          "cases": len(range(a.worker, a.cases, a.workers)),
          "failures": found, "seconds": round(total - shrink_time, 1),
          "shrink_seconds": round(shrink_time, 1)})


def show(title, text):
    print("--- " + title)
    sys.stdout.write(text if text.endswith("\n") or not text else text + "\n")


def describe(script, binary):
    v, bash, mini = check(script, binary)
    show("input", script)
    print("--- verdict: %s %s %s" % (v["kind"], v["sig"], v.get("channels", "")))
    show("bash stdout", bash["out"])
    show("minishell stdout (normalised)", normalise_minishell(mini["out"], script))
    print("--- status: bash %s, minishell %s" % (bash["status"], mini["status"]))
    for path in sorted(set(bash["files"]) | set(mini["files"])):
        b, m = bash["files"].get(path), mini["files"].get(path)
        if b != m:
            print("--- file %s: bash %s, minishell %s" % (path, b, m))
    show("bash stderr", normalise_stderr(bash["err"], "bash"))
    show("minishell stderr", normalise_stderr(mini["err"], "minishell"))
    for text in mini["san"]:
        show("sanitizer report", text)
    return v


def replay(a):
    script = render(generate(a.case))
    v = describe(script, a.binary)
    if a.shrink and failed(v):
        small, tries = shrink(generate(a.case), v, a.binary, a.budget)
        show("minimised after %d runs" % tries, small)
    return 1 if failed(v) else 0


def explain(a):
    return 1 if failed(describe(sys.stdin.read(), a.binary)) else 0


def corpus(a):
    if a.leaks:
        SAN_OPTS["ASAN_OPTIONS"] = "detect_leaks=1:log_path=" + SAN + "/asan"
        SAN_OPTS["LSAN_OPTIONS"] = "suppressions=/opt/fuzz/lsan.supp:print_suppressions=0"
    bad = 0
    for path in sorted(glob.glob(os.path.join(a.dir, "*.txt"))):
        with open(path) as f:
            script = f.read()
        v, _, _ = check(script, a.binary)
        name = os.path.basename(path)
        if a.verbose and failed(v):
            print("=== " + name)
            describe(script, a.binary)
        print("%-40s %s %s" % (name, "FAIL" if failed(v) else "pass",
                               v["sig"] if failed(v) else ""))
        bad += failed(v)
    print("%d failing" % bad)
    return 1 if bad else 0


def recheck(a):
    for line in sys.stdin:
        rec = json.loads(line)
        if rec.get("type") != "failure":
            continue
        v, _, _ = check(rec["script"], a.binary)
        emit({"type": "recheck", "build": a.label, "case": rec["case"],
              "kind": v["kind"], "sig": v["sig"]})


def attribute(a):
    builds = a.builds.split(",")
    failures, passing = {}, {b: set() for b in builds}
    for line in sys.stdin:
        rec = json.loads(line)
        if rec.get("type") == "failure":
            failures[rec["case"]] = rec
        elif rec.get("type") == "recheck" and not failed(rec):
            passing[rec["build"]].add(rec["case"])
    owner, again = {}, 0
    for case, rec in failures.items():
        owner[case] = next((b for b in builds if case in passing[b]), "unfixed")
        if owner[case] != "unfixed":
            later = builds[builds.index(owner[case]):]
            again += any(case not in passing[b] for b in later)
    print("%-10s %7s %12s %10s  first failing input" % ("fix", "cases", "first index", "fuzz s"))
    for b in builds + ["unfixed"]:
        recs = [failures[c] for c in owner if owner[c] == b]
        if not recs:
            continue
        first = min(recs, key=lambda r: (r["t"], r["index"]))
        text = first.get("min", first["script"]).rstrip("\n").replace("\n", " \\n ")
        print("%-10s %7d %12d %10.2f  %s" % (b, len(recs), first["index"], first["t"], text[:70]))
    print("fail again on a later build: %d" % again)
    return 0


def regress(a):
    failures, passing = {}, set()
    for line in sys.stdin:
        rec = json.loads(line)
        if rec.get("type") == "failure":
            failures[rec["case"]] = rec
        elif rec.get("type") == "recheck" and not failed(rec):
            passing.add(rec["case"])
    found = [failures[c] for c in failures if c in passing]
    print("fail on the fixed build, pass on the base: %d of %d failing"
          % (len(found), len(failures)))
    for rec in sorted(found, key=lambda r: r["index"]):
        text = rec.get("min", rec["script"]).rstrip("\n").replace("\n", " \\n ")
        print("  %-12s %s %s  %s" % (rec["case"], rec["kind"], rec["sig"], text[:70]))
    return 0


def main():
    p = argparse.ArgumentParser(prog="fuzz")
    sub = p.add_subparsers(dest="cmd", required=True)
    for name in ("campaign", "replay", "explain", "corpus", "recheck", "report",
                 "coverage", "attribute", "regress"):
        s = sub.add_parser(name)
        s.add_argument("--jobs", type=int, default=1)
        s.add_argument("--binary", default=ASAN)
        s.add_argument("--budget", type=int, default=300)
        s.add_argument("--shrink", type=int, default=0)
        s.add_argument("--seed", type=int, default=1)
        s.add_argument("--cases", type=int, default=100)
        s.add_argument("--worker", type=int, default=0)
        s.add_argument("--workers", type=int, default=1)
        s.add_argument("--case", default="1:0")
        s.add_argument("--dir", default="/opt/corpus")
        s.add_argument("--verbose", action="store_true")
        s.add_argument("--leaks", action="store_true")
        s.add_argument("--builds", default="")
        s.add_argument("--label", default="")
        s.add_argument("--checkpoints", default="10,30,100,300,1000,3000,10000")
    a = p.parse_args()
    if a.cmd == "coverage":
        from fuzz import coverage
        return coverage.main(a)
    handlers = {"campaign": campaign, "replay": replay, "explain": explain,
                "corpus": corpus,
                "recheck": recheck, "report": report.main,
                "attribute": attribute, "regress": regress}
    return handlers[a.cmd](a) or 0


if __name__ == "__main__":
    sys.exit(main())
