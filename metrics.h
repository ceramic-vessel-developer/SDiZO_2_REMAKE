#ifndef SDIZO_2_REMAKE_METRICS_H
#define SDIZO_2_REMAKE_METRICS_H

#include <cstddef>

struct OperationMetrics {
    long long comparisons = 0;
    long long edge_accesses = 0;
    long long relaxations = 0;
    long long heap_operations = 0;

    void reset() {
        comparisons = 0;
        edge_accesses = 0;
        relaxations = 0;
        heap_operations = 0;
    }

    long long total_operations() const {
        return comparisons + edge_accesses + relaxations + heap_operations;
    }

    void add(const OperationMetrics& other) {
        comparisons += other.comparisons;
        edge_accesses += other.edge_accesses;
        relaxations += other.relaxations;
        heap_operations += other.heap_operations;
    }

    void divide(int n) {
        comparisons /= n;
        edge_accesses /= n;
        relaxations /= n;
        heap_operations /= n;
    }
};

enum class BenchmarkAlgorithm { Prim, Kruskal, Dijkstra, BellmanFord };

inline size_t algorithm_auxiliary_bytes(BenchmarkAlgorithm algo, int vertices, int edges) {
    if (vertices <= 0) {
        return 0;
    }
    const size_t v = static_cast<size_t>(vertices);
    const size_t e = static_cast<size_t>(edges > 0 ? edges : 0);

    switch (algo) {
        case BenchmarkAlgorithm::Prim:
            return v * sizeof(int) * 2
                   + v * sizeof(bool)
                   + v * sizeof(void*)
                   + v * sizeof(int)
                   + v * sizeof(int) * 2;
        case BenchmarkAlgorithm::Dijkstra:
            return v * sizeof(int) * 2
                   + v * sizeof(bool)
                   + v * sizeof(void*)
                   + v * sizeof(int)
                   + v * (sizeof(int) * 3);
        case BenchmarkAlgorithm::Kruskal:
            return e * sizeof(void*)
                   + e * (sizeof(int) * 3)
                   + v * (sizeof(int) * 2)
                   + (v > 0 ? (v - 1) : 0) * sizeof(void*);
        case BenchmarkAlgorithm::BellmanFord:
            return v * sizeof(int) * 2
                   + e * sizeof(void*)
                   + e * (sizeof(int) * 3);
    }
    return 0;
}

#endif
