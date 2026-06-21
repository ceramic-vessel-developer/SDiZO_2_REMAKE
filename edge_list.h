#ifndef SDIZO_2_REMAKE_EDGE_LIST_H
#define SDIZO_2_REMAKE_EDGE_LIST_H

#include <string>
#include <cstddef>
#include "edge_linked_list.h"
#include "kruskal_edge.h"
#include "metrics.h"

class edge_list {
private:
    edge_linked_list* edges = nullptr;
    int numVertices;
    int numEdges;
    bool directed;

public:
    struct Subset {
        int parent;
        int rank;
    };

    edge_list(int vertices, int density, bool directed);
    edge_list(std::string file, bool directed);
    ~edge_list();

    void add_directed_edge(int start, int end, int weight);
    void add_undirected_edge(int start, int end, int weight);
    int are_connected(int start, int end);
    void display_edges();

    void prim(int** parent_p = nullptr, bool print = false, OperationMetrics* metrics = nullptr);
    void kruskal(kruskal_edge*** mst_p = nullptr, bool print = false, OperationMetrics* metrics = nullptr);
    void dijkstra(int source, int end, int** parent_p = nullptr, int** distance_p = nullptr, bool print = false,
                    OperationMetrics* metrics = nullptr);
    bool bellman_ford(int source, int end, int** parent_p = nullptr, int** distance_p = nullptr, bool print = false,
                      OperationMetrics* metrics = nullptr);

    void printPrim();
    void printKruskal();
    void print_dijkstra(int source, int end);
    void print_bellman_ford(int source, int end);

    int findSet(Subset** subsets, int i, OperationMetrics* metrics = nullptr);
    void unionSets(Subset** subsets, int x, int y, OperationMetrics* metrics = nullptr);

    void generate_graph(int vertices);
    void setNumEdges(int numEdges);

    bool has_negative_weights() const;

    int getNumVertices() const;
    int getNumEdges() const;
    size_t memory_bytes() const;
    size_t total_memory_bytes(BenchmarkAlgorithm algo) const;
};

#endif
