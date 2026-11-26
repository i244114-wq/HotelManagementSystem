#include "Benchmark.h"
#include "DynamicArray.h"
#include "Sorting.h"
#include "Searching.h"
#include "BST.h"
#include "AVLTree.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <random>
#include <string>
#include <sstream>

using std::cout;
using Clock = std::chrono::steady_clock;

namespace {

double msSince(Clock::time_point start) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

// Build sample data: bill amounts between Rs. 500 and Rs. 500,000.
DynamicArray<int> makeData(int n, int pattern, unsigned seed) {
    DynamicArray<int> a(n);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(500, 500000);
    for (int i = 0; i < n; i++) a.push_back(dist(rng));
    if (pattern == 1) Sorting::mergeSort(a, [](int x, int y) { return x < y; });       // sorted
    if (pattern == 2) Sorting::mergeSort(a, [](int x, int y) { return x > y; });       // reversed
    return a;
}

} // namespace

namespace Benchmark {

void sortingRace(int maxSize) {
    int sizes[] = {1000, 5000, 10000, 20000};
    const char* names[] = {"Bubble", "Selection", "Insertion", "Merge", "Quick", "Heap"};
    auto less = [](int x, int y) { return x < y; };

    cout << "\n  SORTING RACE  (time in milliseconds | comparisons)  [checked: every result verified sorted]\n";
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        if (n > maxSize) break;
        cout << "\n  n = " << n << "\n";
        cout << "  Algorithm  " << std::setw(26) << "random" << std::setw(26) << "sorted" << std::setw(26) << "reversed" << "\n";
        for (int algo = 0; algo < 6; algo++) {
            cout << "  " << std::left << std::setw(10) << names[algo] << std::right;
            for (int p = 0; p < 3; p++) {
                DynamicArray<int> data = makeData(n, p, 42u + unsigned(n));
                SortStats st;
                Clock::time_point t0 = Clock::now();
                switch (algo) {
                    case 0: Sorting::bubbleSort(data, less, st); break;
                    case 1: Sorting::selectionSort(data, less, st); break;
                    case 2: Sorting::insertionSort(data, less, st); break;
                    case 3: Sorting::mergeSort(data, less, st); break;
                    case 4: Sorting::quickSort(data, less, st); break;
                    case 5: Sorting::heapSort(data, less, st); break;
                }
                double ms = msSince(t0);
                bool ok = Sorting::isSorted(data, less);
                std::ostringstream cell;
                cell << std::fixed << std::setprecision(2) << std::setw(9) << ms << " | "
                     << std::setw(12) << st.comparisons << (ok ? "" : " !!");
                cout << std::setw(26) << cell.str();
            }
            cout << "\n";
        }
    }

    // The fast algorithms on a size the slow ones could not handle comfortably.
    int big = 200000;
    cout << "\n  n = " << big << " (random) - only the O(n log n) algorithms:\n";
    for (int algo = 3; algo < 6; algo++) {
        DynamicArray<int> data = makeData(big, 0, 7u);
        SortStats st;
        Clock::time_point t0 = Clock::now();
        if (algo == 3) Sorting::mergeSort(data, less, st);
        if (algo == 4) Sorting::quickSort(data, less, st);
        if (algo == 5) Sorting::heapSort(data, less, st);
        double ms = msSince(t0);
        cout << "  " << std::left << std::setw(10) << names[algo] << std::right << std::fixed << std::setprecision(2)
             << std::setw(10) << ms << " ms   " << std::setw(12) << st.comparisons << " comparisons"
             << (Sorting::isSorted(data, less) ? "" : "  !! NOT SORTED") << "\n";
        cout.unsetf(std::ios::fixed);
    }
    cout << "\n  What to notice:\n"
            "   * Bubble & Insertion are FAST on sorted input (early exit / nothing to shift) -> O(n) best case.\n"
            "   * Selection does the same n(n-1)/2 comparisons no matter what -> always O(n^2).\n"
            "   * Doubling n roughly x4 the time of O(n^2) sorts, but only ~x2 for O(n log n) sorts.\n"
            "   * Quick sort with median-of-three stays fast even on sorted/reversed data.\n";
}

