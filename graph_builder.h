#ifndef SDIZO_2_REMAKE_GRAPH_BUILDER_H
#define SDIZO_2_REMAKE_GRAPH_BUILDER_H

#include <cstdint>

class adjacency_list;
class incidence_matrix;
class edge_list;

uint32_t benchmark_seed(int size, int density, int test_index);

int benchmark_source(int size, int density, int test_index);

void populate_graphs(
    adjacency_list& list,
    incidence_matrix& matrix,
    edge_list& edges,
    int vertices,
    int density,
    bool directed,
    uint32_t seed);

#endif
