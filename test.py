#!/usr/bin/env python3
"""
Strict test suite for push_swap (adaptive / simple / medium / complex / --bench).

Usage:
    python3 test_push_swap.py                      # full run
    python3 test_push_swap.py --valgrind           # every run wrapped in valgrind (slow, caps sizes)
    python3 test_push_swap.py --runs 30 --seed 42  # more fuzzing, reproducible
    python3 test_push_swap.py --bin ./push_swap --limit100 700 --limit500 5500

What is verified (strictly):
  * Error cases: exit 1, stdout empty, stderr == "Error\\n" exactly.
  * Silent cases: exit 0, stdout and stderr empty.
  * Output format: only valid op names, one per line, final newline, no blanks/spaces.
  * Simulation: invalid ops (pa/pb on empty stack), useless no-op instructions,
    final state must be sorted ascending with stack b empty.
  * --bench: exactly 5 stderr lines, exact format, disorder value, strategy label,
    total_ops and every per-op counter must match the real stdout.
  * Write failure (stdout = /dev/full): exit 1, "Error\\n", (valgrind: no leaks).
  * Determinism: same input gives same output.
  * Optional op-count limits.
"""
import argparse
import math
import os
import random
import re
import shlex
import subprocess
import sys
import tempfile
from collections import Counter

INT_MIN, INT_MAX = -2147483648, 2147483647
OPS = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr"}
MODES = {"--simple": "Simple", "--medium": "Medium",
         "--complex": "Complex", "--adaptive": "Adaptive"}
COMPLEXITY = {"Simple": "O(n²)", "Medium": "O(n√n)", "Complex": "O(n log n)"}

R_DIS = re.compile(r"^\[bench\] disorder:  (\d+),(\d\d)%$")
R_STR = re.compile(r"^\[bench\] strategy: (Simple|Medium|Complex|Adaptive) / (O\(n²\)|O\(n√n\)|O\(n log n\))$")
R_TOT = re.compile(r"^\[bench\] total_ops : (\d+)$")
R_L1 = re.compile(r"^\[bench\] sa: (\d+) sb: (\d+) ss: (\d+) pa: (\d+) pb: (\d+) ?$")
R_L2 = re.compile(r"^\[bench\] ra: (\d+) rb: (\d+) rr: (\d+) rra: (\d+) rrb: (\d+) rrr: (\d+)$")


