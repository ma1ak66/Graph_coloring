"""Benchmark harness, Wilcoxon tests and log-log plot. Run from the project root."""
import csv, statistics, subprocess, sys
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from scipy.stats import wilcoxon
sys.path.insert(0, "sara_nabil")
from ilp import solve

meta = list(csv.DictReader(open("classification.csv")))
rows = []
for m in meta:
    path = f"instances/{m['instance']}.col"
    r = {"instance": m["instance"], "n": int(m["n"]), "m": int(m["m"])}
    for algo, seeds in (("wp", 5), ("dsatur", 5), ("tabu", 5)):
        runs = [subprocess.check_output(["./color", algo, path, str(s)], text=True).split() for s in range(seeds)]
        r[algo + "_k"] = statistics.median(int(x[0]) for x in runs)
        r[algo + "_ms"] = statistics.median(float(x[1]) for x in runs)
    if r["n"] <= 100:
        i = solve(path, 30)
        r.update(ilp_ub=i["ub"], ilp_lb=i["lb"], ilp_opt=i["optimal"], ilp_ms=round(i["ms"], 2))
    else:
        r.update(ilp_ub="", ilp_lb="", ilp_opt="", ilp_ms="")
    rows.append(r); print(r, flush=True)

with open("results.csv", "w", newline="") as f:
    w = csv.DictWriter(f, rows[0].keys()); w.writeheader(); w.writerows(rows)

def test(a, b):
    d = [r[a] - r[b] for r in rows]
    nz = sum(x != 0 for x in d)
    return f"{a} vs {b}: nonzero={nz}, p={wilcoxon(d).pvalue:.4g}" if nz else f"{a} vs {b}: identical"
opt = [r for r in rows if r["ilp_opt"] == 1]
lines = [test("dsatur_k", "tabu_k"), test("wp_k", "dsatur_k"), test("dsatur_ms", "tabu_ms"),
         f"instances solved optimally by ILP: {len(opt)}"]
for a in ("wp", "dsatur", "tabu"):
    lines.append(f"{a}: optimal on {sum(r[a+'_k'] == r['ilp_ub'] for r in opt)}/{len(opt)}, "
                 f"mean gap {statistics.mean(r[a+'_k'] - r['ilp_ub'] for r in opt):.2f}, "
                 f"median ms {statistics.median(r[a+'_ms'] for r in opt):.3f}")
lines.append(f"ILP median ms (solved): {statistics.median(r['ilp_ms'] for r in opt):.1f}")
open("stats.txt", "w").write("\n".join(lines) + "\n"); print("\n".join(lines))

for key, label in (("dsatur_ms", "DSatur"), ("tabu_ms", "TabuCol"), ("ilp_ms", "ILP (HiGHS)")):
    pts = [(r["n"], r[key]) for r in rows if r[key] != ""]
    plt.loglog(*zip(*pts), "o", label=label)
plt.xlabel("vertices"); plt.ylabel("time (ms)"); plt.legend(); plt.tight_layout()
plt.savefig("loglog.png", dpi=150)
