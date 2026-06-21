#include <iostream>
#include "edge_linked_list.h"

edge_linked_list::ell_elem::ell_elem() = default;

edge_linked_list::edge_linked_list() = default;

edge_linked_list::~edge_linked_list() {
    clear(first);
}

void edge_linked_list::add_back(int start, int end, int weight) {
    ell_elem* node = new ell_elem();
    node->value.start = start;
    node->value.end = end;
    node->value.weight = weight;
    node->previous = last;
    node->next = nullptr;

    if (last) {
        last->next = node;
    } else {
        first = node;
    }
    last = node;
    length++;
}

edge_linked_list::ell_elem* edge_linked_list::get_head() {
    return first;
}

graph_edge* edge_linked_list::find(int start, int end, bool directed) {
    ell_elem* temp = first;
    while (temp) {
        if (directed) {
            if (temp->value.start == start && temp->value.end == end) {
                return &temp->value;
            }
        } else if ((temp->value.start == start && temp->value.end == end) ||
                   (temp->value.start == end && temp->value.end == start)) {
            return &temp->value;
        }
        temp = temp->next;
    }
    return nullptr;
}

void edge_linked_list::show() {
    ell_elem* temp = first;
    while (temp) {
        std::cout << temp->value.start << " - " << temp->value.end << " : " << temp->value.weight << std::endl;
        temp = temp->next;
    }
}

void edge_linked_list::clear(edge_linked_list::ell_elem* elem) {
    if (elem) {
        clear(elem->next);
        delete elem;
    }
}
