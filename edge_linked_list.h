#ifndef SDIZO_2_REMAKE_EDGE_LINKED_LIST_H
#define SDIZO_2_REMAKE_EDGE_LINKED_LIST_H


#include "graph_edge.h"

class edge_linked_list {
public:
    int length = 0;

    struct ell_elem {
        ell_elem();

        graph_edge value;
        ell_elem* previous;
        ell_elem* next;
    };

    edge_linked_list();
    ~edge_linked_list();

    void add_back(int start, int end, int weight);
    ell_elem* get_head();
    graph_edge* find(int start, int end, bool directed);
    void show();

private:
    void clear(ell_elem* elem);

    ell_elem* first = nullptr;
    ell_elem* last = nullptr;
};


#endif
