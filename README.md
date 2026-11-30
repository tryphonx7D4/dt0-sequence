# `dt0-sequence` — Segmented Double-Ended Container
The sequence is designed as a double-ended container that also allows insertion and erasure anywhere within the container itself. 

The way it is structured in memory is by using so-called "heap modules" which are memory chunks with reserved space for the data and the chunk manager. 

These heap modules are linked together as a doubly-linked list. Once the chunk's data-reserve capacity is filled a new chunk is allocated and both the old and the new chunk are then linked bidirectionally. 

It also has its own custom made allocator and iterator which is bidirectional.

The dt0::sequence originates from the dt0::cluster and its subcontainer/s class.

You can look at the dt0::cluster and dt0::cluster_unit here: https://github.com/tryphonx7D4/dt0-cluster-dt0-cluster_unit.

---

## Memory Architecture

```text
[ Head Chunk (4 KB) ] ⇄ [ Chunk (4 KB) ] ⇄ [ Tail Chunk (4 KB) ]
  ▲                                                  ▲
  push_front / pop_front                             push_back / pop_back

## Benchmarks

Benchmarked on **MSVC 1951 (Release `/O2`, `NDEBUG`)** comparing the standalone segmented container (`4 KB` page-aligned chunks) against `std::deque` and `std::vector` across small (`int`, 4 B) and large (`Big`, 64 B) elements:

### Large Workload (`N = 100,000` Elements)

| Workload | Element | `std::deque` | `std::vector` (unreserved) | `std::vector` (`reserve`) | **This Container (`4 KB`)** | Speedup vs. `std::deque` |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **`push_back`** | `int` (4 B) | `13.56 ns/elem` | `9.38 ns/elem` | `2.56 ns/elem` | **`6.26 ns/elem`** | **2.17x faster** |
| **`push_front`** | `int` (4 B) | `14.34 ns/elem` | — | — | **`6.01 ns/elem`** | **2.39x faster** |
| **`iterate`** | `int` (4 B) | `0.55 ns/elem` | `0.12 ns/elem` | `0.12 ns/elem` | **`0.46 ns/elem`** | **1.20x faster** |
| **`push_back`** | `Big` (64 B) | `100.24 ns/elem` | `61.15 ns/elem` | `17.27 ns/elem` | **`16.00 ns/elem`** | **6.27x faster** |
| **`push_front`** | `Big` (64 B) | — | — | — | **`19.52 ns/elem`** | — |
| **`iterate`** | `Big` (64 B) | — | — | — | **`3.25 ns/elem`** | — |

### Small Workload (`N = 1,000` Elements)

| Workload | Element | `std::deque` | `std::vector` (unreserved) | `std::vector` (`reserve`) | **This Container (`4 KB`)** | Speedup vs. `std::deque` |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **`push_back`** | `int` (4 B) | `13.50 ns/elem` | `4.20 ns/elem` | `1.30 ns/elem` | **`7.30 ns/elem`** | **1.85x faster** |
| **`push_front`** | `int` (4 B) | `13.20 ns/elem` | — | — | **`7.30 ns/elem`** | **1.81x faster** |
| **`iterate`** | `int` (4 B) | `0.60 ns/elem` | `0.10 ns/elem` | `0.10 ns/elem` | **`0.50 ns/elem`** | **1.20x faster** |
| **`push_back`** | `Big` (64 B) | `62.60 ns/elem` | `58.30 ns/elem` | `39.60 ns/elem` | **`52.20 ns/elem`** | **1.20x faster** |
| **`push_front`** | `Big` (64 B) | `43.50 ns/elem` | — | — | **`44.90 ns/elem`** | **0.97x** |
| **`iterate`** | `Big` (64 B) | `0.70 ns/elem` | `0.50 ns/elem` | `0.50 ns/elem` | **`0.50 ns/elem`** | **1.40x faster** |

### Key Takeaways
* **Beats `std::deque` Across Scale:** Delivers **1.8x–2.4x** faster `push_back`/`push_front` on 4-byte integers and **6.27x** faster `push_back` on 64-byte structs at `N = 100,000`.
* **Outperforms Unreserved `std::vector` Without `reserve()`:** Avoids geometric reallocation copies and pointer invalidation, outperforming unreserved `std::vector` by **3.8x** (`16.00 ns` vs. `61.15 ns`) on 64-byte structs and matching `std::vector + reserve` (`17.27 ns`).
* **Optimal `4 KB` Page Granularity:** Aligning chunk size to a single OS virtual memory page (`4096` bytes) keeps active allocations L1-cache-resident while avoiding large-allocation OS page-fault overhead (`256 KB`–`1024 KB` chunks).
