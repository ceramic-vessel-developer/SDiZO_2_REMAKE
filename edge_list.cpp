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
    if (numEdges <= 0 || numVertices <= 0) {
        numEdges = 0;
        numVertices = vertices > 0 ? vertices : 0;
        edges = nullptr;
    } else {
        edges = new kruskal_edge *[numEdges];
        for (int i = 0; i < numEdges; ++i) {
            edges[i] = nullptr;
        }
    }
    edgeCount = 0;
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
        edgeCount = 0;
        if (numEdges <= 0 || numVertices <= 0) {
            numEdges = 0;
            edges = nullptr;
        } else {
            edges = new kruskal_edge *[numEdges];
            for (int i = 0; i < numEdges; ++i) {
                edges[i] = nullptr;
            }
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
    if (edges != nullptr) {
        for (int i = 0; i < edgeCount; ++i) {
            delete edges[i];
        }
        delete[] edges;
    }
}

void edge_list::add_directed_edge(int start, int end, int weight) {
    if (start < 0 || start >= numVertices || end < 0 || end >= numVertices) {
        std::cout << "Invalid start or end vertex!" << std::endl;
        return;
    }
    if (edgeCount >= numEdges) {
        std::cout << "No available edge slot!" << std::endl;
        return;
    }
    edges[edgeCount++] = new kruskal_edge(start, end, weight);
}

void edge_list::add_undirected_edge(int start, int end, int weight) {
    if (start < 0 || start >= numVertices || end < 0 || end >= numVertices) {
        std::cout << "Invalid start or end vertex!" << std::endl;
        return;
    }
    if (edgeCount >= numEdges) {
        std::cout << "No available edge slot!" << std::endl;
        return;
    }
    edges[edgeCount++] = new kruskal_edge(start, end, weight);
}

int edge_list::are_connected(int start, int end) {
    for (int i = 0; i < edgeCount; ++i) {
        if (directed) {
            if (edges[i]->u == start && edges[i]->v == end) {
                return edges[i]->weight;
            }
        } else {
            if ((edges[i]->u == start && edges[i]->v == end) ||
                (edges[i]->u == end && edges[i]->v == start)) {
                return edges[i]->weight;
            }
        }
    }
    return -1;
}

void edge_list::display_edges() {
    for (int i = 0; i < edgeCount; ++i) {
        std::cout << edges[i]->u << " - " << edges[i]->v << " : " << edges[i]->weight << std::endl;
    }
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

        if (mstSet[u]) continue;
        mstSet[u] = true;

        for (int e = 0; e < edgeCount; ++e) {
            if (metrics) metrics->edge_accesses++;
            int v = -1;
            int weight = edges[e]->weight;

            if (directed) {
                if (edges[e]->u == u) {
                    v = edges[e]->v;
                } else if (edges[e]->v == u) {
                    v = edges[e]->u;
                }
            } else {
                if (edges[e]->u == u) {
                    v = edges[e]->v;
                } else if (edges[e]->v == u) {
                    v = edges[e]->u;
                }
            }

            if (v != -1) {
                if (metrics) metrics->comparisons++;
                if (!mstSet[v] && weight < key[v]) {
                    if (metrics) metrics->relaxations++;
                    key[v] = weight;
                    parent[v] = u;
                    pq->primVertices[pq->position[v]]->key = weight;
                }
            }
        }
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

    kruskal_edge** sortedEdges = new kruskal_edge *[edgeCount];
    for (int i = 0; i < edgeCount; ++i) {
        sortedEdges[i] = edges[i];
    }

    Sort::quickSortEdges(sortedEdges, 0, edgeCount - 1, metrics);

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
    for (int i = 0; i < edgeCount; i++) {
        if (metrics) metrics->edge_accesses++;
        int u = sortedEdges[i]->u;
        int v = sortedEdges[i]->v;

        int uParent = findSet(subsets, u, metrics);
        int vParent = findSet(subsets, v, metrics);

        if (metrics) metrics->comparisons++;
        if (uParent != vParent) {
            if (print) {
                mst[edgeIndex] = new kruskal_edge(sortedEdges[i]->u, sortedEdges[i]->v, sortedEdges[i]->weight);
            } else {
                mst[edgeIndex] = sortedEdges[i];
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
    delete[] sortedEdges;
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

        for (int e = 0; e < edgeCount; ++e) {
            if (metrics) metrics->edge_accesses++;
            int v = -1;
            int weight = edges[e]->weight;

            if (directed) {
                if (edges[e]->u == u) {
                    v = edges[e]->v;
                }
            } else {
                if (edges[e]->u == u) {
                    v = edges[e]->v;
                } else if (edges[e]->v == u) {
                    v = edges[e]->u;
                }
            }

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

    auto relax_edge = [&](int u, int v, int w) {
        if (metrics) metrics->comparisons++;
        if (distance[u] != INT_MAX && distance[u] + w < distance[v]) {
            if (metrics) metrics->relaxations++;
            distance[v] = distance[u] + w;
            parent[v] = u;
        }
        if (!directed) {
            if (metrics) metrics->comparisons++;
            if (distance[v] != INT_MAX && distance[v] + w < distance[u]) {
                if (metrics) metrics->relaxations++;
                distance[u] = distance[v] + w;
                parent[u] = v;
            }
        }
    };

    for (int i = 0; i < numVertices - 1; ++i) {
        for (int j = 0; j < edgeCount; ++j) {
            if (metrics) metrics->edge_accesses++;
            relax_edge(edges[j]->u, edges[j]->v, edges[j]->weight);
        }
    }

    bool negative_cycle = false;
    for (int j = 0; j < edgeCount; ++j) {
        if (metrics) metrics->edge_accesses++;
        int u = edges[j]->u;
        int v = edges[j]->v;
        int w = edges[j]->weight;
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
        for (int j = 0; j < edgeCount; ++j) {
            if (metrics) metrics->edge_accesses++;
            int u = edges[j]->u;
            int v = edges[j]->v;
            int w = edges[j]->weight;
            if (distance[u] != INT_MAX && distance[u] + w < distance[v]) {
                distance[v] = INT_MIN;
            }
            if (!directed && distance[v] != INT_MAX && distance[v] + w < distance[u]) {
                distance[u] = INT_MIN;
            }
        }
        for (int i = 0; i < numVertices - 1; ++i) {
            for (int j = 0; j < edgeCount; ++j) {
                if (metrics) metrics->edge_accesses++;
                int u = edges[j]->u;
                int v = edges[j]->v;
                if (distance[u] == INT_MIN) {
                    distance[v] = INT_MIN;
                }
                if (!directed && distance[v] == INT_MIN) {
                    distance[u] = INT_MIN;
                }
            }
        }
        for (int i = 0; i < numVertices; ++i) {
            parent[i] = -1;
        }
    }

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
        if (weight < 0 && are_connected(i, u) >= 0) {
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

size_t edge_list::memory_bytes() const {
    size_t bytes = numEdges * sizeof(kruskal_edge *);
    for (int i = 0; i < edgeCount; ++i) {
        bytes += sizeof(kruskal_edge);
    }
    return bytes;
}

size_t edge_list::total_memory_bytes(BenchmarkAlgorithm algo) const {
    return memory_bytes() + algorithm_auxiliary_bytes(algo, numVertices, numEdges);
}
