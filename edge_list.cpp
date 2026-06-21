#include <iostream>
#include <fstream>
#include <climits>
#include <cstdlib>
#include <ctime>
#include "edge_list.h"
#include "primHeap.h"
#include "DijkstraHeap.h"
#include "Sort.h"
#include "double_linked_list_int.h"

namespace {

bool relax_bellman_edge(
    int u, int v, int w,
    int* distance, int* parent,
    bool directed,
    OperationMetrics* metrics) {
    if (metrics) metrics->comparisons++;
    if (distance[u] != INT_MAX && distance[u] + w < distance[v]) {
        if (metrics) metrics->relaxations++;
        distance[v] = distance[u] + w;
        parent[v] = u;
        return true;
    }

    if (!directed) {
        if (metrics) metrics->comparisons++;
        if (distance[v] != INT_MAX && distance[v] + w < distance[u]) {
            if (metrics) metrics->relaxations++;
            distance[u] = distance[v] + w;
            parent[u] = v;
            return true;
        }
    }

    return false;
}

void mark_negative_cycle_reachable(
    int edge_count,
    kruskal_edge** edge_array,
    int* distance,
    int* parent,
    bool directed,
    int num_vertices,
    OperationMetrics* metrics) {
    bool negative_cycle = false;

    for (int j = 0; j < edge_count; ++j) {
        if (metrics) metrics->edge_accesses++;
        int u = edge_array[j]->u;
        int v = edge_array[j]->v;
        int w = edge_array[j]->weight;
        if (distance[u] != INT_MAX && distance[u] + w < distance[v]) {
            distance[v] = INT_MIN;
            negative_cycle = true;
        }
        if (!directed && distance[v] != INT_MAX && distance[v] + w < distance[u]) {
            distance[u] = INT_MIN;
            negative_cycle = true;
        }
    }

    if (!negative_cycle) {
        return;
    }

    for (int i = 0; i < num_vertices - 1; ++i) {
        for (int j = 0; j < edge_count; ++j) {
            if (metrics) metrics->edge_accesses++;
            int u = edge_array[j]->u;
            int v = edge_array[j]->v;
            if (distance[u] == INT_MIN) {
                distance[v] = INT_MIN;
            }
            if (!directed && distance[v] == INT_MIN) {
                distance[u] = INT_MIN;
            }
        }
    }

    for (int i = 0; i < num_vertices; ++i) {
        parent[i] = -1;
    }
}

void relax_incident_edges_prim(
    int u,
    bool directed,
    edge_linked_list* edges,
    bool* mst_set,
    int* key,
    int* parent,
    primHeap* pq,
    OperationMetrics* metrics) {
    if (edges == nullptr) {
        return;
    }
    auto elem = edges->get_head();
    while (elem) {
        if (metrics) metrics->edge_accesses++;
        int start = elem->value.start;
        int end = elem->value.end;
        int weight = elem->value.weight;

        if (directed) {
            if (start == u) {
                if (metrics) metrics->comparisons++;
                if (!mst_set[end] && weight < key[end]) {
                    if (metrics) metrics->relaxations++;
                    key[end] = weight;
                    parent[end] = u;
                    pq->primVertices[pq->position[end]]->key = weight;
                }
            }
        } else {
            int v = start == u ? end : (end == u ? start : -1);
            if (v != -1) {
                if (metrics) metrics->comparisons++;
                if (!mst_set[v] && weight < key[v]) {
                    if (metrics) metrics->relaxations++;
                    key[v] = weight;
                    parent[v] = u;
                    pq->primVertices[pq->position[v]]->key = weight;
                }
            }
        }
        elem = elem->next;
    }
}

void relax_incident_edges_dijkstra(
    int u,
    bool directed,
    edge_linked_list* edges,
    int* distance,
    int* parent,
    DijkstraHeap* pq,
    OperationMetrics* metrics) {
    if (edges == nullptr) {
        return;
    }
    auto elem = edges->get_head();
    while (elem) {
        if (metrics) metrics->edge_accesses++;
        int start = elem->value.start;
        int end = elem->value.end;
        int weight = elem->value.weight;

        if (directed) {
            if (start == u) {
                if (metrics) metrics->comparisons++;
                if (distance[u] + weight < distance[end]) {
                    if (metrics) metrics->relaxations++;
                    distance[end] = distance[u] + weight;
                    pq->dijkstraVertices[pq->position[end]]->distance = distance[end];
                    pq->dijkstraVertices[pq->position[end]]->parent = u;
                    parent[end] = u;
                }
            }
        } else {
            int v = start == u ? end : (end == u ? start : -1);
            if (v != -1) {
                if (metrics) metrics->comparisons++;
                if (distance[u] + weight < distance[v]) {
                    if (metrics) metrics->relaxations++;
                    distance[v] = distance[u] + weight;
                    pq->dijkstraVertices[pq->position[v]]->distance = distance[v];
                    pq->dijkstraVertices[pq->position[v]]->parent = u;
                    parent[v] = u;
                }
            }
        }
        elem = elem->next;
    }
}

kruskal_edge** copy_to_kruskal_edges(edge_linked_list* edges, int& edge_count, OperationMetrics* metrics) {
    edge_count = 0;
    if (edges == nullptr) {
        return nullptr;
    }

    kruskal_edge** edge_array = new kruskal_edge *[edges->length > 0 ? edges->length : 1];
    auto elem = edges->get_head();
    while (elem) {
        if (metrics) metrics->edge_accesses++;
        edge_array[edge_count++] = new kruskal_edge(
            elem->value.start,
            elem->value.end,
            elem->value.weight);
        elem = elem->next;
    }
    return edge_array;
}

} 

