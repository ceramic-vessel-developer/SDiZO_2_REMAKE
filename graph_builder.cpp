#include "graph_builder.h"
#include "adjacency_list.h"
#include "incidence_matrix.h"
#include "edge_list.h"

#include <climits>
#include <random>
#include <vector>

uint32_t benchmark_seed(int size, int density, int test_index) {
    return static_cast<uint32_t>(size * 100000u + density * 1000u + static_cast<uint32_t>(test_index));
}

int benchmark_source(int size, int density, int test_index) {
    if (size <= 0) {
        return 0;
    }
    std::mt19937 rng(benchmark_seed(size, density, test_index) ^ 0xA5A5A5A5u);
    std::uniform_int_distribution<int> dist(0, size - 1);
    return dist(rng);
}

void populate_graphs(
    adjacency_list& list,
    incidence_matrix& matrix,
    edge_list& edges,
    int vertices,
    int density,
    bool directed,
    uint32_t seed) {

    if (vertices <= 0 || list.getNumEdges() == 0) {
        return;
    }
    if (vertices == 1) {
        return;
    }

    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> weight_dist(1, INT_MAX - 1);

    auto random_weight = [&]() { return weight_dist(rng); };

    if (directed) {
        if (matrix.getNumVertices() < vertices) {
            matrix.setNumEdges(vertices);
            list.setNumEdges(vertices);
            edges.setNumEdges(vertices);
        }

        std::vector<int> vertices_array(vertices - 1);
        for (int i = 0; i < vertices - 1; ++i) {
            vertices_array[i] = i + 1;
        }

        int vertex_start = 0;
        for (int i = vertices - 1; i > 0; --i) {
            std::uniform_int_distribution<int> pick(0, i - 1);
            int vertex_end = pick(rng);
            int weight = random_weight();

            matrix.add_directed_edge(vertex_start, vertices_array[vertex_end], weight);
            list.add_directed_edge(vertex_start, vertices_array[vertex_end], weight);
            edges.add_directed_edge(vertex_start, vertices_array[vertex_end], weight);

            vertex_start = vertices_array[vertex_end];
            vertices_array[vertex_end] = vertices_array[i - 1];
        }

        int closing_weight = random_weight();
        matrix.add_directed_edge(vertex_start, 0, closing_weight);
        list.add_directed_edge(vertex_start, 0, closing_weight);
        edges.add_directed_edge(vertex_start, 0, closing_weight);

        int remaining_edges = matrix.getNumEdges() - vertices;
        std::uniform_int_distribution<int> vertex_dist(0, vertices - 1);

        for (int i = 0; i < remaining_edges; ++i) {
            int start;
            int end;
            do {
                start = vertex_dist(rng);
                end = vertex_dist(rng);
            } while (matrix.are_connected(start, end) >= 0);

            int weight = random_weight();
            matrix.add_directed_edge(start, end, weight);
            list.add_directed_edge(start, end, weight);
            edges.add_directed_edge(start, end, weight);
        }
    } else {
        if (matrix.getNumEdges() < vertices - 1) {
            matrix.setNumEdges(vertices - 1);
            list.setNumEdges(vertices - 1);
            edges.setNumEdges(vertices - 1);
        }

        std::vector<int> vertices_array(vertices - 1);
        for (int i = 0; i < vertices - 1; ++i) {
            vertices_array[i] = i + 1;
        }

        int vertex_start = 0;
        for (int i = vertices - 1; i > 0; --i) {
            std::uniform_int_distribution<int> pick(0, i - 1);
            int vertex_end = pick(rng);
            int weight = random_weight();

            matrix.add_undirected_edge(vertex_start, vertices_array[vertex_end], weight);
            list.add_undirected_edge(vertex_start, vertices_array[vertex_end], weight);
            edges.add_undirected_edge(vertex_start, vertices_array[vertex_end], weight);

            vertex_start = vertices_array[vertex_end];
            vertices_array[vertex_end] = vertices_array[i - 1];
        }

        int remaining_edges = matrix.getNumEdges() - vertices + 1;
        std::uniform_int_distribution<int> vertex_dist(0, vertices - 1);

        for (int i = 0; i < remaining_edges; ++i) {
            int start;
            int end;
            do {
                start = vertex_dist(rng);
                end = vertex_dist(rng);
            } while (matrix.are_connected(start, end) >= 0);

            int weight = random_weight();
            matrix.add_undirected_edge(start, end, weight);
            list.add_undirected_edge(start, end, weight);
            edges.add_undirected_edge(start, end, weight);
        }
    }
}
