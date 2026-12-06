#ifndef NODE_H
#define NODE_H

typedef struct dyn_node_arr_t dyn_node_arr_t;

typedef struct node_t {
    int id;
    dyn_node_arr_t *connections;
} node_t;

struct dyn_node_arr_t {
    node_t *nodes,
    size_t length,
    size_t capacity,
} dyn_node_arr_t;

#endif