edge_list::edge_list(int vertices, int density, bool directed) {
    if (vertices < 0) vertices = 0;
    if (density < 0) density = 0;
    if (density > 100) density = 100;
    srand(time(NULL));
    this->directed = directed;
    this->numVertices = vertices;
    if (directed) {
        this->numEdges = (int)(((float)(vertices * (vertices - 1)) * density) / 100);
        if (numEdges < vertices) {
            numEdges = vertices;
        }
    } else {
        this->numEdges = (int)(((float)(vertices * (vertices - 1) / 2) * density) / 100);
        if (numEdges < vertices - 1) {
            numEdges = vertices - 1;
        }
    }
    if (numVertices <= 0) {
        numVertices = 0;
        numEdges = 0;
        edges = nullptr;
    } else {
        edges = new edge_linked_list();
    }
}

edge_list::edge_list(std::string file, bool directed) {
    std::string path = "../input_files/" + file;
    std::fstream f;
    int start, end, weight;

    f.open(path);
    if (f.is_open()) {
        f >> numVertices;
        f >> numEdges;
        this->directed = directed;
        if (numVertices <= 0) {
            numVertices = 0;
            numEdges = 0;
            edges = nullptr;
        } else {
            edges = new edge_linked_list();
            if (directed) {
                while (f >> start) {
                    f >> end;
                    f >> weight;
                    add_directed_edge(start, end, weight);
                }
            } else {
                while (f >> start) {
                    f >> end;
                    f >> weight;
                    add_undirected_edge(start, end, weight);
                }
            }
        }
    } else {
        std::cout << "Plik nie zostal poprawnie otwarty" << std::endl;
        numVertices = 0;
        numEdges = 0;
        edges = nullptr;
    }
}

edge_list::~edge_list() {
    delete edges;
}

void edge_list::add_directed_edge(int start, int end, int weight) {
    if (edges == nullptr) {
        return;
    }
    if (start < 0 || start >= numVertices || end < 0 || end >= numVertices) {
        std::cout << "Invalid start or end vertex!" << std::endl;
        return;
    }
    edges->add_back(start, end, weight);
}

void edge_list::add_undirected_edge(int start, int end, int weight) {
    if (edges == nullptr) {
        return;
    }
    if (start < 0 || start >= numVertices || end < 0 || end >= numVertices) {
        std::cout << "Invalid start or end vertex!" << std::endl;
        return;
    }
    edges->add_back(start, end, weight);
}

int edge_list::are_connected(int start, int end) {
    if (edges == nullptr) {
        return -1;
    }
    graph_edge* found = edges->find(start, end, directed);
    return found ? found->weight : -1;
}

void edge_list::display_edges() {
    if (edges == nullptr) {
        return;
    }
    edges->show();
}

void edge_list::prim(int** parent_p, bool print, OperationMetrics* metrics) {
    if (numVertices == 0 || numVertices == 1) {
        return;
    }

    int* parent;
    if (print) {
        parent = *parent_p;
    } else {
        parent = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            parent[i] = -1;
        }
    }

    int* key = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        key[i] = INT_MAX;
    }
    bool* mstSet = new bool[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        mstSet[i] = false;
    }

    primHeap* pq = new primHeap(numVertices);
    pq->primVertices[0]->key = 0;
    key[0] = 0;

    while (pq->is_not_empty()) {
        pq->create_heap(metrics);
        auto elem = pq->pop(metrics);
        int u = elem->vertex;

        if (mstSet[u]) {
            continue;
        }
        mstSet[u] = true;
        relax_incident_edges_prim(u, directed, edges, mstSet, key, parent, pq, metrics);
    }

    delete[] key;
    delete[] mstSet;
    delete pq;
    if (!print) {
        delete[] parent;
    }
}

