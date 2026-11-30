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

**Environment:** MSVC 1951 • Release (`/O2`, `NDEBUG`) • Metrics in `ns/elem` (median, lower is better)

| Element | `N` | Workload | `std::deque` | `std::vector` | `std::vector` (`reserve`) | **This Container (`4 KB`)** | vs. `std::deque` |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| **`int` (4 B)** | `1,000` | `push_back` | `13.50` | `4.20` | `1.30` | **`7.30`** | **1.85x faster** |
| | | `push_front` | `13.20` | — | — | **`7.30`** | **1.81x faster** |
| | | `iterate` | `0.60` | `0.10` | `0.10` | **`0.50`** | **1.20x faster** |
| **`int` (4 B)** | `100,000` | `push_back` | `13.56` | `9.38` | `2.56` | **`6.26`** | **2.17x faster** |
| | | `push_front` | `14.34` | — | — | **`6.01`** | **2.39x faster** |
| | | `iterate` | `0.55` | `0.12` | `0.12` | **`0.46`** | **1.20x faster** |
| **`Big` (64 B)** | `1,000` | `push_back` | `62.60` | `58.30` | `39.60` | **`52.20`** | **1.20x faster** |
| | | `push_front` | `43.50` | — | — | **`44.90`** | **0.97x** |
| | | `iterate` | `0.70` | `0.50` | `0.50` | **`0.50`** | **1.40x faster** |
| **`Big` (64 B)** | `100,000` | `push_back` | `100.24` | `61.15` | `17.27` | **`16.00`** | **6.27x faster** |
| | | `push_front` | — | — | — | **`19.52`** | — |
| | | `iterate` | — | — | — | **`3.25`** | — |

### Key Takeaways
* **Beats `std::deque` Across Scale:** Delivers **1.8x–2.4x** faster `push_back`/`push_front` on 4-byte integers and **6.27x** faster `push_back` on 64-byte structs at `N = 100,000`.
* **Outperforms Unreserved `std::vector` Without `reserve()`:** Avoids geometric reallocation copies and pointer invalidation, outperforming unreserved `std::vector` by **3.8x** (`16.00 ns` vs. `61.15 ns`) on 64-byte structs and matching `std::vector + reserve` (`17.27 ns`).
* **Optimal `4 KB` Page Granularity:** Aligning chunk size to a single OS virtual memory page (`4096` bytes) keeps active allocations L1-cache-resident while avoiding large-allocation OS page-fault overhead (`256 KB`–`1024 KB` chunks).
