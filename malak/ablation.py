"""Ablation: switch TabuCol components off one at a time. Run from the project root."""
import csv, statistics, subprocess
CONFIGS = {"full": [10, 0.6, 1, 1], "no_aspiration": [10, 0.6, 0, 1], "fixed_tenure": [10, 0.6, 1, 0],
           "lambda_0": [10, 0.0, 1, 1], "short_tabu": [1, 0.0, 1, 1]}
with open("ablation.csv", "w", newline="") as f:
    w = csv.writer(f); w.writerow(["instance", "config", "mean_colors", "best_colors", "mean_ms"])
    for inst in ["queen8_8", "queen9_9", "rand125_5", "rand250_5"]:
        for name, (L, lam, asp, rnd) in CONFIGS.items():
            runs = [subprocess.check_output(["./color", "tabu", f"instances/{inst}.col", str(s), "100000",
                    str(L), str(lam), str(asp), str(rnd)], text=True).split() for s in range(5)]
            k = [int(r[0]) for r in runs]
            w.writerow([inst, name, statistics.mean(k), min(k), round(statistics.mean(float(r[1]) for r in runs), 2)])