void edge_list::kruskal(kruskal_edge*** mst_p, bool print, OperationMetrics* metrics) {
    if (numVertices == 0 || numVertices == 1) {
        return;
    }

    int edge = 0;
    kruskal_edge** edge_array = copy_to_kruskal_edges(edges, edge, metrics);
    Sort::quickSortEdges(edge_array, 0, edge - 1, metrics);

    Subset** subsets = new Subset *[numVertices];
    for (int v = 0; v < numVertices; v++) {
        subsets[v] = new Subset();
        subsets[v]->parent = v;
        subsets[v]->rank = 0;
    }

    kruskal_edge** mst;
    if (print) {
        mst = *mst_p;
    } else {
        mst = new kruskal_edge *[numVertices - 1];
    }

    int edgeIndex = 0;
    for (int i = 0; i < edge; i++) {
        if (metrics) metrics->edge_accesses++;
        int u = edge_array[i]->u;
        int v = edge_array[i]->v;

        int uParent = findSet(subsets, u, metrics);
        int vParent = findSet(subsets, v, metrics);

        if (metrics) metrics->comparisons++;
        if (uParent != vParent) {
            if (print) {
                mst[edgeIndex] = new kruskal_edge(edge_array[i]->u, edge_array[i]->v, edge_array[i]->weight);
            } else {
                mst[edgeIndex] = edge_array[i];
            }
            unionSets(subsets, uParent, vParent, metrics);
            edgeIndex++;
        }

        if (edgeIndex == numVertices - 1) {
            break;
        }
    }

    for (int v = 0; v < numVertices; ++v) {
        delete subsets[v];
    }
    delete[] subsets;
    for (int i = 0; i < edge; ++i) {
        delete edge_array[i];
    }
    delete[] edge_array;
    if (!print) {
        delete[] mst;
    }
}

void edge_list::dijkstra(int source, int end, int** parent_p, int** distance_p, bool print, OperationMetrics* metrics) {
    if (source > numVertices - 1 || source < 0 || end > numVertices - 1 || end < 0) {
        return;
    }
    if (numVertices == 0 || numVertices == 1) {
        return;
    }
    if (has_negative_weights()) {
        return;
    }

    int* parent;
    int* distance;
    if (print) {
        parent = *parent_p;
        distance = *distance_p;
    } else {
        parent = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            parent[i] = -1;
        }
        distance = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            distance[i] = INT_MAX;
        }
    }

    bool* visited = new bool[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        visited[i] = false;
    }

    DijkstraHeap* pq = new DijkstraHeap(numVertices);
    distance[source] = 0;
    pq->dijkstraVertices[source]->distance = distance[source];
    pq->dijkstraVertices[source]->parent = -1;

    while (pq->is_not_empty()) {
        pq->create_heap(metrics);
        auto vertex = pq->pop_min(metrics);
        int u = vertex->index;

        if (visited[u]) {
            continue;
        }
        visited[u] = true;
        relax_incident_edges_dijkstra(u, directed, edges, distance, parent, pq, metrics);
    }

    if (!print) {
        delete[] distance;
        delete[] parent;
    }
    delete[] visited;
    delete pq;
}

bool edge_list::bellman_ford(int source, int end, int** parent_p, int** distance_p, bool print, OperationMetrics* metrics) {
    if (source > numVertices - 1 || source < 0 || end > numVertices - 1 || end < 0) {
        return true;
    }
    if (numVertices == 0 || numVertices == 1) {
        return true;
    }

    int* distance;
    int* parent;
    if (print) {
        distance = *distance_p;
        parent = *parent_p;
    } else {
        distance = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            distance[i] = INT_MAX;
        }
        parent = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            parent[i] = -1;
        }
    }

    distance[source] = 0;

    int edge = 0;
    kruskal_edge** edge_array = copy_to_kruskal_edges(edges, edge, metrics);

    for (int i = 0; i < numVertices - 1; ++i) {
        for (int j = 0; j < edge; ++j) {
            if (metrics) metrics->edge_accesses++;
            relax_bellman_edge(
                edge_array[j]->u,
                edge_array[j]->v,
                edge_array[j]->weight,
                distance,
                parent,
                directed,
                metrics);
        }
    }

    bool negative_cycle = false;
    for (int j = 0; j < edge; ++j) {
        if (metrics) metrics->edge_accesses++;
        int u = edge_array[j]->u;
        int v = edge_array[j]->v;
        int w = edge_array[j]->weight;
        if (distance[u] != INT_MAX && distance[u] + w < distance[v]) {
            negative_cycle = true;
            break;
        }
        if (!directed && distance[v] != INT_MAX && distance[v] + w < distance[u]) {
            negative_cycle = true;
            break;
        }
    }

    if (negative_cycle) {
        mark_negative_cycle_reachable(edge, edge_array, distance, parent, directed, numVertices, metrics);
    }

    for (int j = 0; j < edge; ++j) {
        delete edge_array[j];
    }
    delete[] edge_array;

    if (!print) {
        delete[] distance;
        delete[] parent;
    }
    return !negative_cycle;
}

