# `dt0-sequence` — Segmented Double-Ended Container
The sequence is designed as a double-ended container that also allows insertion and erasure anywhere within the container itself. 

The way it is structured in memory is by using so-called "heap modules" which are memory chunks with reserved space for the data and the chunk manager. 

These heap modules are linked together as a doubly-linked list. Once the chunk's data-reserve capacity is filled a new chunk is allocated and both the old and the new chunk are then linked bidirectionally. 

It also has its own custom made allocator and iterator which is bidirectional.

The dt0::sequence originates from the dt0::cluster and its subcontainer/s class.

You can look at the dt0::cluster and dt0::cluster_unit here: https://github.com/tryphonx7D4/dt0-cluster-dt0-cluster_unit.

## Performance Highlights

> **Benchmark Note:** The metrics below were captured on **MSVC 1951 (`NDEBUG`) with `/Od` (compiler optimizations & inlining disabled)** at `N = 100,000` elements. Measuring with optimizations disabled isolates raw instruction count, memory allocation frequency, and cache locality without hiding abstraction overhead behind compiler inlining.

* **5.5x faster than `std::deque` on 4-byte integers:** Completes `push_back` in **`15.73 ns/elem`** (vs. `87.13 ns/elem`) and `push_front` in **`15.62 ns/elem`** (vs. `84.86 ns/elem`) with `4 KB` chunks.
* **3.8x faster than `std::deque` on 64-byte structs:** Executes `push_back` in **`52.98 ns/elem`** (`4 KB` chunks) and **`52.04 ns/elem`** (`64 KB` chunks) compared to `std::deque`'s `201.21 ns/elem`.
* **Nearly 2x faster than unreserved `std::vector` on 64-byte structs:** Outperforms `std::vector` (`104.95 ns/elem`) without requiring upfront `reserve()`, avoiding geometric reallocation copies while preserving full pointer and reference stability.
* **Nearly 2x faster sequential iteration than `std::deque`:** Traverses `100,000` integers across chunk boundaries in **`5.95 ns/elem`** vs. `std::deque`'s `11.65 ns/elem`.
* **Page-Aligned `4 KB` Sweet Spot:** Aligning chunk size to a single OS virtual memory page (`4096` bytes) keeps active segments L1-cache-resident while avoiding the OS `VirtualAlloc` / page-fault overhead seen at `256 KB`–`1024 KB` segment sizes.


## Latest benchmarks

**Environment:** `MSVC 1951` and OPTIMIZATION DISABLED • **Build:** `Release (NDEBUG defined)` • **Sizes:** `int = 4 B`, `Big = 64 B`

### `N = 1,000` (`int` — 4 B)

| Workload | Container | Median (µs) | Min (µs) | ns/elem |
| :--- | :--- | :---: | :---: | :---: |
| `push_back` | `std::vector` | 14.5 | 14.3 | 14.50 |
| `push_back` | `std::vector+reserve` | 10.8 | 10.7 | 10.80 |
| `push_back` | `std::deque` | 84.3 | 82.4 | 84.30 |
| `push_back` | `MY CONTAINER` | 40.6 | 29.5 | 40.60 |
| `push_back` | **`MY seg=4KB`** | **15.7** | **15.6** | **15.70** |
| `push_back` | `MY seg=16KB` | 21.4 | 20.5 | 21.40 |
| `push_back` | `MY seg=64KB` | 23.8 | 19.7 | 23.80 |
| `push_back` | `MY seg=256KB` | 29.5 | 22.9 | 29.50 |
| `push_back` | `MY seg=1024KB` | 60.6 | 41.6 | 60.60 |
| `push_front` | `std::deque` | 113.8 | 87.2 | 113.80 |
| `push_front` | `MY CONTAINER` | 43.9 | 37.8 | 43.90 |
| `push_front` | **`MY seg=4KB`** | **15.8** | **15.6** | **15.80** |
| `push_front` | `MY seg=16KB` | 22.9 | 22.1 | 22.90 |
| `push_front` | `MY seg=64KB` | 31.5 | 22.1 | 31.50 |
| `push_front` | `MY seg=256KB` | 26.1 | 25.2 | 26.10 |
| `push_front` | `MY seg=1024KB` | 62.4 | 45.4 | 62.40 |
| `iterate` | `std::vector` | 2.0 | 1.7 | 2.00 |
| `iterate` | `std::deque` | 16.5 | 15.1 | 16.50 |
| `iterate` | `MY CONTAINER` | 7.2 | 6.7 | 7.20 |
| `iterate` | **`MY seg=4KB`** | **6.0** | **6.0** | **6.00** |
| `iterate` | `MY seg=16KB` | 7.5 | 6.5 | 7.50 |
| `iterate` | `MY seg=64KB` | 6.1 | 6.0 | 6.10 |
| `iterate` | `MY seg=256KB` | 7.2 | 6.2 | 7.20 |
| `iterate` | `MY seg=1024KB` | 6.5 | 5.9 | 6.50 |

---

### `N = 1,000` (`Big` — 64 B)

