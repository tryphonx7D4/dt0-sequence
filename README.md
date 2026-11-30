# `dt0-sequence` — Segmented Double-Ended Container
The sequence is designed as a double-ended container that also allows insertion and erasure anywhere within the container itself. 

The way it is structured in memory is by using so-called "heap modules" which are memory chunks with reserved space for the data and the chunk manager. 

These heap modules are linked together as a doubly-linked list. Once the chunk's data-reserve capacity is filled a new chunk is allocated and both the old and the new chunk are then linked bidirectionally. 

It also has its own custom made allocator and iterator which is bidirectional.

The dt0::sequence originates from the dt0::cluster and its subcontainer/s class.

You can look at the dt0::cluster and dt0::cluster_unit here: https://github.com/tryphonx7D4/dt0-cluster-dt0-cluster_unit.

## Performance & Benchmark Gains

Benchmarked on **MSVC 1951 (Release `/O2`, `NDEBUG`)** at **`N = 100,000`** elements using **`4 KB` page-aligned chunks**:

* **2.2x–2.4x faster than `std::deque` on 4-byte integers:** Achieves **`6.26 ns/elem`** on `push_back` (vs. `13.56 ns/elem`) and **`6.01 ns/elem`** on `push_front` (vs. `14.34 ns/elem`).
* **6.27x faster than `std::deque` on 64-byte structs:** Completes `push_back` in **`16.00 ns/elem`** (vs. `100.24 ns/elem`), eliminating per-element small-block heap thrashing.
* **3.8x faster than unreserved `std::vector` on 64-byte structs:** Beats `std::vector` (`61.15 ns/elem`) without requiring upfront `reserve()`, avoiding geometric reallocation copies while preserving full pointer and reference stability—and matching pre-reserved `std::vector` (`17.27 ns/elem`).
* **20% faster sequential iteration than `std::deque`:** Traverses 4-byte elements across chunk boundaries in **`0.46 ns/elem`** (vs. `0.55 ns/elem`).
* **Optimal `4 KB` OS-page chunk granularity:** Aligning chunk size to a single virtual memory page (`4096` bytes) keeps active allocations L1-cache-resident and avoids the OS `VirtualAlloc` / page-fault overhead seen at `256 KB`–`1024 KB` chunk sizes.