int edge_list::findSet(Subset** subsets, int i, OperationMetrics* metrics) {
    if (metrics) metrics->comparisons++;
    if (subsets[i]->parent != i) {
        subsets[i]->parent = findSet(subsets, subsets[i]->parent, metrics);
    }
    return subsets[i]->parent;
}

void edge_list::unionSets(Subset** subsets, int x, int y, OperationMetrics* metrics) {
    int xRoot = findSet(subsets, x, metrics);
    int yRoot = findSet(subsets, y, metrics);

    if (metrics) metrics->comparisons += 2;
    if (subsets[xRoot]->rank < subsets[yRoot]->rank) {
        subsets[xRoot]->parent = yRoot;
    } else if (subsets[xRoot]->rank > subsets[yRoot]->rank) {
        subsets[yRoot]->parent = xRoot;
    } else {
        subsets[yRoot]->parent = xRoot;
        subsets[xRoot]->rank++;
    }
}

void edge_list::printPrim() {
    if (numVertices == 0) {
        std::cout << "Graf jest pusty !" << std::endl;
        return;
    } else if (numVertices == 1) {
        std::cout << "Minimum Spanning Tree:" << std::endl;
        return;
    }

    int* parent = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        parent[i] = -1;
    }
    prim(&parent, true);

    std::cout << "Minimum Spanning Tree:\n";
    std::cout << "Edge\tWeight\n";
    for (int i = 1; i < numVertices; i++) {
        int u = parent[i];
        int weight = are_connected(u, i);
        if (weight < 0) {
            weight = are_connected(i, u);
        }
        std::cout << u << " - " << i << "\t" << weight << std::endl;
    }
    delete[] parent;
}

void edge_list::printKruskal() {
    if (numVertices == 0) {
        std::cout << "Graf jest pusty !" << std::endl;
        return;
    } else if (numVertices == 1) {
        std::cout << "Minimum Spanning Tree:" << std::endl;
        return;
    }

    kruskal_edge** mst = new kruskal_edge *[numVertices - 1];
    kruskal(&mst, true);

    std::cout << "Minimum Spanning Tree:\n";
    std::cout << "Edge\tWeight\n";
    for (int i = 0; i < numVertices - 1; i++) {
        if (mst[i]) {
            std::cout << mst[i]->u << " - " << mst[i]->v << " \t " << mst[i]->weight << "\n";
            delete mst[i];
        }
    }
    delete[] mst;
}

void edge_list::print_dijkstra(int source, int end) {
    if (source > numVertices - 1 || source < 0 || end > numVertices - 1 || end < 0) {
        std::cout << "Nieprawidlowe wiercholki" << std::endl;
        return;
    }
    if (numVertices == 0) {
        std::cout << "Sciezka nie istnieje poniewaz graf jest pusty" << std::endl;
        return;
    } else if (numVertices == 1) {
        std::cout << "Distance: " << end << " 0" << std::endl;
        std::cout << "Path: " << std::endl;
        return;
    }
    if (has_negative_weights()) {
        std::cout << "Algorytm Dijkstry nie obsluguje ujemnych wag. Uzyj Bellmana-Forda." << std::endl;
        return;
    }

    int* parent = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        parent[i] = -1;
    }
    int* distance = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        distance[i] = INT_MAX;
    }
    dijkstra(source, end, &parent, &distance, true);

    std::cout << "Shortest path from source to vertex " << end << ":" << std::endl;
    if (distance[end] == INT_MAX) {
        std::cout << "No path exists." << std::endl;
    } else {
        std::cout << "Distance: " << distance[end] << std::endl;
        std::cout << "Path: ";
        double_linked_list_int* path = new double_linked_list_int(0);
        int current = end;
        while (current != -1) {
            path->add_back(current);
            current = parent[current];
        }
        while (path->is_not_empty()) {
            std::cout << path->pop_back() << " ";
        }
        std::cout << std::endl;
        delete path;
    }
    delete[] distance;
    delete[] parent;
}

