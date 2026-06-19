#ifndef SDIZO_2_REMAKE_PRIMHEAP_H
#define SDIZO_2_REMAKE_PRIMHEAP_H


#include "primVertex.h"

struct OperationMetrics;

class primHeap {
    int heapSize;
    int originalSize;

public:
    primVertex **primVertices;
    int *position;

    primHeap(int);

    ~primHeap();

    bool is_not_empty();

    void create_heap(OperationMetrics* metrics = nullptr);

    void heapify(int, OperationMetrics* metrics = nullptr);

    primVertex *pop(OperationMetrics* metrics = nullptr);
};


#endif //SDIZO_2_REMAKE_PRIMHEAP_H
