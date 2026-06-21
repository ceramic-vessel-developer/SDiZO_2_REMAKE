#include <iostream>
#include <fstream>
#include <queue>
#include <stack>
#include <vector>
#include <algorithm>
#include <climits>
#include "adjacency_list.h"
#include "primVertex.h"
#include "dijkstraVertex.h"
#include "primHeap.h"
#include "Sort.h"
#include "DijkstraHeap.h"
#include "double_linked_list_int.h"

adjacency_list::adjacency_list(int vertices, int density, bool directed) {
    if (vertices<0) vertices = 0;
    if (density<0) density = 0;
    if (density > 100) density = 100;
    numVertices = vertices;
    this->directed = directed;
    srand(time(NULL));
    //declare basic information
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
    if (numVertices<=0) {
        numVertices = 0;
        numEdges = 0;
        this->adjacency_lists = nullptr;
    }else{
        this->adjacency_lists = new double_linked_list * [vertices];

        for (int i = 0; i < vertices; ++i) {
            this->adjacency_lists[i] = new double_linked_list();
        }
    }


}

adjacency_list::adjacency_list(std::string file, bool directed) {
    numVertices = 0;
    numEdges = 0;
    adjacency_lists = nullptr;
    this->directed = directed;

    std::string path = "../input_files/"+file;
    std::fstream f;
    int start, end, weight;

    f.open(path);
    if (f.is_open()){
        f >> numVertices;
        f >> numEdges;
        this->directed = directed;
        if (numVertices<=0) {
            numVertices = 0;
            numEdges = 0;
            this->adjacency_lists = nullptr;
        }else{
            this->adjacency_lists = new double_linked_list * [numVertices];

            for (int i = 0; i < numVertices; ++i) {
                this->adjacency_lists[i] = new double_linked_list();
            }
        }
        if (directed){
            while(f >> start){
                f >> end;
                f >> weight;
                add_directed_edge(start, end, weight);
            }
        }else{
            while(f >> start){
                f >> end;
                f >> weight;
                add_undirected_edge(start, end, weight);
            }
        }

    }else{
        std::cout << "Plik nie zostal poprawnie otwarty" << std::endl;
    }


}

adjacency_list::~adjacency_list() {
    if (adjacency_lists != nullptr) {
        for (int i = 0; i < numVertices; ++i) {
            delete adjacency_lists[i];
        }
        delete [] adjacency_lists;
    }
}

void adjacency_list::add_directed_edge(int start, int end, int weight) {
    if (start < 0 || start >= numVertices || end < 0 || end >= numVertices) {
        std::cout << "Invalid start or end vertex!" << std::endl;
        return;
    }

    this->adjacency_lists[start]->add_back(end,weight);

}

void adjacency_list::add_undirected_edge(int start, int end, int weight) {
    if (start < 0 || start >= numVertices || end < 0 || end >= numVertices) {
        std::cout << "Invalid start or end vertex!" << std::endl;
        return;
    }

    this->adjacency_lists[start]->add_back(end,weight);
    this->adjacency_lists[end]->add_back(start,weight);
}

int adjacency_list::are_connected(int start, int end) {
    edge* temp;
    
    temp = adjacency_lists[start]->select(end);

    if (temp){
        return temp->weight;
    }else{
        return -1;
    }
}

void adjacency_list::display_lists() {
    for (int i = 0; i < numVertices; ++i) {
        std::cout << i <<": ";
        adjacency_lists[i]->show();
        std::cout << std::endl;
    }

}

void adjacency_list::prim(int** parent_p, bool print, OperationMetrics* metrics) {
    if (numVertices == 0){
        return;
    } else if(numVertices == 1){
        return;
    }
    int* parent;
    if (print){
        parent = *parent_p;
    }else {
        parent = new int[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            parent[i] = -1;
        }
    }
    int* key = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        key[i] =INT_MAX;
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

        mstSet[u] = true;
        auto list = adjacency_lists[u]->get_head();
        while (list) {
            if (metrics) metrics->edge_accesses++;
            int v = list->value.neighbour;
            int weight = list->value.weight;
            if (metrics) metrics->comparisons++;
            if (!mstSet[v] && weight < key[v]) {
                if (metrics) metrics->relaxations++;
                key[v] = weight;
                parent[v] = u;
                pq->primVertices[pq->position[v]]->key = weight;
            }
            list = list->next;
        }
    }
    delete[] key;
    delete[] mstSet;
    delete pq;
    if (!print) {
        delete[] parent;
    }
}