void edge_list::print_bellman_ford(int source, int end) {
    if (source > numVertices - 1 || source < 0 || end > numVertices - 1 || end < 0) {
        std::cout << "Nieprawidlowe wiercholki" << std::endl;
        return;
    }
    if (numVertices == 0) {
        std::cout << "Sciezka nie istnieje poniewaz graf jest pusty" << std::endl;
        return;
    } else if (numVertices == 1) {
        std::cout << "Distance: " << end << " 0" << std::endl;
        std::cout << "Path: " << std::endl;
        return;
    }

    int* distance = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        distance[i] = INT_MAX;
    }
    int* parent = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        parent[i] = -1;
    }
    bellman_ford(source, end, &parent, &distance, true);

    std::cout << "Shortest path from source to vertex " << end << ":" << std::endl;
    if (distance[end] == INT_MAX || distance[end] == INT_MIN) {
        std::cout << "No path exists." << std::endl;
    } else {
        std::cout << "Distance: " << distance[end] << std::endl;
        std::cout << "Path: ";
        double_linked_list_int* path = new double_linked_list_int(0);
        int current = end;
        bool visited[numVertices] = {};
        while (current != -1 && !visited[current]) {
            visited[current] = true;
            path->add_back(current);
            current = parent[current];
        }
        while (path->is_not_empty()) {
            std::cout << path->pop_back() << " ";
        }
        std::cout << std::endl;
        delete path;
    }
    delete[] parent;
    delete[] distance;
}

void edge_list::generate_graph(int vertices) {
    if (this->directed) {
        if (numEdges < vertices) {
            numEdges = vertices;
        }
        int* verticesArray = new int[vertices - 1];
        for (int i = 0; i < vertices - 1; ++i) {
            verticesArray[i] = i + 1;
        }
        int vertexStart = 0;
        int vertexEnd;

        for (int i = vertices - 1; i > 0; --i) {
            vertexEnd = rand() % i;
            add_directed_edge(vertexStart, verticesArray[vertexEnd], rand() % (INT_MAX - 1) + 1);
            vertexStart = verticesArray[vertexEnd];
            verticesArray[vertexEnd] = verticesArray[i - 1];
        }
        delete[] verticesArray;

        add_directed_edge(vertexStart, 0, rand() % (INT_MAX - 1) + 1);

        int remaining_edges = numEdges - numVertices;
        int start, end;
        for (int i = 0; i < remaining_edges; ++i) {
            while (true) {
                start = rand() % numVertices;
                end = rand() % numVertices;
                if (are_connected(start, end) < 0) break;
            }
            add_directed_edge(start, end, rand() % (INT_MAX - 1) + 1);
        }
    } else {
        if (numEdges < vertices - 1) {
            numEdges = vertices - 1;
        }
        int* verticesArray = new int[vertices - 1];
        for (int i = 0; i < vertices - 1; ++i) {
            verticesArray[i] = i + 1;
        }
        int vertexStart = 0;
        int vertexEnd;

        for (int i = vertices - 1; i > 0; --i) {
            vertexEnd = rand() % i;
            add_undirected_edge(vertexStart, verticesArray[vertexEnd], rand() % (INT_MAX - 1) + 1);
            vertexStart = verticesArray[vertexEnd];
            verticesArray[vertexEnd] = verticesArray[i - 1];
        }
        delete[] verticesArray;

        int remaining_edges = numEdges - numVertices + 1;
        int start, end;
        for (int i = 0; i < remaining_edges; ++i) {
            while (true) {
                start = rand() % numVertices;
                end = rand() % numVertices;
                if (are_connected(start, end) < 0) break;
            }
            add_undirected_edge(start, end, rand() % (INT_MAX - 1) + 1);
        }
    }
}

void edge_list::setNumEdges(int numEdges) {
    edge_list::numEdges = numEdges;
}

int edge_list::getNumVertices() const {
    return numVertices;
}

int edge_list::getNumEdges() const {
    return numEdges;
}

bool edge_list::has_negative_weights() const {
    if (edges == nullptr) {
        return false;
    }
    auto elem = edges->get_head();
    while (elem) {
        if (elem->value.weight < 0) {
            return true;
        }
        elem = elem->next;
    }
    return false;
}

size_t edge_list::memory_bytes() const {
    if (edges == nullptr) {
        return 0;
    }
    size_t bytes = sizeof(edge_linked_list);
    bytes += edges->length * sizeof(edge_linked_list::ell_elem);
    return bytes;
}

size_t edge_list::total_memory_bytes(BenchmarkAlgorithm algo) const {
    return memory_bytes() + algorithm_auxiliary_bytes(algo, numVertices, numEdges);
}