void searchRace() {
    const int n = 100000, lookups = 20000;
    DynamicArray<int> ids(n);
    for (int i = 0; i < n; i++) ids.push_back(1001 + 2 * i);          // sorted guest IDs (odd numbers)
    std::mt19937 rng(99);
    std::uniform_int_distribution<int> dist(1001, 1001 + 2 * n);       // ~half present, half absent
    DynamicArray<int> targets(lookups);
    for (int i = 0; i < lookups; i++) targets.push_back(dist(rng));
    auto self = [](const int& x) { return x; };

    long long linComp = 0, binComp = 0;
    int linFound = 0, binFound = 0, recAgree = 0;

    Clock::time_point t0 = Clock::now();
    for (int i = 0; i < lookups; i++) {
        int t = targets[i];
        if (Searching::linearSearch(ids, [t](const int& x) { return x == t; }, &linComp) != -1) linFound++;
    }
    double linMs = msSince(t0);

    t0 = Clock::now();
    for (int i = 0; i < lookups; i++)
        if (Searching::binarySearch(ids, targets[i], self, &binComp) != -1) binFound++;
    double binMs = msSince(t0);

    for (int i = 0; i < lookups; i++)
        if (Searching::binarySearchRecursive(ids, targets[i], self, 0, n - 1) ==
            Searching::binarySearch(ids, targets[i], self)) recAgree++;

    cout << "\n  SEARCH RACE: " << lookups << " lookups in " << n << " sorted guest IDs\n";
    cout << std::fixed << std::setprecision(2);
    cout << "  Linear search : " << std::setw(10) << linMs << " ms, avg comparisons per lookup = "
         << std::setw(9) << double(linComp) / lookups << ", found " << linFound << "\n";
    cout << "  Binary search : " << std::setw(10) << binMs << " ms, avg comparisons per lookup = "
         << std::setw(9) << double(binComp) / lookups << ", found " << binFound << "\n";
    cout.unsetf(std::ios::fixed);
    cout << "  Recursive binary search agreed with iterative on " << recAgree << "/" << lookups << " lookups.\n";
    cout << "  log2(100000) ~ 17, so binary search needs at most ~17 comparisons; linear needs up to 100000.\n";
}

void treeRace() {
    cout << "\n  TREE RACE: plain BST vs AVL tree\n";
    cout << "  Keys       n       BST height  AVL height  BST comps (search all)  AVL comps (search all)  AVL rotations\n";
    int sizes[] = {500, 2000};
    for (int mode = 0; mode < 2; mode++) {
        for (int s = 0; s < 2; s++) {
            int n = sizes[s];
            DynamicArray<int> keys(n);
            for (int i = 0; i < n; i++) keys.push_back(1001 + i);       // sequential IDs
            if (mode == 1) {                                             // shuffle for "random"
                std::mt19937 rng(5);
                for (int i = n - 1; i > 0; i--) {
                    int j = int(rng() % unsigned(i + 1));
                    int t = keys[i]; keys[i] = keys[j]; keys[j] = t;
                }
            }
            BST<int, int> bst;
            AVLTree<int, int> avl;
            for (int i = 0; i < n; i++) { bst.insert(keys[i], i); avl.insert(keys[i], i); }
            bst.comparisons = 0; avl.comparisons = 0;
            for (int i = 0; i < n; i++) { bst.find(keys[i]); avl.find(keys[i]); }
            cout << "  " << std::left << std::setw(11) << (mode == 0 ? "sequential" : "random") << std::right
                 << std::setw(5) << n << std::setw(14) << bst.height() << std::setw(12) << avl.height()
                 << std::setw(24) << bst.comparisons << std::setw(24) << avl.comparisons
                 << std::setw(15) << avl.rotations << "\n";
        }
    }
    AVLTree<int, int> bigAvl;
    for (int i = 0; i < 1000000; i++) bigAvl.insert(1001 + i, i);
    cout << "  AVL with 1,000,000 sequential IDs: height = " << bigAvl.height()
         << " (a plain BST would be 1,000,000 tall), valid AVL = " << (bigAvl.isValidAVL() ? "yes" : "NO") << "\n";
    cout << "  Takeaway: guest IDs arrive in order, so the ID index MUST be self-balancing (AVL).\n";
}

} // namespace Benchmark
