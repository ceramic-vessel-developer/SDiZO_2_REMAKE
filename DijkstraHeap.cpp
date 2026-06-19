#include "DijkstraHeap.h"
#include <climits>
#include "metrics.h"

DijkstraHeap::DijkstraHeap(int vertices) {
    dijkstraVertices = new dijkstraVertex *[vertices];
    position = new int[vertices];
    for (int i = 0; i < vertices; ++i) {
        dijkstraVertices[i] = new dijkstraVertex(i, INT_MAX,-1);
        position[i] = i;
    }
    heapSize = vertices;
    originalSize = vertices;
}

DijkstraHeap::~DijkstraHeap() {
    for (int i = 0; i < originalSize; ++i) {
        delete dijkstraVertices[i];
    }
    delete[] dijkstraVertices;
    delete[] position;
}


bool DijkstraHeap::is_not_empty() {
    return heapSize > 0;
}

void DijkstraHeap::create_heap(OperationMetrics* metrics) {
    if (metrics) {
        metrics->heap_operations++;
    }
    for (int i = (heapSize - 2) / 2; i >= 0; --i) {
        heapify_down(i, metrics);
    }
}

void DijkstraHeap::heapify_down(int parent_index, OperationMetrics* metrics) {
    int smallestIndex = parent_index;
    int leftIndex = 2 * parent_index + 1;
    int rightIndex = 2 * parent_index + 2;
    if ((leftIndex < heapSize)) {
        if (metrics) {
            metrics->comparisons++;
        }
        if (dijkstraVertices[leftIndex]->distance < dijkstraVertices[smallestIndex]->distance) {
            smallestIndex = leftIndex;
        }
    }
    if ((rightIndex < heapSize)) {
        if (metrics) {
            metrics->comparisons++;
        }
        if (dijkstraVertices[rightIndex]->distance < dijkstraVertices[smallestIndex]->distance) {
            smallestIndex = rightIndex;
        }
    }
    if (smallestIndex != parent_index) {
        if (metrics) {
            metrics->heap_operations++;
        }
        position[dijkstraVertices[smallestIndex]->index] = parent_index;
        position[dijkstraVertices[parent_index]->index] = smallestIndex;
        auto swap = dijkstraVertices[parent_index];
        dijkstraVertices[parent_index] = dijkstraVertices[smallestIndex];
        dijkstraVertices[smallestIndex] = swap;
        heapify_down(smallestIndex, metrics);
    }
}

dijkstraVertex *DijkstraHeap::pop_min(OperationMetrics* metrics) {
    if (heapSize > 0) {
        if (metrics) {
            metrics->heap_operations++;
        }
        --heapSize;
        dijkstraVertex *mini = dijkstraVertices[0];
        position[dijkstraVertices[0]->index] = heapSize;
        position[dijkstraVertices[heapSize]->index] = 0;
        if (metrics) {
            metrics->heap_operations++;
        }
        auto swap = dijkstraVertices[0];
        dijkstraVertices[0] = dijkstraVertices[heapSize];
        dijkstraVertices[heapSize] = swap;
        return mini;
    }
    return nullptr;
}
