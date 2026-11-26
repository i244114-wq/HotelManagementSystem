// ============================================================================
//  Benchmark.h  -  MODULE 4: Efficiency Benchmarking
// ----------------------------------------------------------------------------
//  Measures (with std::chrono) and COUNTS (comparisons) so the Big-O claims
//  in the report can be proven live during the demo.
//    1) Sorting race  : 6 algorithms x {random, sorted, reversed} x sizes
//    2) Search race   : linear vs binary search on 100,000 guest IDs
//    3) Tree race     : plain BST vs AVL on sequential vs random guest IDs
//  Random data uses a FIXED seed, so results are repeatable run to run
//  (times vary slightly by computer; comparison counts are exact).
// ============================================================================
#ifndef BENCHMARK_H
#define BENCHMARK_H

namespace Benchmark {
    void sortingRace(int maxSize);
    void searchRace();
    void treeRace();
}

#endif
