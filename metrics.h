#ifndef SDIZO_2_REMAKE_METRICS_H
#define SDIZO_2_REMAKE_METRICS_H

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
};

#endif
