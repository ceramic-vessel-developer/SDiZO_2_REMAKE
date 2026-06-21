#include <cstdlib>
#include <iostream>
#include <fstream>
#include "incidence_matrix.h"
#include "primVertex.h"
#include "dijkstraVertex.h"
#include "Sort.h"
#include "DijkstraHeap.h"
#include "primHeap.h"
#include "double_linked_list_int.h"
#include <vector>
#include <climits>

incidence_matrix::incidence_matrix(int vertices, int density, bool directed) {
    srand(time(NULL));
    if (vertices<0) vertices = 0;
    if (density<0) density = 0;
    if (density > 100) density = 100;
    //declare basic information
    this->directed = directed;
    this->numVertices = vertices;
    if (directed){
        this->numEdges = (int)(((float)(vertices * (vertices - 1))*density)/100);
        if (numEdges < vertices) {
            numEdges = vertices;
        }
    }else{
        this->numEdges = (int)(((float)(vertices * (vertices - 1) / 2)*density)/100);
        if (numEdges < vertices - 1) {
            numEdges = vertices - 1;
        }

    }
    if (numEdges<=0){
        numEdges = 0;
        this->matrix = nullptr;
        this->weights = nullptr;
    } else {
        if (numVertices > 1) {
            this->matrix = new int *[numEdges];
            this->weights = new int[numEdges];
            for (int i = 0; i < numEdges; ++i) {
                matrix[i] = new int[numVertices];
                for (int j = 0; j < numVertices; ++j) {
                    matrix[i][j] = 0;
                }
            }
        }else{
            numEdges = 0;
        }
    }


}

void incidence_matrix::generate_matrix(int vertices){
    if (this->directed){
        //Generating matrix for directed graph
        if (numEdges < vertices) {
            numEdges = vertices;
        }
        int *verticesArray = new int[vertices - 1];
        for (int i = 0; i < vertices - 1; ++i) {
            verticesArray[i] = i + 1;
        }
        int vertexStart = 0;
        int vertexEnd;
        int edgeIndex = 0;

        // Ensuring that graph is connected
        for (int i = vertices - 1; i > 0; --i) {
            vertexEnd = rand()%i;

            add_directed_edge(vertexStart,verticesArray[vertexEnd],rand()%(INT_MAX-1)+1);
            ++edgeIndex;
            vertexStart = verticesArray[vertexEnd];
            verticesArray[vertexEnd] = verticesArray[i - 1];
        }
        delete[] verticesArray;

        //creating a cycle
        add_directed_edge(vertexStart,0,rand()%(INT_MAX-1)+1);

        //adding the rest of the graph

        int remaining_edges = numEdges - numVertices;
        int start;
        int end;

        for (int i = 0; i < remaining_edges; ++i) {
            while (true){
                start = rand()%numVertices;
                end = rand()%numVertices;
                if (are_connected(start,end) < 0) break;
            }
            add_directed_edge(start, end, rand()%(INT_MAX-1)+1);
        }

    }
    else{
        //Generating matrix for undirected graph
        if (numEdges < vertices - 1) {
            numEdges = vertices - 1;
        }
        int *verticesArray = new int[vertices - 1];
        for (int i = 0; i < vertices - 1; ++i) {
            verticesArray[i] = i + 1;
        }
        int vertexStart = 0;
        int vertexEnd;
        int edgeIndex = 0;

        // Ensuring that graph is connected
        for (int i = vertices - 1; i > 0; --i) {
            vertexEnd = rand()%i;

            add_undirected_edge(vertexStart,verticesArray[vertexEnd],rand()%(INT_MAX-1)+1);
            ++edgeIndex;
            vertexStart = verticesArray[vertexEnd];
            verticesArray[vertexEnd] = verticesArray[i - 1];
        }
        delete[] verticesArray;
        //adding the rest of the graph

        int remaining_edges = numEdges - numVertices + 1;
        int start;
        int end;

        for (int i = 0; i < remaining_edges; ++i) {
            while (true){
                start = rand()%numVertices;
                end = rand()%numVertices;
                if (are_connected(start,end) < 0) break;
            }
            add_undirected_edge(start, end, rand()%(INT_MAX-1)+1);
        }

    }

}

