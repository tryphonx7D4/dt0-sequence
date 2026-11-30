# dt0-sequence
The sequence is designed as a double-ended container that also allows insertion and erasure anywhere within the container itself. The way it is structured in memory is by using so-called "heap modules" which are memory chunks with reserved space for the data and the chunk manager. These heap modules are linked together as a doubly-linked list. Once the chunk's data-reserve capacity is filled a new chunk is allocated and both the old and the new chunk are then linked bidirectionally. It also has its own custom made allocator and iterator which is bidirectional.

The dt0::sequence originates from the dt0::cluster and its subcontainer/s class.

You can look at the dt0::cluster and dt0::cluster_unit here: https://github.com/tryphonx7D4/dt0-cluster-dt0-cluster_unit.

# `[Standalone Container Name]` — Segmented Double-Ended Container

[![C++ Standard](https://shields.io)](#compiler--standard-support)
[![License: AGPL v3](https://shields.io)](LICENSE)
[![Dependencies](https://shields.io)](#)

A zero-dependency, header-only C++ double-ended sequential container built over contiguous, heap-allocated memory chunks with configurable block sizes (`4 KB` up to `8 GB` total capacity) and full pointer/reference stability across growth.

---

## Memory Architecture

```text
[ Head Chunk (4 KB) ] ⇄ [ Chunk (4 KB) ] ⇄ [ Tail Chunk (4 KB) ]
  ▲                                                  ▲
  push_front / pop_front                             push_back / pop_back