void adjacency_list::kruskal(kruskal_edge*** mst_p, bool print, OperationMetrics* metrics) {
    if (numVertices == 0){
        return;
    } else if(numVertices == 1){
        return;
    }
    int edge = 0;
    kruskal_edge** edges = new kruskal_edge * [numEdges];
    for (int u = 0; u < numVertices; u++) {
        auto elem = adjacency_lists[u]->get_head();
        while(elem) {
            if (metrics) metrics->edge_accesses++;
            int v = elem->value.neighbour;
            int weight = elem->value.weight;
            if (directed || u < v) {
                edges[edge] = new kruskal_edge(u, v, weight);
                edge++;
            }
            elem = elem->next;
        }
    }



    Sort::quickSortEdges(edges,0, edge - 1, metrics);

    Subset** subsets = new Subset * [numVertices];

    for (int v = 0; v <numVertices; v++) {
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

    for (int i = 0; i < edge; i++) {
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

void adjacency_list::dijkstra(int source, int end, int** parent_p, int** distance_p, bool print, OperationMetrics* metrics) {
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
    int* distance;
    if (print){
        parent = *parent_p;
        distance = *distance_p;
    }else {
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

        auto elem = adjacency_lists[u]->get_head();
        while(elem) {
            if (metrics) metrics->edge_accesses++;
            int v = elem->value.neighbour;
            int weight = elem->value.weight;

            if (metrics) metrics->comparisons++;
            if (distance[u] + weight < distance[v]) {
                if (metrics) metrics->relaxations++;
                distance[v] = distance[u] + weight;
                pq->dijkstraVertices[pq->position[v]]->distance = distance[v];
                pq->dijkstraVertices[pq->position[v]]->parent = u;
                parent[v] = u;
            }
            elem = elem->next;
        }
    }
    if (!print) {
        delete[] distance;
        delete[] parent;
    }
    delete[] visited;
    delete pq;
}

namespace {

bool relax_bellman_edge(
    int u, int v, int w,
    int* distance, int* parent,
    bool directed,
    OperationMetrics* metrics) {
    bool changed = false;

    if (metrics) metrics->comparisons++;
    if (distance[u] != INT_MAX && distance[u] + w < distance[v]) {
        if (metrics) metrics->relaxations++;
        distance[v] = distance[u] + w;
        parent[v] = u;
        changed = true;
    }

    if (!directed) {
        if (metrics) metrics->comparisons++;
        if (distance[v] != INT_MAX && distance[v] + w < distance[u]) {
            if (metrics) metrics->relaxations++;
            distance[u] = distance[v] + w;
            parent[u] = v;
            changed = true;
        }
    }

    return changed;
}

void mark_negative_cycle_reachable(
    int edge_count,
    kruskal_edge** edges,
    int* distance,
    int* parent,
    bool directed,
    int num_vertices,
    OperationMetrics* metrics) {
    bool negative_cycle = false;

    for (int j = 0; j < edge_count; ++j) {
        if (metrics) metrics->edge_accesses++;
        int u = edges[j]->u;
        int v = edges[j]->v;
        int w = edges[j]->weight;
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

    for (int i = 0; i < num_vertices; ++i) {
        parent[i] = -1;
    }
}

}  // namespace

bool adjacency_list::bellman_ford(int source, int end, int** parent_p, int** distance_p, bool print, OperationMetrics* metrics) {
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
    for (int u = 0; u < numVertices; u++) {
        auto elem = adjacency_lists[u]->get_head();
        while(elem) {
            if (metrics) metrics->edge_accesses++;
            int v = elem->value.neighbour;
            int weight = elem->value.weight;
            if (directed || u < v) {
                edges[edge] = new kruskal_edge(u, v, weight);
                edge++;
            }
            elem = elem->next;
        }
    }

    for (int i = 0; i < numVertices - 1; ++i) {
        for (int j = 0; j < edge; ++j) {
            if (metrics) metrics->edge_accesses++;
            relax_bellman_edge(
                edges[j]->u, edges[j]->v, edges[j]->weight,
                distance, parent, directed, metrics);
        }
    }

    bool negative_cycle = false;
    for (int j = 0; j < edge; ++j) {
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
        mark_negative_cycle_reachable(edge, edges, distance, parent, directed, numVertices, metrics);
    }

    for (int j = 0; j < edge; ++j) {
        delete edges[j];
    }
    delete[] edges;
    if (!print) {
        delete[] distance;
        delete[] parent;
    }
    return !negative_cycle;
}

void adjacency_list::print_dijkstra(int source, int end) {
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

    int* distance = new int[numVertices];
    for (int i = 0; i < numVertices; ++i) {
        distance[i] =INT_MAX;
    }
    dijkstra(source,end,&parent,&distance, true);
    std::cout << "Shortest path from source to vertex " << end << ":" << std::endl;
    if (distance[end] == INT_MAX) {
        std::cout << "No path exists." <<std::endl;
    } else {
        std::cout << "Distance: " << distance[end] << std::endl;
        std::cout << "Path: ";
        double_linked_list_int* path = new double_linked_list_int(0);
        int current = end;
        int path_length = 0;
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

void adjacency_list::printPrim() {
    if (numVertices == 0){
        std::cout << "Graf jest pusty !" << std::endl;
        return;
    } else if(numVertices == 1){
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
        auto elem = adjacency_lists[u]->get_head();
        while(elem) {
            if (elem->value.neighbour == i) {
                std::cout << u << " - " << i << "\t" << elem->value.weight << std::endl;
                break;
            }
            elem = elem->next;
        }
    }

    delete[] parent;

}

void adjacency_list::printKruskal() {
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

void adjacency_list::unionSets(Subset **subsets, int x, int y, OperationMetrics* metrics) {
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

int adjacency_list::findSet(Subset **subsets, int i, OperationMetrics* metrics) {
    if (metrics) metrics->comparisons++;
    if (subsets[i]->parent != i) {
        subsets[i]->parent = findSet(subsets, subsets[i]->parent, metrics);
    }
    return subsets[i]->parent;
}

void adjacency_list::print_bellman_ford(int source, int end) {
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
    bellman_ford(source,end,&parent,&distance, true);
    std::cout << "Shortest path from source to vertex " << end << ":" << std::endl;
    if (distance[end] == INT_MAX || distance[end] == INT_MIN) {
        std::cout << "No path exists." <<std::endl;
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

void adjacency_list::generate_graph(int vertices) {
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

void adjacency_list::setNumEdges(int numEdges) {
    adjacency_list::numEdges = numEdges;
}

int adjacency_list::getNumVertices() const {
    return numVertices;
}

int adjacency_list::getNumEdges() const {
    return numEdges;
}

bool adjacency_list::has_negative_weights() const {
    if (adjacency_lists == nullptr) {
        return false;
    }
    for (int u = 0; u < numVertices; ++u) {
        auto elem = adjacency_lists[u]->get_head();
        while (elem) {
            if (elem->value.weight < 0) {
                return true;
            }
            elem = elem->next;
        }
    }
    return false;
}

size_t adjacency_list::memory_bytes() const {
    size_t bytes = numVertices * sizeof(double_linked_list*);
    for (int i = 0; i < numVertices; ++i) {
        if (adjacency_lists && adjacency_lists[i]) {
            bytes += sizeof(double_linked_list);
            bytes += adjacency_lists[i]->length * sizeof(double_linked_list::dll_elem);
        }
    }
    return bytes;
}

size_t adjacency_list::total_memory_bytes(BenchmarkAlgorithm algo) const {
    return memory_bytes() + algorithm_auxiliary_bytes(algo, numVertices, numEdges);
}