void incidence_matrix::displayMatrix() {
    for (int i = 0; i < numEdges; i++) {
        for (int j = 0; j < numVertices; j++) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "Weights:" << std::endl;
    for (int i = 0; i < numEdges; ++i) {
        std::cout << weights[i] << " ";
    }
    std::cout << std::endl;
}

incidence_matrix::incidence_matrix(std::string file, bool directed) {
    numVertices = 0;
    numEdges = 0;
    matrix = nullptr;
    weights = nullptr;
    this->directed = directed;

    std::string path = "../input_files/"+file;
    std::fstream f;
    int start, end, weight;

    f.open(path);
    if (f.is_open()){
        f >> numVertices;
        f >> numEdges;
        this->directed = directed;
        if (numEdges<=0){
            numEdges = 0;
            this->matrix = nullptr;
            this->weights = nullptr;
        } else {
            if (numVertices > 1) {
                this->matrix = new int *[numEdges];
                this->weights = new int[numEdges];
                for (int i = 0; i < numEdges; ++i) {
                    matrix[i] = new int[numVertices];
                    for (int j = 0; j < numVertices; ++j) {
                        matrix[i][j] = 0;
                    }
                }
            } else {
                numEdges = 0;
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
    }else{
        std::cout << "Plik nie zostal poprawnie otwarty" << std::endl;
    }

}

incidence_matrix::~incidence_matrix() {
    if(weights != nullptr){
        delete[] weights;
    }
    if(matrix != nullptr) {
        for (int i = 0; i < numEdges; ++i) {
            delete[] matrix[i];
        }
        delete[] matrix;
    }
}

void incidence_matrix::add_directed_edge(int start, int end, int weight) {
    if (start < 0 || start >= numVertices || end < 0 || end >= numVertices) {
        std::cout << "Invalid start or end vertex!" << std::endl;
        return;
    }

    // Find an available edge slot in the matrix
    int edge = -1;
    bool empty;
    for (int i = 0; i < numEdges; i++) {
        empty = true;
        for (int j = 0; j <numVertices ; ++j) {
            if(matrix[i][j] != 0){
                empty = false;
                break;
            }
        }
        if (empty){
            edge = i;
            break;
        }
    }

    if (edge == -1) {
        std::cout << "No available edge slot!" << std::endl;
        return;
    }

    // Add the edge between start and end vertices
    matrix[edge][start] = 1;
    matrix[edge][end] = -1;
    weights[edge] = weight;

}

void incidence_matrix::add_undirected_edge(int start, int end, int weight) {
    if (start < 0 || start >= numVertices || end < 0 || end >= numVertices) {
        std::cout << "Invalid start or end vertex!" << std::endl;
        return;
    }

    int edge = -1;
    bool empty;
    for (int i = 0; i < numEdges; i++) {
        empty = true;
        for (int j = 0; j <numVertices ; ++j) {
            if(matrix[i][j] != 0){
                empty = false;
                break;
            }
        }
        if (empty){
            edge = i;
            break;
        }
    }

    if (edge == -1) {
        std::cout << "No available edge slot!" << std::endl;
        return;
    }

    matrix[edge][start] = 1;
    matrix[edge][end] = 1;
    weights[edge] = weight;

}

int incidence_matrix::are_connected(int start, int end) {
    for (int j = 0; j < numEdges; j++) {
        if (matrix[j][start] == 1 && matrix[j][end] != 0) {
            return weights[j];
        }
    }
    return -1;
}


int incidence_matrix::getNumVertices() const {
    return numVertices;
}

int incidence_matrix::getNumEdges() const {
    return numEdges;
}

void incidence_matrix::prim(int** parent_p, int** key_p, bool print, OperationMetrics* metrics) {
    if (numVertices == 0){
        return;
    } else if(numVertices == 1){
        return;
    }
    int *parent;
    int* key;
    if (print){
        parent = *parent_p;
        key = *key_p;
    }else {
        parent = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            parent[i] = -1;
        }

        key = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            key[i] = INT_MAX;
        }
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

        for (int e = 0; e < numEdges; e++) {
            if (metrics) metrics->edge_accesses++;
            int v = -1;
            if (matrix[e][u] != 0) {
                for (int i = 0; i < numVertices; i++) {
                    if (metrics) metrics->comparisons++;
                    if (matrix[e][i] == 1 && i != u) {
                        v = i;
                        break;
                    }
                }
            }

            if (v != -1) {
                if (metrics) metrics->comparisons++;
                if (!mstSet[v] && weights[e] < key[v]) {
                    if (metrics) metrics->relaxations++;
                    key[v] = weights[e];
                    parent[v] = u;
                    pq->primVertices[pq->position[v]]->key = weights[e];
                }
            }
        }
    }
    delete[] mstSet;
    if (!print) {
        delete[] key;
        delete[] parent;
    }
    delete pq;
}

void incidence_matrix::kruskal(kruskal_edge*** mst_p, bool print, OperationMetrics* metrics) {
    if (numVertices == 0){
        return;
    } else if(numVertices == 1){
        return;
    }


    int v = 0,u = 0, edge = 0;


    kruskal_edge** edges = new kruskal_edge * [numEdges];

    for (int e = 0; e < numEdges; e++) {
        if (metrics) metrics->edge_accesses++;
        v = -1;
        u = -1;
        for (int i = 0; i < numVertices; ++i) {
            if(matrix[e][i]){
                if (v == -1){
                    v = i;
                }else{
                    u = i;
                    edges[edge] = new kruskal_edge(v, u, weights[e]);
                    edge++;
                    break;
                }
            }
        }
    }



    Sort::quickSortEdges(edges,0,numEdges-1, metrics);

    Subset** subsets = new Subset * [numVertices];


    for (int v = 0; v < numVertices; v++) {
        subsets[v] = new Subset();
        subsets[v]->parent = v;
        subsets[v]->rank = 0;
    }
    kruskal_edge** mst;
    if (print){
        mst = *mst_p;
    }else {
        mst = new kruskal_edge *[numVertices - 1];
    }
    int edgeCount = 0;

    for (int i = 0; i< numEdges;i++) {
        if (metrics) metrics->edge_accesses++;
        int u = edges[i]->u;
        int v = edges[i]->v;

        int uParent = findSet(subsets, u, metrics);
        int vParent = findSet(subsets, v, metrics);

        if (metrics) metrics->comparisons++;
        if (uParent != vParent) {
            if (print) {
                mst[edgeCount] = new kruskal_edge(edges[i]->u, edges[i]->v, edges[i]->weight);
            } else {
                mst[edgeCount] = edges[i];
            }
            unionSets(subsets, uParent, vParent, metrics);
            edgeCount++;
        }

        if (edgeCount == numVertices - 1) {
            break;
        }
    }
    for (int v = 0; v < numVertices; ++v) {
        delete subsets[v];
    }
    delete[] subsets;
    for (int i = 0; i < edge; ++i) {
        delete edges[i];
    }
    delete[] edges;
    if (!print) {
        delete[] mst;
    }

}

bool incidence_matrix::bellman_ford(int source, int end, int** parent_p, int** distance_p, bool print, OperationMetrics* metrics) {
    if (source > numVertices-1 || source < 0 || end > numVertices-1 || end < 0){
        return true;
    }

    if (numVertices == 0){
        return true;
    }else if (numVertices == 1){
        return true;
    }
    int* distance;
    int* parent;
    if (print){
        distance = *distance_p;
        parent = *parent_p;
    }else {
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
    kruskal_edge** edges = new kruskal_edge * [numEdges];

    for (int e = 0; e < numEdges; e++) {
        if (metrics) metrics->edge_accesses++;
        int v = -1;
        int u = -1;
        for (int i = 0; i < numVertices; ++i) {
            if(matrix[e][i] == -1) {
                v = i;
            } else if (matrix[e][i] == 1) {
                u = i;
            }
            if (v != -1 && u != -1) {
                edges[edge] = new kruskal_edge(u, v, weights[e]);
                edge++;
                break;
            }

        }
    }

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
        for (int j = 0; j < edge; j++) {
            if (metrics) metrics->edge_accesses++;
            relax_edge(edges[j]->u, edges[j]->v, edges[j]->weight);
        }
    }

    bool negative_cycle = false;
    for (int j = 0; j < edge; j++) {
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
        for (int j = 0; j < edge; j++) {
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
            for (int j = 0; j < edge; j++) {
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

    for (int j = 0; j < edge; ++j) {
        delete edges[j];
    }
    delete[] edges;
    if (!print) {
        delete[] parent;
        delete[] distance;
    }
    return !negative_cycle;
}

void incidence_matrix::printPrim() {
    if (numVertices == 0){
        std::cout << "Graf jest pusty !" << std::endl;
        return;
    } else if(numVertices == 1){
        std::cout << "Minimum Spanning Tree:" << std::endl;
        return;
    }

    int *parent = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        parent[i] = -1;
    }

    int* key = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        key[i] =INT_MAX;
    }
    prim(&parent,&key, true);
    std::cout << "Minimum Spanning Tree:\n";
    std::cout << "Edge\tWeight\n";
    for (int i = 1; i < numVertices; i++) {
        int u = parent[i];
        std::cout << u << " - " << i << "\t" << key[i] << std::endl;
    }
    delete[] key;
    delete[] parent;
}

void incidence_matrix::dijkstra(int source, int end, int** parent_p, int** distance_p, bool print, OperationMetrics* metrics) {
    if (source > numVertices-1 || source < 0 || end > numVertices-1 || end < 0){
        return;
    }

    if (numVertices == 0){
        return;
    }else if (numVertices == 1){
        return;
    }
    if (has_negative_weights()) {
        return;
    }
    int *parent;
    int* dist;
    if (print){
        parent = *parent_p;
        dist = *distance_p;
    }else {
        parent = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            parent[i] = -1;
        }

        dist = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            dist[i] = INT_MAX;
        }
    }


    DijkstraHeap* pq = new DijkstraHeap(numVertices);

    dist[source] = 0;
    pq->dijkstraVertices[source]->distance = dist[source];
    pq->dijkstraVertices[source]->parent = -1;

    while (pq->is_not_empty()) {
        pq->create_heap(metrics);
        auto elem = pq->pop_min(metrics);
        int u = elem->index;


        for (int e = 0; e < numEdges; e++) {
            if (metrics) metrics->edge_accesses++;
            if (matrix[e][u] == 1) {
                int v = -1;

                for (int j = 0; j < numVertices; j++) {
                    if (metrics) metrics->comparisons++;
                    if (matrix[e][j] == -1 ) {
                        v = j;
                        break;
                    }
                }

                if (v != -1) {
                    int weight = weights[e];

                    if (metrics) metrics->comparisons++;
                    if (dist[u] + weight < dist[v]) {
                        if (metrics) metrics->relaxations++;
                        dist[v] = dist[u] + weight;
                        pq->dijkstraVertices[pq->position[v]]->distance = dist[v];
                        pq->dijkstraVertices[pq->position[v]]->parent = u;
                        parent[v] = u;
                    }
                }
            }
        }
    }
    if (!print) {
        delete[] dist;
        delete[] parent;
    }
    delete pq;

}

