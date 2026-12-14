#!/usr/bin/env python3
import subprocess, itertools, random, sys, shutil, re
from collections import Counter

PS = "./push_swap"
fails = 0      # correctness failures
perfs = 0      # performance warnings
VALID = {"sa","sb","ss","pa","pb","ra","rb","rr","rra","rrb","rrr"}

# ---- EDIT THESE to match your subject --------------------------------
PERF_ADAPTIVE = {100: 700, 500: 5500}          # random input, adaptive
PERF_SMALL    = {2: 1, 3: 3, 4: 8, 5: 12}      # adaptive, worst case
# -----------------------------------------------------------------------

def run(args, timeout=60):
    p = subprocess.run([PS] + args, capture_output=True, text=True,
                       encoding="utf-8", timeout=timeout)
    return p.returncode, p.stdout, p.stderr

def fail(msg):
    global fails; fails += 1; print("FAIL", msg)

def perf(msg):
    global perfs; perfs += 1; print("PERF", msg)

def nums_of(args):
    return [int(t) for t in " ".join(args).split() if not t.startswith("--")]

def parse_ops(out):
    if out == "": return []
    if not out.endswith("\n") or "\n\n" in out: return None
    return out[:-1].split("\n")

def simulate(nums, ops):
    a, b = nums[:], []
    for op in ops:
        if op not in VALID: return None
        if   op == "sa" and len(a) > 1: a[0], a[1] = a[1], a[0]
        elif op == "sb" and len(b) > 1: b[0], b[1] = b[1], b[0]
        elif op == "ss":
            if len(a) > 1: a[0], a[1] = a[1], a[0]
            if len(b) > 1: b[0], b[1] = b[1], b[0]
        elif op == "pa" and b: a.insert(0, b.pop(0))
        elif op == "pb" and a: b.insert(0, a.pop(0))
        elif op == "ra" and a: a.append(a.pop(0))
        elif op == "rb" and b: b.append(b.pop(0))
        elif op == "rr":
            if a: a.append(a.pop(0))
            if b: b.append(b.pop(0))
        elif op == "rra" and a: a.insert(0, a.pop())
        elif op == "rrb" and b: b.insert(0, b.pop())
        elif op == "rrr":
            if a: a.insert(0, a.pop())
            if b: b.insert(0, b.pop())
    return a == sorted(nums) and not b

def disorder(l):
    n = len(l)
    inv = sum(1 for i in range(n) for j in range(i+1, n) if l[i] > l[j])
    return inv / (n*(n-1)/2) if n > 1 else 0.0

# ---------- helpers for each expected behaviour ----------
def expect_error(args, label=None):
    try: rc, out, err = run(args)
    except subprocess.TimeoutExpired: return fail(f"error {args}: TIMEOUT")
    if rc < 0:               fail(f"error {args}: CRASH signal {-rc}")
    elif out != "":          fail(f"error {args}: stdout not empty: {out!r}")
    elif err != "Error\n":   fail(f"error {args}: stderr={err!r} (want 'Error\\n')")
    elif rc != 1:            fail(f"error {args}: exit code {rc} (want 1)")

def expect_silent(args):
    try: rc, out, err = run(args)
    except subprocess.TimeoutExpired: return fail(f"silent {args}: TIMEOUT")
    if rc != 0 or out != "" or err != "":
        fail(f"silent {args}: rc={rc} stdout={out!r} stderr={err!r}")

def expect_sorted(args, name=None, perf_limit=None):
    """Run, verify valid + sorts correctly. Returns op count or None."""
    name = name or str(args[:6])
    try: rc, out, err = run(args)
    except subprocess.TimeoutExpired:
        fail(f"{name}: TIMEOUT"); return None
    if rc < 0:  fail(f"{name}: CRASH signal {-rc}"); return None
    if rc != 0: fail(f"{name}: exit code {rc}, stderr={err!r}"); return None
    ops = parse_ops(out)
    if ops is None: fail(f"{name}: bad output format (blank line / no final \\n)"); return None
    ok = simulate(nums_of(args), ops)
    if ok is None: fail(f"{name}: invalid instruction in output"); return None
    if not ok:     fail(f"{name}: NOT SORTED"); return None
    if perf_limit is not None and len(ops) > perf_limit:
        perf(f"{name}: {len(ops)} ops > {perf_limit}")
    return len(ops)

S = lambda l: [str(x) for x in l]
MODES = ["--simple", "--medium", "--complex", "--adaptive", None]
fl = lambda m: [m] if m else []

