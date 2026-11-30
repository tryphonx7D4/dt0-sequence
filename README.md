# `dt0-sequence` — Segmented Double-Ended Container
The sequence is designed as a double-ended container that also allows insertion and erasure anywhere within the container itself. 

The way it is structured in memory is by using so-called "heap modules" which are memory chunks with reserved space for the data and the chunk manager. 

These heap modules are linked together as a doubly-linked list. Once the chunk's data-reserve capacity is filled a new chunk is allocated and both the old and the new chunk are then linked bidirectionally. 

It also has its own custom made allocator and iterator which is bidirectional.

The dt0::sequence originates from the dt0::cluster and its subcontainer/s class.

You can look at the dt0::cluster and dt0::cluster_unit here: https://github.com/tryphonx7D4/dt0-cluster-dt0-cluster_unit.

## Benchmark sheet of latest benchmark test
compiled release mode on msvc /Od optimization disabled:

compiler : MSVC
build    : Release (NDEBUG defined)
sizeof   : int=4 Big=64

workload    | container            | elem |         N |  median (us) |     min (us) |  ns/elem
------------+----------------------+------+-----------+--------------+--------------+---------
push_back   | std::vector          | int  |      1000 |         19.1 |         14.3 |    19.10
push_back   | std::vector+reserve  | int  |      1000 |         14.0 |         10.8 |    14.00
push_back   | std::deque           | int  |      1000 |         82.7 |         81.6 |    82.70
push_back   | MY CONTAINER         | int  |      1000 |         29.5 |         29.2 |    29.50
push_back   | MY seg=4KB           | int  |      1000 |         15.8 |         15.6 |    15.80
push_front  | MY seg=4KB           | int  |      1000 |         21.2 |         16.0 |    21.20
iterate     | MY seg=4KB           | int  |      1000 |          5.9 |          5.9 |     5.90
push_back   | MY seg=16KB          | int  |      1000 |         20.7 |         20.2 |    20.70
push_front  | MY seg=16KB          | int  |      1000 |         22.1 |         21.4 |    22.10
iterate     | MY seg=16KB          | int  |      1000 |          5.9 |          5.9 |     5.90
push_back   | MY seg=64KB          | int  |      1000 |         27.5 |         19.5 |    27.50
push_front  | MY seg=64KB          | int  |      1000 |         22.8 |         21.8 |    22.80
iterate     | MY seg=64KB          | int  |      1000 |          6.0 |          5.9 |     6.00
push_back   | MY seg=256KB         | int  |      1000 |         34.1 |         23.4 |    34.10
push_front  | MY seg=256KB         | int  |      1000 |         35.2 |         25.2 |    35.20
iterate     | MY seg=256KB         | int  |      1000 |          5.9 |          5.9 |     5.90
push_back   | MY seg=1024KB        | int  |      1000 |         54.5 |         40.9 |    54.50
push_front  | MY seg=1024KB        | int  |      1000 |         45.0 |         44.0 |    45.00
iterate     | MY seg=1024KB        | int  |      1000 |          6.9 |          5.9 |     6.90
push_front  | std::deque           | int  |      1000 |        105.4 |         81.8 |   105.40
push_front  | MY CONTAINER         | int  |      1000 |         30.0 |         29.6 |    30.00
iterate     | std::vector          | int  |      1000 |          2.5 |          2.5 |     2.50
iterate     | std::deque           | int  |      1000 |         13.2 |         10.8 |    13.20
iterate     | MY CONTAINER         | int  |      1000 |          6.8 |          6.4 |     6.80

push_back   | std::vector          | Big  |      1000 |        144.5 |        114.2 |   144.50
push_back   | std::vector+reserve  | Big  |      1000 |         64.4 |         59.7 |    64.40
push_back   | std::deque           | Big  |      1000 |        158.7 |        146.1 |   158.70
push_back   | MY CONTAINER         | Big  |      1000 |         69.8 |         69.0 |    69.80
push_back   | MY seg=4KB           | Big  |      1000 |         70.4 |         65.3 |    70.40
push_front  | MY seg=4KB           | Big  |      1000 |         81.6 |         66.9 |    81.60
iterate     | MY seg=4KB           | Big  |      1000 |          5.9 |          5.9 |     5.90
push_back   | MY seg=16KB          | Big  |      1000 |         67.7 |         64.6 |    67.70
push_front  | MY seg=16KB          | Big  |      1000 |         71.1 |         69.0 |    71.10
iterate     | MY seg=16KB          | Big  |      1000 |          5.9 |          5.8 |     5.90
push_back   | MY seg=64KB          | Big  |      1000 |         85.0 |         79.0 |    85.00
push_front  | MY seg=64KB          | Big  |      1000 |         90.1 |         82.8 |    90.10
iterate     | MY seg=64KB          | Big  |      1000 |          5.9 |          5.8 |     5.90
push_back   | MY seg=256KB         | Big  |      1000 |        195.1 |        186.9 |   195.10
push_front  | MY seg=256KB         | Big  |      1000 |        202.9 |        192.0 |   202.90
iterate     | MY seg=256KB         | Big  |      1000 |          5.8 |          5.8 |     5.80
push_back   | MY seg=1024KB        | Big  |      1000 |        586.2 |        561.5 |   586.20
push_front  | MY seg=1024KB        | Big  |      1000 |        573.8 |        555.0 |   573.80
iterate     | MY seg=1024KB        | Big  |      1000 |         10.2 |          5.8 |    10.20
push_front  | std::deque           | Big  |      1000 |        144.8 |        144.0 |   144.80
push_front  | MY CONTAINER         | Big  |      1000 |         68.7 |         68.5 |    68.70
iterate     | std::vector          | Big  |      1000 |          1.4 |          1.4 |     1.40
iterate     | std::deque           | Big  |      1000 |          8.9 |          8.9 |     8.90
iterate     | MY CONTAINER         | Big  |      1000 |          6.1 |          6.1 |     6.10

