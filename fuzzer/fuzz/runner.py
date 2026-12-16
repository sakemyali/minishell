import hashlib
import os
import re
import shutil
import signal
import stat
import subprocess
import time

from fuzz.gen import ENV
from fuzz.lex import script_out_of_scope
from fuzz.norm import normalise_minishell, normalise_listings

WORK = "/work"
BOX = WORK + "/box"
TMP = "/tmp"
SAN = "/scratch/san"
TIMEOUT = 5
BASH = ["bash", "--norc", "--noprofile", "--noediting", "-i", "+H"]
BASH_PREAMBLE = "set -f\nIFS=\nunset HISTFILE\n"
FIXTURES = {
    "in.txt": ("alpha\nbeta\ngamma a\n", 0o644),
    "two.txt": ("b\na\n", 0o644),
    "ro.txt": ("ro\n", 0o444),
    "noperm": ("secret\n", 0o000),
    "exe.sh": ("#!/bin/sh\necho exe\n", 0o755),
    "plain.txt": ("#!/bin/sh\necho plain\n", 0o644),
}
SAN_OPTS = {
    "ASAN_OPTIONS": "detect_leaks=0:log_path=" + SAN + "/asan",
    "UBSAN_OPTIONS": "print_stacktrace=1:log_path=" + SAN + "/ubsan",
}


def empty_dir(path):
    os.makedirs(path, exist_ok=True)
    for name in os.listdir(path):
        full = os.path.join(path, name)
        if os.path.isdir(full) and not os.path.islink(full):
            os.chmod(full, 0o755)
            shutil.rmtree(full)
        else:
            os.unlink(full)


def reset():
    for root, dirs, _ in os.walk(WORK):
        for d in dirs:
            os.chmod(os.path.join(root, d), 0o755)
    empty_dir(WORK)
    empty_dir(BOX)
    empty_dir(TMP)
    empty_dir(SAN)
    os.mkdir(os.path.join(BOX, "sub"))
    for name, (text, mode) in FIXTURES.items():
        path = os.path.join(BOX, name)
        with open(path, "w") as f:
            f.write(text)
        os.chmod(path, mode)


def base_env():
    env = {"PATH": "/usr/local/bin:/usr/bin:/bin", "HOME": BOX,
           "USER": "fuzz", "TERM": "dumb", "LC_ALL": "C", "PWD": BOX,
           "COLUMNS": "100000"}
    env.update(ENV)
    env.update(SAN_OPTS)
    return env


def run(argv, stdin, env, timeout):
    proc = subprocess.Popen(argv, stdin=subprocess.PIPE,
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                            cwd=BOX, env=env, start_new_session=True)
    try:
        out, err = proc.communicate(stdin.encode(), timeout=timeout)
        hung = False
    except subprocess.TimeoutExpired:
        os.killpg(proc.pid, signal.SIGKILL)
        out, err = proc.communicate()
        hung = True
    try:
        os.killpg(proc.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass
    return {"out": out.decode("utf-8", "replace"),
            "err": err.decode("utf-8", "replace"),
            "status": proc.returncode, "hung": hung}


def snapshot():
    files = {}
    for top in (WORK, TMP):
        for root, dirs, names in os.walk(top):
            for name in sorted(dirs + names):
                full = os.path.join(root, name)
                files[full] = describe(full)
    return files


def describe(path):
    st = os.lstat(path)
    mode = oct(stat.S_IMODE(st.st_mode))
    if stat.S_ISDIR(st.st_mode):
        return "dir " + mode
    if not os.access(path, os.R_OK):
        return "unreadable " + mode
    with open(path, "rb") as f:
        data = normalise_listings(f.read().decode("utf-8", "replace")).encode()
    if len(data) <= 200:
        return "file " + mode + " " + repr(data.decode("utf-8", "replace"))
    return "file " + mode + " sha1:" + hashlib.sha1(data).hexdigest()


ASAN_ERR = re.compile(r"ERROR: (?:AddressSanitizer: ([\w-]+)|(LeakSanitizer))")
FRAME = re.compile(r"#\d+ 0x[0-9a-f]+ in (\S+) (/opt/build/[^\s:]+:\d+)")
UBSAN_ERR = re.compile(r"([^\s:]+:\d+):\d+: runtime error: (.*)")


def sanitizer_reports():
    reports = []
    for name in sorted(os.listdir(SAN)):
        with open(os.path.join(SAN, name), errors="replace") as f:
            reports.append(f.read())
    return reports


def short_path(path):
    return re.sub(r"^/opt/build/\w+/", "", path)


def sanitizer_signature(text):
    m = ASAN_ERR.search(text)
    if m:
        frame = FRAME.search(text, m.end())
        where = frame.group(1) if frame else "?"
        return "asan " + (m.group(1) or "leak") + " in " + where
    m = UBSAN_ERR.search(text)
    if m:
        return "ubsan " + short_path(m.group(1)) + " " + m.group(2)[:60]
    return "sanitizer report"


def run_minishell(script, binary):
    reset()
    res = run([binary], script, base_env(), TIMEOUT)
    res["files"] = snapshot()
    res["san"] = sanitizer_reports()
    if UBSAN_ERR.search(res["err"]):
        res["san"].append(res["err"])
    return res


def run_bash(script):
    reset()
    res = run(BASH, BASH_PREAMBLE + script, base_env(), TIMEOUT)
    res["files"] = snapshot()
    return res


def diff_channels(script, bash, mini):
    out = normalise_listings(normalise_minishell(mini["out"], script))
    channels = []
    if bash["files"] != mini["files"]:
        channels.append("files")
    if normalise_listings(bash["out"]) != out:
        channels.append("stdout")
    if bash["status"] != mini["status"]:
        channels.append("status")
    return channels


def verdict(script, bash, mini):
    if bash["hung"]:
        return {"kind": "skip", "sig": "bash timed out"}
    if mini["san"]:
        return {"kind": "sanitizer", "sig": sanitizer_signature(mini["san"][0])}
    if mini["hung"]:
        return {"kind": "hang", "sig": "timeout"}
    if mini["status"] < 0:
        return {"kind": "crash", "sig": "signal %d" % -mini["status"]}
    if script_out_of_scope(script):
        return {"kind": "ok", "sig": "out of scope"}
    channels = diff_channels(script, bash, mini)
    if channels:
        return {"kind": "diff", "sig": channels[0], "channels": channels}
    return {"kind": "ok", "sig": ""}


def check(script, binary):
    start = time.monotonic()
    bash = run_bash(script)
    mini = run_minishell(script, binary)
    v = verdict(script, bash, mini)
    v["ms"] = int((time.monotonic() - start) * 1000)
    return v, bash, mini


def failed(v):
    return v["kind"] not in ("ok", "skip")