# =========================================================
print("== 1. error cases (stderr 'Error\\n', stdout empty, exit 1) ==")
for a in [["abc"], ["1","a"], ["1","1"], ["1","2","1"], ["2147483648"],
          ["-2147483649"], ["99999999999999999999"], [""], ["1",""], ["+"],
          ["-"], ["1-2"], ["--"], ["--bad","1"], ["1.5"], ["0x10"],
          ["1","2","3","3"], ["1 2 2"], ["1 a"], [" "], ["--bench","abc"],
          ["-0","0"], ["+0","0"], ["+5","5"], ["007","7"],
          ["--simple","--medium","1"], ["--bench","--bench","1"],
          ["--simple","--simple","1"], ["--bench","--simple","--medium","1"],
          ["--Bench","1"], ["-bench","1"], ["--bench","1","--bench"],
          ["3","2","--bench"], ["--bench","1","1"], ["1","2","3","--simple"],
          ["2147483647","2147483648"], ["--complex","1","x"]]:
    expect_error(a)

print("== 2. no numbers -> print nothing, exit 0 ==")
for a in [[], ["--bench"], ["--simple"], ["--medium"], ["--complex"],
          ["--adaptive"], ["--bench","--simple"]]:
    expect_silent(a)

print("== 3. already sorted / single value -> no output ==")
for a in [["0"], ["42"], ["1","2","3"], ["-5","0","7"], ["1 2 3"],
          ["-2147483648","2147483647"], ["+1","+2"], ["0000000000000000000001"],
          ["--bench","1"], ["--simple","1","2"], ["--bench","--medium","1","2","3"]]:
    try: rc, out, err = run(a)
    except subprocess.TimeoutExpired: fail(f"sorted {a}: TIMEOUT"); continue
    if rc != 0 or out != "": fail(f"sorted {a}: rc={rc} stdout={out!r}")
    if "--bench" in a and "[bench]" not in err: fail(f"sorted {a}: no bench on stderr")
    if "--bench" not in a and err != "": fail(f"sorted {a}: stderr={err!r}")

print("== 4. every permutation n=2..7, every mode ==")
for n in range(2, 8):
    for m in MODES:
        worst = 0
        for p in itertools.permutations(range(n)):
            lim = PERF_SMALL.get(n) if m in ("--adaptive", None) else None
            r = expect_sorted(fl(m) + S(p), f"perm {m} {p}", lim)
            if r is None: break
            worst = max(worst, r)
        print(f"   n={n} {str(m):11s} worst={worst}")

print("== 5. formats and value edges ==")
expect_sorted(S([2147483647, -2147483648, 0]))
expect_sorted(S([2147483647, -2147483648, 0, -1, 1]))
expect_sorted(S([-1, -5, -3, -10, -7]))
expect_sorted(["+3", "+1", "+2"])
expect_sorted(["3 2 1"])
expect_sorted(["3 2", "1", "5 4"])
expect_sorted(["  3   2    1  "])
expect_sorted(["007", "1", "-0003"])
expect_sorted(["--bench", "3 2 1"])
expect_sorted(["--simple", "3 2 1"])
expect_sorted(["--bench", "--medium", "5 4 3 2 1"])
expect_sorted(["--medium", "--bench", "5 4 3 2 1"])
expect_sorted(["--complex", "--bench", "5", "4", "3", "2", "1"])
expect_sorted(["--bench", "--complex", "5", "4", "3", "2", "1"])
big = random.Random(7).sample(range(-5000, 5000), 500)
expect_sorted([" ".join(S(big))], "one quoted arg of 500 numbers")
expect_sorted(S(big[:250]) + [" ".join(S(big[250:]))], "mixed 250 + quoted 250")