# --------------------------------------------------------------------------- #
# Framework
# --------------------------------------------------------------------------- #
class Suite:
    def __init__(self, args):
        self.bin = args.bin
        self.vg = args.valgrind
        self.timeout = args.timeout * (10 if args.valgrind else 1)
        self.checks = 0
        self.fails = []
        self.max_print = 40

    def check(self, cond, msg, cmd=None):
        self.checks += 1
        if not cond:
            self.fails.append((msg, cmd))
        return cond

    def run(self, argv, to_devfull=False):
        """Run the binary. Returns (rc, stdout, stderr, cmdline_str) or rc=None on timeout."""
        cmd = [self.bin] + argv
        log = None
        if self.vg:
            fd, log = tempfile.mkstemp(prefix="vg_", suffix=".log")
            os.close(fd)
            cmd = ["valgrind", "--leak-check=full", "--show-leak-kinds=all",
                   "--errors-for-leak-kinds=all", "--error-exitcode=42",
                   "--log-file=" + log] + cmd
        shown = " ".join(shlex.quote(c) for c in [self.bin] + argv)
        if to_devfull:
            shown += " > /dev/full"
        try:
            if to_devfull:
                with open("/dev/full", "wb") as full:
                    p = subprocess.run(cmd, stdout=full, stderr=subprocess.PIPE,
                                       timeout=self.timeout)
                out = b""
            else:
                p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                   timeout=self.timeout)
                out = p.stdout
        except subprocess.TimeoutExpired:
            self.check(False, f"TIMEOUT after {self.timeout}s", shown)
            return None, "", "", shown
        finally:
            pass
        if log:
            try:
                with open(log, errors="replace") as f:
                    text = f.read()
            finally:
                os.unlink(log)
            ok = (p.returncode != 42 and "ERROR SUMMARY: 0 errors" in text
                  and "no leaks are possible" in text)
            self.check(ok, "VALGRIND reported errors/leaks:\n" + "\n".join(
                l for l in text.splitlines() if "==" in l and
                any(k in l for k in ("lost", "Invalid", "uninit", "Conditional",
                                     "ERROR SUMMARY", "still reachable"))), shown)
        return (p.returncode, out.decode("utf-8", "replace"),
                p.stderr.decode("utf-8", "replace"), shown)

    # ---- expectation helpers ------------------------------------------------
    def expect_error(self, argv, to_devfull=False):
        rc, out, err, cmd = self.run(argv, to_devfull)
        if rc is None:
            return
        self.check(rc == 1, f"expected exit 1, got {rc}", cmd)
        self.check(out == "", f"stdout must be empty on error, got {out[:60]!r}", cmd)
        self.check(err == "Error\n", f"stderr must be exactly 'Error\\n', got {err[:80]!r}", cmd)

    def expect_silent(self, argv):
        rc, out, err, cmd = self.run(argv)
        if rc is None:
            return
        self.check(rc == 0, f"expected exit 0, got {rc}", cmd)
        self.check(out == "", f"stdout must be empty, got {out[:60]!r}", cmd)
        self.check(err == "", f"stderr must be empty, got {err[:60]!r}", cmd)

    def verify_sort(self, argv, nums, strict_determinism=False):
        """Run, then verify everything about a valid sorting run. Returns ops list or None."""
        rc, out, err, cmd = self.run(argv)
        if rc is None:
            return None
        if not self.check(rc == 0, f"expected exit 0, got {rc} (stderr={err[:80]!r})", cmd):
            return None
        mode, bench = parse_flags(argv)

        # --- stdout format
        if not self.check(out == "" or out.endswith("\n"), "stdout must end with newline", cmd):
            return None
        ops = out.split("\n")[:-1] if out else []
        bad = [o for o in ops if o not in OPS]
        if not self.check(not bad, f"invalid instruction(s) in stdout: {bad[:5]!r}", cmd):
            return None

        # --- simulation
        problem = simulate(nums, ops)
        if not self.check(problem is None, f"simulation: {problem}", cmd):
            return None

        # --- stderr
        if bench:
            self.verify_bench(err, nums, ops, mode, cmd)
        else:
            self.check(err == "", f"stderr must be empty without --bench, got {err[:60]!r}", cmd)

        # --- sorted input must print nothing
        if list(nums) == sorted(nums):
            self.check(ops == [], "already sorted input must print 0 instructions", cmd)

        if strict_determinism:
            rc2, out2, _, _ = self.run(argv)
            self.check(out2 == out, "non-deterministic output between two runs", cmd)
        return ops

    def verify_bench(self, err, nums, ops, mode, cmd):
        lines = err.split("\n")
        if not self.check(len(lines) == 6 and lines[5] == "",
                          f"--bench must print exactly 5 lines on stderr, got {len(lines) - 1}", cmd):
            return
        m = [R_DIS.match(lines[0]), R_STR.match(lines[1]), R_TOT.match(lines[2]),
             R_L1.match(lines[3]), R_L2.match(lines[4])]
        for i, mm in enumerate(m):
            if not self.check(mm is not None, f"bench line {i + 1} has wrong format: {lines[i]!r}", cmd):
                return
        d = disorder(nums)
        printed = int(m[0].group(1)) * 100 + int(m[0].group(2))
        accepted = {int(d * 10000), int(d * 10000 + 0.5)}
        self.check(printed in accepted,
                   f"disorder printed {m[0].group(1)},{m[0].group(2)}% but expected "
                   f"{d * 100:.4f}%", cmd)
        label = mode
        if label == "Adaptive":
            comp = "O(n²)" if d < 0.2 else "O(n√n)" if d < 0.5 else "O(n log n)"
        else:
            comp = COMPLEXITY[label]
        self.check(m[1].group(1) == label and m[1].group(2) == comp,
                   f"strategy line is {lines[1]!r}, expected '{label} / {comp}'", cmd)
        self.check(int(m[2].group(1)) == len(ops),
                   f"total_ops={m[2].group(1)} but stdout has {len(ops)} instructions", cmd)
        c = Counter(ops)
        names1 = ["sa", "sb", "ss", "pa", "pb"]
        names2 = ["ra", "rb", "rr", "rra", "rrb", "rrr"]
        got = [int(x) for x in m[3].groups()] + [int(x) for x in m[4].groups()]
        exp = [c[n] for n in names1 + names2]
        self.check(got == exp, f"bench counters {got} != real counts {exp} "
                               f"({names1 + names2})", cmd)


# --------------------------------------------------------------------------- #
# Helpers
# --------------------------------------------------------------------------- #
def parse_flags(argv):
    """Mimic the CLI: up to 2 leading --flags. Returns (mode_label, bench_bool)."""
    mode, bench = "Adaptive", False
    for a in argv[:2]:
        if a in MODES:
            mode = MODES[a]
        elif a == "--bench":
            bench = True
    return mode, bench


