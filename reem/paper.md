# How close do DSatur and tabu search get to ILP solutions, and at what time cost?

## Methods
Welsh-Powell and DSatur (C++17, CSR adjacency); TabuCol started from DSatur, 100,000 iterations per k, median of 5 seeds; ILP in HiGHS 1.16 (one thread, 30 s limit, clique fixing and colour-ordering symmetry breaking) for n <= 100.

## Instances
18 graphs in DIMACS format: Mycielski (myciel3-7), queen (5x5 to 9x9), and seeded G(n,p) random graphs (our own, not the DSJC set).

## Results
ILP proved optimality on 10 of 13 attempted instances.

| Method | Optimal reached | Mean gap (colours) | Median time (ms) |
|---|---|---|---|
| Welsh-Powell | 4/10 | 1.50 | 0.004 |
| DSatur | 7/10 | 0.80 | 0.008 |
| TabuCol | 10/10 | 0.00 | 29.3 |
| ILP | 10/10 | 0.00 | 118.6 |

Wilcoxon signed-rank over all 18 instances: TabuCol uses fewer colours than DSatur (p = 0.0074) and is slower (p < 0.001). DSatur uses fewer colours than Welsh-Powell (p = 0.0027).

## Ablation
A very short tabu tenure hurts clearly (for example 34 vs 29 mean colours on rand250_5). Removing the conflict-proportional term or the random tenure has a small, instance-dependent effect. Removing aspiration did not change the colour counts.

## Limitations
Small instance set; optimality gaps only cover instances the ILP solved; TabuCol time includes the final unsuccessful k; ILP time includes reading and building the model, heuristic times exclude file loading.
