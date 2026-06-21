#ifndef SDIZO_2_REMAKE_DIJKSTRAHEAP_H
#define SDIZO_2_REMAKE_DIJKSTRAHEAP_H


#include "dijkstraVertex.h"

struct OperationMetrics;

class DijkstraHeap {
    int heapSize;
    int originalSize;

public:

    dijkstraVertex **dijkstraVertices;
    int *position;

    DijkstraHeap(int);

    ~DijkstraHeap();

    bool is_not_empty();

    void create_heap(OperationMetrics* metrics = nullptr);

    void heapify_down(int, OperationMetrics* metrics = nullptr);

    dijkstraVertex *pop_min(OperationMetrics* metrics = nullptr);
};


#endif //SDIZO_2_REMAKE_DIJKSTRAHEAP_H