push_back   | std::vector          | int  |    100000 |       1567.1 |       1510.3 |    15.67
push_back   | std::vector+reserve  | int  |    100000 |       1127.1 |       1110.2 |    11.27
push_back   | std::deque           | int  |    100000 |       8186.2 |       8100.5 |    81.86
push_back   | MY CONTAINER         | int  |    100000 |       3263.4 |       3156.0 |    32.63
push_back   | MY seg=4KB           | int  |    100000 |       1518.7 |       1514.2 |    15.19
push_front  | MY seg=4KB           | int  |    100000 |       1521.6 |       1514.6 |    15.22
iterate     | MY seg=4KB           | int  |    100000 |        583.5 |        583.4 |     5.83
push_back   | MY seg=16KB          | int  |    100000 |       1521.1 |       1517.4 |    15.21
push_front  | MY seg=16KB          | int  |    100000 |       1514.0 |       1509.0 |    15.14
iterate     | MY seg=16KB          | int  |    100000 |        583.3 |        579.9 |     5.83
push_back   | MY seg=64KB          | int  |    100000 |       1716.6 |       1657.1 |    17.17
push_front  | MY seg=64KB          | int  |    100000 |       1728.0 |       1682.6 |    17.28
iterate     | MY seg=64KB          | int  |    100000 |        583.3 |        579.8 |     5.83
push_back   | MY seg=256KB         | int  |    100000 |       1698.1 |       1667.6 |    16.98
push_front  | MY seg=256KB         | int  |    100000 |       1739.6 |       1678.6 |    17.40
iterate     | MY seg=256KB         | int  |    100000 |        676.4 |        586.8 |     6.76
push_back   | MY seg=1024KB        | int  |    100000 |       1705.5 |       1663.5 |    17.05
push_front  | MY seg=1024KB        | int  |    100000 |       1746.3 |       1694.7 |    17.46
iterate     | MY seg=1024KB        | int  |    100000 |        583.3 |        583.2 |     5.83
push_front  | std::deque           | int  |    100000 |       8227.1 |       8024.4 |    82.27
push_front  | MY CONTAINER         | int  |    100000 |       3391.2 |       3199.0 |    33.91
iterate     | std::vector          | int  |    100000 |        140.6 |        139.8 |     1.41
iterate     | std::deque           | int  |    100000 |       1073.7 |       1058.6 |    10.74
iterate     | MY CONTAINER         | int  |    100000 |        677.0 |        608.1 |     6.77

push_back   | std::vector          | Big  |    100000 |      10311.3 |       9917.7 |   103.11
push_back   | std::vector+reserve  | Big  |    100000 |       4848.5 |       4682.8 |    48.48
push_back   | std::deque           | Big  |    100000 |      19601.1 |      18231.4 |   196.01
push_back   | MY CONTAINER         | Big  |    100000 |       9460.7 |       9299.7 |    94.61
push_back   | MY seg=4KB           | Big  |    100000 |       4643.1 |       4548.7 |    46.43
push_front  | MY seg=4KB           | Big  |    100000 |       5908.7 |       5163.2 |    59.09
iterate     | MY seg=4KB           | Big  |    100000 |        689.6 |        666.9 |     6.90
push_back   | MY seg=16KB          | Big  |    100000 |       5311.3 |       5126.2 |    53.11
push_front  | MY seg=16KB          | Big  |    100000 |       6741.0 |       6286.5 |    67.41
iterate     | MY seg=16KB          | Big  |    100000 |        684.0 |        659.2 |     6.84
push_back   | MY seg=64KB          | Big  |    100000 |       5226.9
