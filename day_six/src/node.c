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

// Adds node to the end, growing the buffer when it's full.
// assumes the array doesn't already contain node
void dna_append(dyn_node_arr_r *arr, node_t node) { 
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
// Returns true if a node with that id already existed
bool dna_smart_append(dyn_node_arr_t *arr, node_t node) {
    for (int i = 0; i < (int)arr->length; i++) { // for every node in arr
        if (arr->nodes[i]->id == node.id) { // if node already exists
            // add unique connections from node_id to nodes[i]
            for (int j = 0; j < (int)node.connections->length; j++) { // for every node in connections (in the node from arr)
                if (!dna_contains(arr->nodes, node.connections[i])) { // if the node doesn't exist in the nodes // most likely something wrong here. I gotta sleep
                    dna_append(arr->nodes, node.connections[i]);
                }
            }
        }
    }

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
    arr->buttons  = NULL;
    arr->length   = 0;
    arr->capacity = 0;
}
