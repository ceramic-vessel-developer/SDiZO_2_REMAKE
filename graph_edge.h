#ifndef SDIZO_2_REMAKE_GRAPH_EDGE_H
#define SDIZO_2_REMAKE_GRAPH_EDGE_H


class graph_edge {
public:
    int start{};
    int end{};
    int weight{};

    graph_edge();
    graph_edge(int start, int end, int weight);
};


#endif
