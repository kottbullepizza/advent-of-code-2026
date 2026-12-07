#ifndef NODE_H
#define NODE_H

#include <stddef.h>


typedef struct node_t node_t;

typedef struct dyn_node_arr_t {
    node_t *nodes; // pointer to a not-yet-defined type
    size_t length;
    size_t capacity;
} dyn_node_arr_t;

struct node_t {
    int id;
    dyn_node_arr_t connections;
    int dist;            // number of edges from node to the current corner
    int to_worst_corner; // number of edges from node to the furthest corner
};

bool   dna_contains(dyn_node_arr_t *arr, node_t node);
node_t *dna_find(dyn_node_arr_t *arr, int id);
void   dna_append(dyn_node_arr_t *arr, node_t node);
bool   dna_smart_append(dyn_node_arr_t *arr, node_t node);
node_t dna_pop(dyn_node_arr_t *arr);
void   dna_free(dyn_node_arr_t *arr);
void   dna_free_all(dyn_node_arr_t *arr);

#endif