def disorder(nums):
    mistakes = total = 0
    n = len(nums)
    for i in range(n):
        for j in range(i + 1, n):
            total += 1
            if nums[i] > nums[j]:
                mistakes += 1
    return 0.0 if total == 0 else mistakes / total


def simulate(nums, ops):
    """Strict checker. Returns None if OK, else a message."""
    a, b = list(nums), []
    for k, o in enumerate(ops):
        at = f"instruction #{k + 1} ({o})"
        if o == "pa":
            if not b:
                return f"{at}: pa on empty b"
            a.insert(0, b.pop(0))
        elif o == "pb":
            if not a:
                return f"{at}: pb on empty a"
            b.insert(0, a.pop(0))
        elif o == "sa":
            if len(a) < 2:
                return f"{at}: useless/invalid (a has {len(a)})"
            a[0], a[1] = a[1], a[0]
        elif o == "sb":
            if len(b) < 2:
                return f"{at}: useless/invalid (b has {len(b)})"
            b[0], b[1] = b[1], b[0]
        elif o == "ss":
            if len(a) < 2 and len(b) < 2:
                return f"{at}: both stacks too small"
            if len(a) >= 2:
                a[0], a[1] = a[1], a[0]
            if len(b) >= 2:
                b[0], b[1] = b[1], b[0]
        elif o == "ra":
            if len(a) < 2:
                return f"{at}: useless/invalid (a has {len(a)})"
            a.append(a.pop(0))
        elif o == "rb":
            if len(b) < 2:
                return f"{at}: useless/invalid (b has {len(b)})"
            b.append(b.pop(0))
        elif o == "rr":
            if len(a) < 2 and len(b) < 2:
                return f"{at}: both stacks too small"
            if len(a) >= 2:
                a.append(a.pop(0))
            if len(b) >= 2:
                b.append(b.pop(0))
        elif o == "rra":
            if len(a) < 2:
                return f"{at}: useless/invalid (a has {len(a)})"
            a.insert(0, a.pop())
        elif o == "rrb":
            if len(b) < 2:
                return f"{at}: useless/invalid (b has {len(b)})"
            b.insert(0, b.pop())
        elif o == "rrr":
            if len(a) < 2 and len(b) < 2:
                return f"{at}: both stacks too small"
            if len(a) >= 2:
                a.insert(0, a.pop())
            if len(b) >= 2:
                b.insert(0, b.pop())
    if b:
        return f"final: stack b not empty ({len(b)} left)"
    if a != sorted(nums):
        return "final: stack a is NOT sorted"
    return None


def uniq(rng, n, lo=-1000, hi=1000):
    return rng.sample(range(lo, hi + 1), n)


def nearly_sorted(rng, n, swaps):
    a = list(range(n))
    for _ in range(swaps):
        i, j = rng.randrange(n), rng.randrange(n)
        a[i], a[j] = a[j], a[i]
    return [x * 3 - 50 for x in a]


def to_args(rng, nums):
    """Randomly split the numbers over several argv entries and/or quoted strings."""
    style = rng.randrange(3)
    if style == 0:
        return [str(x) for x in nums]
    if style == 1:
        return [" ".join(str(x) for x in nums)]
    out, i = [], 0
    while i < len(nums):
        k = rng.randint(1, 4)
        out.append(" ".join(str(x) for x in nums[i:i + k]))
        i += k
    return out


# --------------------------------------------------------------------------- #
# Test sections
# --------------------------------------------------------------------------- #
def section(title):
    print(f"\n=== {title}")


def t_errors(s):
    section("Error cases")
    cases = [
        ["1", "1"], ["a"], ["1", "a"], ["-"], ["+"], ["--1"], ["+-1"], ["-+1"],
        ["2147483648"], ["-2147483649"], ["99999999999999999999"],
        ["-99999999999999999999"], ["1", "2", "3", "3"], ["1 2 2"], ["-0", "0"],
        ["+0", "0"], ["0001", "1"], ["1", "2", "--simple"], [""], ["   "],
        ["1 2", ""], ["", "1"], ["1", "--bench"], ["1.5"], ["0x1"], ["1,2"],
        ["1e3"], ["1-"], ["1+1"], ["- 1"], ["--simple", "--simple", "5", "4"],
        ["--simple", "--medium", "5", "4"], ["--bench", "--bench", "5", "4"],
        ["--adaptive", "--complex", "5", "4"], ["--foo", "5", "4"],
        ["--simple", "--bench", "a"], ["--bench", "--simple", "1", "1"],
        ["--simple", "--foo", "3", "2"], ["---", "1", "2"], ["--", "1", "2"],
        ["3", "2147483648"], ["2147483647", "2147483647"],
        ["-2147483648", "-2147483648"], ["1\t2", "1"],
    ]
    for c in cases:
        s.expect_error(c)


