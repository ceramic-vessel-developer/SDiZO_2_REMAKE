//
// Created by kacpe on 06.06.2023.
//

#include "Sort.h"

int Sort::partition(kruskal_edge **arr, int low, int high, OperationMetrics* metrics) {
    int pivot = arr[high]->weight;
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (metrics) metrics->comparisons++;
        if (arr[j]->weight <= pivot) {
            i++;
            swapEdges(&arr[i], &arr[j]);
        }
    }

    swapEdges(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void Sort::quickSortEdges(kruskal_edge **arr, int low, int high, OperationMetrics* metrics) {
    if (low < high) {
        int pivot = partition(arr, low, high, metrics);

        quickSortEdges(arr, low, pivot - 1, metrics);
        quickSortEdges(arr, pivot + 1, high, metrics);
    }

}

void Sort::swapEdges(kruskal_edge** a, kruskal_edge** b) {
    kruskal_edge* temp = *a;
    *a = *b;
    *b = temp;
}
