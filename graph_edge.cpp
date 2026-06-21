#include "graph_edge.h"

graph_edge::graph_edge() = default;

graph_edge::graph_edge(int start, int end, int weight)
    : start(start), end(end), weight(weight) {}