def t_silent(s):
    section("Cases that print nothing and exit 0")
    cases = [
        [], ["42"], ["1", "2", "3"], ["-5"], ["+5"], ["0"], ["-0"],
        [str(INT_MIN), "0", str(INT_MAX)], ["--simple"], ["--medium"],
        ["--complex"], ["--adaptive"], ["--bench"], ["--simple", "--bench"],
        ["--bench", "--simple"], ["--bench", "--adaptive"], ["1 2 3"],
        ["--simple", "1", "2", "3"], ["--complex", "1 2 3 4 5"],
    ]
    for c in cases:
        s.expect_silent(c)


def t_valid_formats(s):
    section("Valid input formats")
    cases = [
        (["3 2 1"], [3, 2, 1]),
        (["  3   2  1 "], [3, 2, 1]),
        (["3 2", "1"], [3, 2, 1]),
        (["3", "2 1"], [3, 2, 1]),
        (["+3", "-2", "1"], [3, -2, 1]),
        (["0001", "2", "-0003"], [1, 2, -3]),
        ([str(INT_MAX), str(INT_MIN), "0"], [INT_MAX, INT_MIN, 0]),
        (["5 4", "3", "2 1"], [5, 4, 3, 2, 1]),
        (["2", "1"], [2, 1]),
        (["1", "3", "2"], [1, 3, 2]),
        (["-1", "-2", "-3", "-4", "-5"], [-1, -2, -3, -4, -5]),
        (["+0", "-1"], [0, -1]),
    ]
    for flags in ([], ["--simple"], ["--medium"], ["--complex"], ["--adaptive"],
                  ["--bench"], ["--bench", "--complex"], ["--medium", "--bench"]):
        for args, nums in cases:
            s.verify_sort(flags + args, nums)


def t_small_exhaustive(s, vg):
    section("Exhaustive permutations (n = 2..5), every mode")
    import itertools
    sizes = (2, 3, 4) if vg else (2, 3, 4, 5)
    for n in sizes:
        for perm in itertools.permutations(range(n)):
            nums = [p - 2 for p in perm]
            for flag in ("--simple", "--medium", "--complex", "--adaptive"):
                s.verify_sort([flag] + [str(x) for x in nums], nums)


