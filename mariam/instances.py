"""Generates benchmark instances in DIMACS format and classifies them.

Note on benchmark sources:
- myciel3..myciel7 and queen5_5..queen9_9 are classic benchmark graphs with known chromatic numbers.
- rand* instances are synthetically generated Erdos-Renyi G(n, p) graphs (NOT official DIMACS benchmarks).
  Either replace/supplement them with official DIMACS instances (e.g., DSJC125.1, DSJC125.5, DSJC250.5)
  or state clearly in the paper that they are synthetically generated random graphs.
"""
import csv
import pathlib
import random

KNOWN_QUEEN_CHI = {5: 5, 6: 7, 7: 7, 8: 9, 9: 10}


def write(path, n, edges):
    path.write_text(
        f"p edge {n} {len(edges)}\n"
        + "".join(f"e {u + 1} {v + 1}\n" for u, v in sorted(edges))
    )


def mycielski(k):  # myciel3 = Grotzsch graph, chromatic number k+1
    n, E = 2, [(0, 1)]
    for _ in range(k - 1):
        E = (
            E
            + [(u, v + n) for u, v in E]
            + [(v, u + n) for u, v in E]
            + [(n + i, 2 * n) for i in range(n)]
        )
        n = 2 * n + 1
    return n, E


def queen(k):
    c = [(r, q) for r in range(k) for q in range(k)]
    return k * k, [
        (i, j)
        for i, (a, b) in enumerate(c)
        for j, (x, y) in enumerate(c)
        if i < j and (a == x or b == y or abs(a - x) == abs(b - y))
    ]


def gnp(n, p, seed):
    r = random.Random(seed)
    return n, [(i, j) for i in range(n) for j in range(i + 1, n) if r.random() < p]


def main(out="instances"):
    d = pathlib.Path(out)
    d.mkdir(exist_ok=True)
    items = [(f"myciel{k}", "mycielski", mycielski(k), k + 1) for k in range(3, 8)]
    items += [(f"queen{k}_{k}", "queen", queen(k), KNOWN_QUEEN_CHI[k]) for k in range(5, 10)]
    items += [
        (f"rand{n}_{int(p * 10)}", "random_synthetic", gnp(n, p, 42), "")
        for n in (30, 60, 125, 250)
        for p in (0.1, 0.5)
    ]
    with open("classification.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["instance", "family", "n", "m", "density", "size", "chromatic_number"])
        for name, fam, (n, E), chi in items:
            write(d / f"{name}.col", n, E)
            w.writerow([
                name,
                fam,
                n,
                len(E),
                round(2 * len(E) / (n * (n - 1)), 3),
                "small" if n <= 50 else "medium" if n <= 100 else "large",
                chi,
            ])


if __name__ == "__main__":
    main()