| Workload | Container | Median (µs) | Min (µs) | ns/elem |
| :--- | :--- | :---: | :---: | :---: |
| `push_back` | `std::vector` | 134.1 | 96.5 | 134.10 |
| `push_back` | `std::vector+reserve` | 81.9 | 70.5 | 81.90 |
| `push_back` | `std::deque` | 155.0 | 147.8 | 155.00 |
| `push_back` | `MY CONTAINER` | 88.0 | 70.1 | 88.00 |
| `push_back` | `MY seg=4KB` | 85.6 | 72.6 | 85.60 |
| `push_back` | **`MY seg=16KB`** | **73.9** | **67.3** | **73.90** |
| `push_back` | `MY seg=64KB` | 91.6 | 85.8 | 91.60 |
| `push_back` | `MY seg=256KB` | 230.8 | 197.8 | 230.80 |
| `push_back` | `MY seg=1024KB` | 592.9 | 562.6 | 592.90 |
| `push_front` | `std::deque` | 149.1 | 146.0 | 149.10 |
| `push_front` | **`MY CONTAINER`** | **70.0** | **69.3** | **70.00** |
| `push_front` | `MY seg=4KB` | 73.6 | 67.2 | 73.60 |
| `push_front` | `MY seg=16KB` | 79.0 | 70.7 | 79.00 |
| `push_front` | `MY seg=64KB` | 95.3 | 89.7 | 95.30 |
| `push_front` | `MY seg=256KB` | 247.1 | 203.3 | 247.10 |
| `push_front` | `MY seg=1024KB` | 591.8 | 567.3 | 591.80 |
| `iterate` | `std::vector` | 3.3 | 1.4 | 3.30 |
| `iterate` | `std::deque` | 9.1 | 9.0 | 9.10 |
| `iterate` | `MY CONTAINER` | 6.2 | 6.1 | 6.20 |
| `iterate` | `MY seg=4KB` | 6.9 | 5.9 | 6.90 |
| `iterate` | **`MY seg=16KB`** | **6.0** | **5.9** | **6.00** |
| `iterate` | `MY seg=64KB` | 7.5 | 6.3 | 7.50 |
| `iterate` | `MY seg=256KB` | 8.3 | 5.9 | 8.30 |
| `iterate` | `MY seg=1024KB` | 6.0 | 5.9 | 6.00 |

---

### `N = 100,000` (`int` — 4 B)

| Workload | Container | Median (µs) | Min (µs) | ns/elem |
| :--- | :--- | :---: | :---: | :---: |
| `push_back` | `std::vector` | 1729.9 | 1507.8 | 17.30 |
| `push_back` | `std::vector+reserve` | 1223.0 | 1133.6 | 12.23 |
| `push_back` | `std::deque` | 8713.2 | 8387.5 | 87.13 |
| `push_back` | `MY CONTAINER` | 3655.4 | 3471.1 | 36.55 |
| `push_back` | `MY seg=4KB` | 1572.6 | 1542.3 | 15.73 |
| `push_back` | **`MY seg=16KB`** | **1558.6** | **1544.0** | **15.59** |
| `push_back` | `MY seg=64KB` | 1742.8 | 1656.8 | 17.43 |
| `push_back` | `MY seg=256KB` | 1743.5 | 1666.2 | 17.43 |
| `push_back` | `MY seg=1024KB` | 1688.4 | 1645.0 | 16.88 |
| `push_front` | `std::deque` | 8485.5 | 8171.7 | 84.86 |
| `push_front` | `MY CONTAINER` | 3521.9 | 3204.5 | 35.22 |
| `push_front` | **`MY seg=4KB`** | **1562.1** | **1544.8** | **15.62** |
| `push_front` | `MY seg=16KB` | 1712.2 | 1535.6 | 17.12 |
| `push_front` | `MY seg=64KB` | 1788.4 | 1716.5 | 17.88 |
| `push_front` | `MY seg=256KB` | 1867.1 | 1717.1 | 18.67 |
| `push_front` | `MY seg=1024KB` | 1739.0 | 1695.1 | 17.39 |
| `iterate` | `std::vector` | 142.3 | 141.4 | 1.42 |
| `iterate` | `std::deque` | 1165.2 | 1077.6 | 11.65 |
| `iterate` | `MY CONTAINER` | 970.4 | 627.1 | 9.70 |
| `iterate` | `MY seg=4KB` | 594.7 | 594.1 | 5.95 |
| `iterate` | `MY seg=16KB` | 612.1 | 590.1 | 6.12 |
| `iterate` | `MY seg=64KB` | 599.3 | 590.1 | 5.99 |
| `iterate` | `MY seg=256KB` | 601.2 | 590.1 | 6.01 |
| `iterate` | **`MY seg=1024KB`** | **586.5** | **579.8** | **5.87** |

---

### `N = 100,000` (`Big` — 64 B)

| Workload | Container | Median (µs) | Min (µs) | ns/elem |
| :--- | :--- | :---: | :---: | :---: |
| `push_back` | `std::vector` | 10495.4 | 10014.4 | 104.95 |
| `push_back` | `std::vector+reserve` | 4714.4 | 4543.8 | 47.14 |
| `push_back` | `std::deque` | 20121.1 | 18379.6 | 201.21 |
| `push_back` | `MY CONTAINER` | 9629.4 | 9129.7 | 96.29 |
| `push_back` | `MY seg=4KB` | 5298.4 | 4694.9 | 52.98 |
| `push_back` | `MY seg=16KB` | 5309.8 | 5177.8 | 53.10 |
| `push_back` | **`MY seg=64KB`** | **5204.4** | **5077.2** | **52.04** |
| `push_front` | `MY seg=4KB` | 5997.4 | 5757.4 | 59.97 |
| `push_front` | `MY seg=16KB` | 6729.9 | 6127.1 | 67.30 |
| `iterate` | `MY seg=4KB` | 702.5 | 677.4 | 7.03 |
| `iterate` | **`MY seg=16KB`** | **681.6** | **657.9** | **6.82** |