def t_bench_consistency(s, rng):
    section("--bench consistency + adaptive thresholds")
    cases = []
    for n in (10, 20, 50, 100):
        for swaps in (1, 2, 5, n // 4, n // 2, n):
            cases.append(nearly_sorted(rng, n, swaps))
        cases.append(list(range(n, 0, -1)))
        cases.append(list(range(1, n + 1)))
        cases.append(uniq(rng, n))
    for nums in cases:
        flags = rng.choice([["--bench"], ["--bench", "--adaptive"],
                            ["--adaptive", "--bench"], ["--bench", "--simple"],
                            ["--medium", "--bench"], ["--complex", "--bench"]])
        s.verify_sort(flags + [str(x) for x in nums], nums)


def t_fuzz(s, rng, runs, big):
    section(f"Fuzz ({runs} runs per size/mode)")
    sizes = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 15, 20, 50, 100]
    if not s.vg:
        sizes += [200, 500] + ([1000] if big else [])
    modes = [None, "--simple", "--medium", "--complex", "--adaptive"]
    for n in sizes:
        r = runs if n <= 100 else max(1, runs // 3)
        for mode in modes:
            if mode == "--simple" and n > 200 and s.vg:
                continue
            for _ in range(r):
                kind = rng.randrange(6)
                if kind == 0:
                    nums = uniq(rng, n)
                elif kind == 1:
                    nums = nearly_sorted(rng, n, max(1, n // 10))
                elif kind == 2:
                    nums = sorted(uniq(rng, n), reverse=True)
                elif kind == 3:
                    nums = sorted(uniq(rng, n))
                elif kind == 4:
                    pool = [INT_MIN, INT_MAX, 0, -1, 1] + rng.sample(range(-10**6, 10**6), max(0, n))
                    nums = rng.sample(pool[:max(n, 1)] if n >= 1 else [], n) if n <= len(pool) else pool
                    nums = list(dict.fromkeys(nums))[:n] or [0]
                else:
                    nums = uniq(rng, n, -10**9, 10**9)
                args = to_args(rng, nums)
                flags = []
                if mode:
                    flags.append(mode)
                if rng.random() < 0.4:
                    flags.insert(rng.randint(0, len(flags)), "--bench")
                s.verify_sort(flags + args, nums, strict_determinism=(rng.random() < 0.1))


def t_devfull(s):
    section("Write failure (stdout=/dev/full) -> Error + no leaks")
    if not os.path.exists("/dev/full"):
        print("  /dev/full not available, skipped")
        return
    inputs = [[5, 4, 3, 2, 1], [2, 1], [3, 1, 2], list(range(30, 0, -1)),
              random.Random(7).sample(range(100), 100), list(range(100, 0, -1))]
    for nums in inputs:
        for flag in ("--simple", "--medium", "--complex", "--adaptive", None):
            argv = ([flag] if flag else []) + [str(x) for x in nums]
            s.expect_error(argv, to_devfull=True)
            s.expect_error(["--bench"] + argv, to_devfull=True)


def t_limits(s, rng, args):
    section("Operation counts (random inputs)")
    for n, limit in ((100, args.limit100), (500, args.limit500)):
        if s.vg and n > 100:
            continue
        for flag in ("--simple", "--medium", "--complex", "--adaptive"):
            counts = []
            for _ in range(args.stat_runs):
                nums = rng.sample(range(-10**5, 10**5), n)
                ops = s.verify_sort([flag] + [str(x) for x in nums], nums)
                if ops is not None:
                    counts.append(len(ops))
            if not counts:
                continue
            mx = max(counts)
            line = (f"  n={n:<4} {flag:<10} min={min(counts):<6} "
                    f"avg={sum(counts) // len(counts):<6} max={mx}")
            if limit and flag in ("--complex", "--adaptive"):
                ok = s.check(mx <= limit, f"{flag} n={n}: max {mx} ops exceeds limit {limit}",
                             f"{flag} with n={n}")
                line += f"   limit {limit}: {'OK' if ok else 'FAIL'}"
            print(line)


# --------------------------------------------------------------------------- #
def main():
    ap = argparse.ArgumentParser(description="Strict push_swap tester")
    ap.add_argument("--bin", default="./push_swap")
    ap.add_argument("--valgrind", action="store_true", help="wrap EVERY run in valgrind")
    ap.add_argument("--runs", type=int, default=10, help="fuzz runs per size/mode")
    ap.add_argument("--seed", type=int, default=None)
    ap.add_argument("--timeout", type=float, default=10.0)
    ap.add_argument("--big", action="store_true", help="also test n=1000")
    ap.add_argument("--limit100", type=int, default=0, help="max ops for n=100 (complex/adaptive)")
    ap.add_argument("--limit500", type=int, default=0, help="max ops for n=500 (complex/adaptive)")
    ap.add_argument("--stat-runs", type=int, default=20)
    args = ap.parse_args()

    if not (os.path.isfile(args.bin) and os.access(args.bin, os.X_OK)):
        sys.exit(f"cannot execute {args.bin!r} (build it first or pass --bin)")
    if args.valgrind and not shutil_which("valgrind"):
        sys.exit("valgrind not found")

    seed = args.seed if args.seed is not None else random.randrange(10**9)
    rng = random.Random(seed)
    print(f"seed = {seed}   (rerun with --seed {seed} to reproduce)")

    s = Suite(args)
    t_errors(s)
    t_silent(s)
    t_valid_formats(s)
    t_small_exhaustive(s, args.valgrind)
    t_bench_consistency(s, rng)
    t_fuzz(s, rng, args.runs, args.big)
    t_devfull(s)
    t_limits(s, rng, args)

    print("\n" + "=" * 70)
    print(f"{s.checks} checks, {len(s.fails)} failed")
    seen = set()
    shown = 0
    for msg, cmd in s.fails:
        key = (msg.split(":")[0][:60], (cmd or "")[:40])
        if key in seen:
            continue
        seen.add(key)
        shown += 1
        if shown > s.max_print:
            print(f"... and more (showing first {s.max_print} distinct failures)")
            break
        print(f"\n[FAIL] {msg}")
        if cmd:
            c = cmd if len(cmd) < 300 else cmd[:300] + " ..."
            print(f"       cmd: {c}")
    sys.exit(1 if s.fails else 0)


def shutil_which(name):
    from shutil import which
    return which(name)


if __name__ == "__main__":
    main()