print("== 6. big inputs, every mode ==")
random.seed(1337)
def patterns(n):
    base = list(range(-n // 2, n - n // 2))
    near = base[:]
    for _ in range(max(1, n // 20)):
        i, j = random.randrange(n), random.randrange(n); near[i], near[j] = near[j], near[i]
    return {"sorted-but-last": base[1:] + base[:1], "reverse": base[::-1], "nearly": near,
            "random": random.sample(range(-10**6, 10**6), n),
            "extremes": random.sample(range(-2**31, 2**31), n),
            "same-parity": [x*2 for x in random.sample(range(n), n)]}
for n in (7, 10, 50, 100, 500, 1000):
    for pname, data in patterns(n).items():
        for m in MODES:
            if m == "--simple" and n > 500: continue
            r = expect_sorted(fl(m) + S(data), f"n={n} {pname} {m}")
            if r is not None and n in (100, 500):
                print(f"   n={n:4d} {pname:15s} {str(m):11s} -> {r}")

print("== 7. repeated random runs (adaptive) vs your limits ==")
w = {100: 0, 500: 0}
for n, runs in ((100, 30), (500, 10)):
    for _ in range(runs):
        r = expect_sorted(S(random.sample(range(-10000, 10000), n)),
                          f"rand{n}", PERF_ADAPTIVE.get(n))
        w[n] = max(w[n], r or 0)
print(f"   worst 100 = {w[100]}   worst 500 = {w[500]}")

print("== 8. bench output ==")
rc, out, err = run(["--bench", "3", "2", "1"])
if "[bench]" not in err or "[bench]" in out: fail(f"bench must go to stderr only: {err!r}")
rc, out, err = run(["--bench", "1"])
if "[bench]" not in err: fail(f"'./push_swap --bench 1' printed no bench: {err!r}")

# stdout identical with and without --bench
d = S(random.sample(range(1000), 60))
if run(d)[1] != run(["--bench"] + d)[1]: fail("--bench changes stdout")

# forced-mode labels
for flag, label in (("--simple", "Simple / O(n²)"), ("--medium", "Medium / O(n√n)"),
                    ("--complex", "Complex / O(n log n)")):
    err = run(["--bench", flag] + d)[2]
    if label not in err: fail(f"bench label for {flag}: want {label!r}, stderr={err!r}")
    err = run([flag, "--bench"] + d)[2]
    if label not in err: fail(f"bench label (flag order) {flag}: stderr={err!r}")

# adaptive label must follow the disorder thresholds 0.2 / 0.5
n = 60
cases = {"O(n²)":      list(range(int(n*.3)))[::-1] + list(range(int(n*.3), n)),     # ~0.09
         "O(n√n)":     list(range(int(n*.55)))[::-1] + list(range(int(n*.55), n)),   # ~0.30
         "O(n log n)": list(range(n))[::-1]}                                          # 1.0
for cx, data in cases.items():
    err = run(["--bench"] + S(data))[2]
    if "Adaptive" not in err or cx not in err:
        fail(f"adaptive label: disorder={disorder(data):.2f} want {cx}, got {err.splitlines()[1:2]}")

# printed disorder value, counters and total_ops must match reality
for data in (random.sample(range(1000), 40), cases["O(n√n)"], cases["O(n²)"]):
    for m in ("--simple", "--medium", "--complex", "--adaptive"):
        rc, out, err = run(["--bench", m] + S(data))
        ops = parse_ops(out) or []
        mm = re.search(r"disorder:\s*(\d+),(\d\d)%", err)
        if not mm or abs(int(mm[1])*100 + int(mm[2]) - int(disorder(data)*10000)) > 1:
            fail(f"bench disorder wrong ({m}): {err.splitlines()[:1]} vs {disorder(data)*100:.2f}%")
        t = re.search(r"total_ops\s*:\s*(\d+)", err)
        if not t or int(t[1]) != len(ops):
            fail(f"bench total_ops {t[1] if t else None} != real {len(ops)} ({m})")
        got = {k: int(v) for k, v in re.findall(r"\b(sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr):\s*(\d+)", err)}
        real = Counter(ops)
        for k in VALID:
            if got.get(k) != real.get(k, 0):
                fail(f"bench counter {k}: printed {got.get(k)} real {real.get(k, 0)} ({m})")

print("== 9. wasteful patterns in output (n=100 random, adaptive) ==")
ops = parse_ops(run(S(random.sample(range(1000), 100)))[1])
cancel = {("ra","rra"),("rra","ra"),("rb","rrb"),("rrb","rb"),("pa","pb"),("pb","pa"),
          ("sa","sa"),("sb","sb")}
c = sum(1 for x, y in zip(ops, ops[1:]) if (x, y) in cancel)
if c: perf(f"{c} adjacent cancelling pairs (ra/rra, pa/pb ...) in output")

print("== 10. valgrind ==")
if shutil.which("valgrind"):
    runs = [["3","2","1"], ["1","1"], ["abc"], ["1","2","1"], ["1","2","abc"],
            ["--bad","1"], ["3 2 1"], ["--bench","5","4","3","2","1"],
            ["--bench"], ["--simple"], ["1","2","3"],
            ["--simple"] + S(random.sample(range(100), 50)),
            ["--medium"] + S(random.sample(range(100), 50)),
            ["--complex"] + S(random.sample(range(100), 50)),
            ["--bench"] + S(random.sample(range(100), 50))]
    for a in runs:
        p = subprocess.run(["valgrind", "--leak-check=full", "--show-leak-kinds=all",
                            "--errors-for-leak-kinds=all", "--error-exitcode=42", PS] + a,
                           capture_output=True, text=True)
        if p.returncode == 42:
            fail(f"valgrind {a[:4]}...: leak or memory error\n" +
                 "\n".join(l for l in p.stderr.splitlines() if "lost" in l or "Invalid" in l or "uninit" in l))
else:
    print("   valgrind not installed: skipped")

print(f"\n==> {fails} FAILURE(S), {perfs} PERF WARNING(S)")
sys.exit(1 if fails else 0)