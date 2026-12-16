import json
import re
import sys

from fuzz.lex import command_lines, lex

KEEP = {"echo", "cd", "pwd", "export", "unset", "env", "exit", "cat", "wc",
        "grep", "head", "tr", "sort", "true", "false", "ls", "printf",
        "/bin/echo", "-n"}


def shape(word):
    out = ""
    for part in re.findall(r"'[^']*'|\"[^\"]*\"|\$\{\w+\}|\$\w+|\$\?|[^'\"$]+|\$",
                           word):
        if part[0] in "'\"":
            inner = shape(part[1:-1]) if part[0] == '"' else "w"
            out += part[0] + (inner if len(part) > 2 else "") + part[0]
        elif part == "$?":
            out += "$?"
        elif part[0] == "$" and len(part) > 1:
            out += "$V"
        elif part.isdigit():
            out += "n"
        else:
            out += "w"
    return re.sub(r"w+", "w", out)


def skeleton(script):
    parts = []
    for line in command_lines(script):
        toks, _ = lex(line)
        words = []
        for kind, val in toks:
            if kind == "op" or val in KEEP:
                words.append(val)
            else:
                words.append(shape(val))
        parts.append(" ".join(words))
    return " ; ".join(parts)


def bucket_key(rec):
    return "%s | %s | %s" % (rec["kind"], rec["sig"], skeleton(rec["min"]))


def load(stream):
    failures, workers = [], []
    for line in stream:
        line = line.strip()
        if not line.startswith("{"):
            continue
        rec = json.loads(line)
        if rec["type"] == "failure":
            failures.append(rec)
        elif rec["type"] == "done":
            workers.append(rec)
    return failures, workers


def buckets_of(failures):
    buckets = {}
    for rec in failures:
        if "min" not in rec:
            continue
        b = buckets.setdefault(bucket_key(rec), {"count": 0, "first": rec})
        b["count"] += 1
        if (rec["t"], rec["index"]) < (b["first"]["t"], b["first"]["index"]):
            b["first"] = rec
    return buckets


def main(a):
    failures, workers = load(sys.stdin)
    cases = sum(w["cases"] for w in workers)
    wall = max([w["seconds"] for w in workers] or [0])
    kinds = {}
    for rec in failures:
        kinds[rec["kind"] + " " + rec["sig"]] = kinds.get(rec["kind"] + " " + rec["sig"], 0) + 1
    print("cases %d, failing %d, wall %.0f s, workers %d" % (cases, len(failures), wall, len(workers)))
    for k in sorted(kinds, key=lambda k: -kinds[k]):
        print("  %6d  %s" % (kinds[k], k))
    shrunk = sum(1 for r in failures if "min" in r)
    buckets = buckets_of(failures)
    print("minimised %d, distinct buckets %d" % (shrunk, len(buckets)))
    for key, b in sorted(buckets.items(), key=lambda kv: kv[1]["first"]["t"]):
        first = b["first"]
        print("\n[%s]  x%d  first: case %s (index %d, %.1f s)" % (
            key, b["count"], first["case"], first["index"], first["t"]))
        for line in first["min"].rstrip("\n").split("\n"):
            print("    " + line)
    return 0