void incidence_matrix::printDijkstra(int source, int end) {
    if (source > numVertices-1 || source < 0 || end > numVertices-1 || end < 0){
        std::cout << "Nieprawidlowe wiercholki" << std::endl;
        return;
    }
    if (numVertices == 0){
        std::cout <<"Sciezka nie istnieje poniewaz graf jest pusty" << std::endl;
        return;
    }else if (numVertices == 1){
        std::cout << "Distance: " << end << " 0" << std::endl;
        std::cout << "Path: " << std::endl;
        return;
    }
    if (has_negative_weights()) {
        std::cout << "Algorytm Dijkstry nie obsluguje ujemnych wag. Uzyj Bellmana-Forda." << std::endl;
        return;
    }
    int *parent = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        parent[i] = -1;
    }

    int* dist = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        dist[i] =INT_MAX;
    }
    dijkstra(source,end,&parent,&dist,true);
    std::cout << "Shortest path from source to vertex " << end << ":" << std::endl;
    if (dist[end] == INT_MAX) {
        std::cout << "No path exists." << std::endl;
    } else {
        std::cout << "Distance: " << dist[end] << std::endl;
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
    delete[] dist;
    delete[] parent;
}

void incidence_matrix::printKruskal() {
    if (numVertices == 0){
        std::cout << "Graf jest pusty !" << std::endl;
        return;
    } else if(numVertices == 1){
        std::cout << "Minimum Spanning Tree:" << std::endl;
        return;
    }


    kruskal_edge** mst = new kruskal_edge * [numVertices-1];
    kruskal(&mst, true);
    std::cout << "Minimum Spanning Tree:\n";
    std::cout << "Edge\tWeight\n";
    for (int i = 0; i<numVertices-1; i++) {
        if (mst[i]) {
            std::cout << mst[i]->u << " - " << mst[i]->v << " \t " << mst[i]->weight << "\n";
            delete mst[i];
        }
    }
    delete[] mst;
}

