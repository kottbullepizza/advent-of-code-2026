#include <stdio.h>
#include <stdlib.h>
#include "node.h"


// Checks whether the array contains a given node
// Only compares id
bool dna_contains(dyn_node_arr_t *arr, node_t node) {
    for (int i = 0; i < (int)arr->length; i++) {
        if (arr->nodes[i].id == node.id) {
            return true;
        }
    }
    return false;
}

node_t *dna_find(dyn_node_arr_t *arr, int id) {
    for (int i = 0; i < (int)arr->length; i++) {
        if (arr->nodes[i].id == id) {
            return &arr->nodes[i];
        }
    }
    return NULL;
}

// Adds node to the end, growing the buffer when it's full.
// assumes the array doesn't already contain node
void dna_append(dyn_node_arr_t *arr, node_t node) { 
    if (arr->length == arr->capacity) {
        size_t new_capacity = arr->capacity ? arr->capacity * 2 : 4;
        node_t *tmp = realloc(arr->nodes, new_capacity * sizeof *arr->nodes);
        
        if (tmp == NULL) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
        arr->nodes    = tmp;
        arr->capacity = new_capacity;
    }

    arr->nodes[arr->length] = node;
    arr->length++;
}

// Adds node to the end, growing the buffer when it's full.
// Returns true if a node with that id already exists, and only appends connections
bool dna_smart_append(dyn_node_arr_t *arr, node_t node) {
    for (int i = 0; i < (int)arr->length; i++) {
        if (arr->nodes[i].id == node.id) {
            node_t *existing = &arr->nodes[i];

            // Add the connections the existing node doesn't have yet
            for (int j = 0; j < (int)node.connections.length; j++) {
                node_t conn = node.connections.nodes[j];
                if (!dna_contains(&existing->connections, conn)) {
                    dna_append(&existing->connections, conn);
                }
            }

            dna_free(&node.connections);   // merged into existing, so free the incoming buffer
            return true;
        }
    }

    dna_append(arr, node);   // the graph now owns node.connections
    return false;
}

// Removes the last node and returns it. Exits if the array is empty.
node_t dna_pop(dyn_node_arr_t *arr) {
    if (arr->length == 0) {
        fprintf(stderr, "da_pop: array is empty\n");
        exit(EXIT_FAILURE);
    }

    arr->length--;
    return arr->nodes[arr->length];
}

// Frees the buffer and resets the array to empty.
void dna_free(dyn_node_arr_t *arr) {
    free(arr->nodes);
    arr->nodes  = NULL;
    arr->length   = 0;
    arr->capacity = 0;
}

// Frees every node's connections, then the array itself
void dna_free_all(dyn_node_arr_t *arr) {
    for (size_t i = 0; i < arr->length; i++) {
        dna_free(&arr->nodes[i].connections);
    }
    dna_free(arr);
}
