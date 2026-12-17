# Benchmark Instances & CSR Graph Loader (Mariam's Module)

## Important Note on Benchmark Instances
- **`myciel3`–`myciel7` and `queen5_5`–`queen9_9`**: Classic graph coloring benchmark families with known chromatic numbers included in `classification.csv`.
- **`rand*` (`random_synthetic`)**: Synthetically generated Erdős–Rényi $G(n, p)$ random graphs (`seed=42`), **not** official DIMACS benchmark files. Either add official DIMACS instances (such as `DSJC125.1`, `DSJC125.5`, `DSJC250.5`) or explicitly state in the paper/report that `rand*` instances are synthetically generated random graphs.

## Graph Representation (`mariam/graph.hpp`)
- Uses **CSR (Compressed Sparse Row)** adjacency (`off` and `adj`) for contiguous neighbor memory access and better cache locality. *(Note for Sara Mohamed: reuse `Graph` from `mariam/graph.hpp` rather than creating a separate graph representation.)*
- `loadDimacs(path)` validates:
  - Presence and validity of the `p edge n m` header.
  - Vertex index bounds (`1..n`).
  - Rejection of **self-loops** (`u == v`) with `std::runtime_error`.
  - Exact match between `m` declared in the `p` line and the actual number of undirected edges after deduplication.

## How to Run (Reproducibility)

### 1. Generate Instances & `classification.csv` (Python)
Run from the project root directory:

```bash
python3 mariam/instances.py
```

### 2. Compile & Run C++ Tests (with and without `NDEBUG`)
Run from the project root directory:

```bash
g++ -std=c++17 -O2 mariam/test_graph.cpp -o mariam/test_graph
./mariam/test_graph

# Verify checks remain active even when NDEBUG is defined:
g++ -std=c++17 -O2 -DNDEBUG mariam/test_graph.cpp -o mariam/test_graph_ndebug
./mariam/test_graph_ndebug
```