int incidence_matrix::findSet(Subset **subsets, int i, OperationMetrics* metrics) {
    if (metrics) metrics->comparisons++;
    if (subsets[i]->parent != i) {
        subsets[i]->parent = findSet(subsets, subsets[i]->parent, metrics);
    }
    return subsets[i]->parent;
}

void incidence_matrix::unionSets(Subset **subsets, int x, int y, OperationMetrics* metrics) {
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


void incidence_matrix::print_bellman_ford(int source, int end) {
    if (source > numVertices-1 || source < 0 || end > numVertices-1 || end < 0){
        std::cout << "Nieprawidlowe wiercholki" << std::endl;
        return;
    }
    if (numVertices == 0){
        std::cout <<"Sciezka nie istnieje poniewaz graf jest pusty" << std::endl;
        return;
    }else if (numVertices == 1){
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
    bellman_ford(source,end,&parent,&distance,true);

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
            std::cout << path->pop_back()<< " ";
        }
        std::cout << std::endl;
        delete path;
    }
    delete[] parent;
    delete[] distance;

}

void incidence_matrix::setNumEdges(int numEdges) {
    incidence_matrix::numEdges = numEdges;
}

bool incidence_matrix::has_negative_weights() const {
    if (weights == nullptr) {
        return false;
    }
    for (int i = 0; i < numEdges; ++i) {
        if (weights[i] < 0) {
            return true;
        }
    }
    return false;
}

size_t incidence_matrix::memory_bytes() const {
    if (matrix == nullptr) {
        return 0;
    }
    return numEdges * numVertices * sizeof(int) + numEdges * sizeof(int);
}

size_t incidence_matrix::total_memory_bytes(BenchmarkAlgorithm algo) const {
    return memory_bytes() + algorithm_auxiliary_bytes(algo, numVertices, numEdges);
}

incidence_matrix::incidence_matrix() = default;

