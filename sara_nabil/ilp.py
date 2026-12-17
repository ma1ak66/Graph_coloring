"""Exact ILP colouring with HiGHS. Usage: python ilp.py file.col [time_limit_s]"""
import sys, time, highspy

def load(path):
    n, E = 0, set()
    for line in open(path):
        t = line.split()
        if not t: continue
        if t[0] == "p": n = int(t[2])
        elif t[0] == "e" and t[1] != t[2]:
            E.add(tuple(sorted((int(t[1]) - 1, int(t[2]) - 1))))
    return n, sorted(E)

def solve(path, limit=60):
    start = time.perf_counter()
    n, E = load(path)
    adj = [set() for _ in range(n)]
    for u, v in E: adj[u].add(v); adj[v].add(u)
    # greedy clique (lower bound) and greedy colouring (upper bound H)
    order = sorted(range(n), key=lambda v: -len(adj[v]))
    clique, col = [], {}
    for v in order:
        if all(v in adj[u] for u in clique): clique.append(v)
        used = {col[u] for u in adj[v] if u in col}
        col[v] = next(c for c in range(n) if c not in used)
    H = max(col.values()) + 1
    h = highspy.Highs()
    h.setOptionValue("output_flag", False)
    h.setOptionValue("time_limit", float(limit))
    h.setOptionValue("threads", 1)
    x = [[h.addBinary() for c in range(H)] for v in range(n)]
    y = [h.addBinary() for c in range(H)]
    for v in range(n): h.addConstr(sum(x[v]) == 1)
    for u, v in E:
        for c in range(H): h.addConstr(x[u][c] + x[v][c] <= y[c])
    for c in range(H): h.addConstr(y[c] <= sum(x[v][c] for v in range(n)))
    for v in range(n):
        if not adj[v]:                                          # isolated vertices must count too
            for c in range(H): h.addConstr(x[v][c] <= y[c])
    for c in range(H - 1): h.addConstr(y[c] >= y[c + 1])     # symmetry breaking: colours used in order
    for i, v in enumerate(clique): h.addConstr(x[v][i] == 1)  # symmetry breaking: fix clique colours
    h.minimize(sum(y))
    optimal = h.getModelStatus() == highspy.HighsModelStatus.kOptimal
    info = h.getInfo()
    ub, sol = H, [col[v] for v in range(n)]
    if info.primal_solution_status == 2 and round(info.objective_function_value) <= H:
        val = h.getSolution().col_value
        sol = [max(range(H), key=lambda c: val[x[v][c].index]) for v in range(n)]
        ub = len(set(sol))
    assert all(sol[u] != sol[v] for u, v in E), "invalid colouring"
    bound = info.mip_dual_bound
    lb = len(clique)
    if abs(bound) < 1e9: lb = max(lb, int(-(-(bound - 1e-6) // 1)))
    if optimal: lb = ub
    return {"ub": ub, "lb": lb, "optimal": int(lb >= ub), "ms": (time.perf_counter() - start) * 1000}

if __name__ == "__main__":
    print(solve(sys.argv[1], float(sys.argv[2]) if len(sys.argv) > 2 else 60))
