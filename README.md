# Online Median and Percentile Tracker 

## Files
- `main.cpp` — menu and entry point; includes the other module `.cpp` files in build order.
- `median_tracker.cpp` — manually implemented max heap + min heap; calculates median.
- `percentile.cpp` — sorts a copy and selects the nearest-rank percentile.
- `baseline.cpp` — simple sorting-after-each-insert comparison.
- `validation.cpp` — checks percentile input.
- `tests.cpp` — correctness test cases.
- `benchmark.cpp` — compares performance and checks results.

## Important: how to compile this version
Because the module `.cpp` files are included by `main.cpp`, compile **main.cpp only**:

```bash
g++ -std=c++17 -O2 main.cpp -o tracker
```

Do NOT compile every `.cpp` file together for this version, because they are already included by `main.cpp`.

Run the program:

```bash
./tracker
```

Run tests:

```bash
./tracker --test
```

Run benchmark:

```bash
./tracker --benchmark benchmark_results.csv
```

## DSA concepts
- Vectors: store measurements and heap elements.
- Max heap: stores the smaller half of the values.
- Min heap: stores the larger half.
- Sift-up and sift-down: maintain heap order.
- Sorting: used to calculate exact nearest-rank percentiles.
- Order statistic: selects the value at a chosen sorted rank.

## Complexity
- Insert into two heaps: O(log n)
- Read median: O(1)
- Percentile query: O(n log n), because a copy is sorted.
- Baseline insertion: sorting the full list after every insertion.

The percentile definition used is nearest rank:
`rank = ceil(p*n/100)`, implemented as `(p*n + 99)/100`.
