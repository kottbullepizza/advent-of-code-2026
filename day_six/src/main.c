#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"

node_t parse_node(char *instruction) {
    dyn_node_arr_t connections = {0};

    int id = 0;
    bool found_to = false; // true if '-' has passed
    int buffer = 0;

    int ins_len = (int)strlen(instruction); 
    for (int i = 0; i <= ins_len; i++) {
        char c = instruction[i];
        
        if (c == '-') {
            found_to = true; 
        } else if (!found_to && '0' <= c && c <= '9') {
            id = id * 10 + (c - 48);
        } else if (c == ',' || c == '\0') {
            // append number into node.instruction and clear buffer
            dna_append(&connections, (node_t){
                    .id = buffer,
                }
            );
            buffer = 0;
        } else if (found_to && '0' <= c && c <= '9') {
            buffer = buffer * 10 + (c - 48);
        }
    }

    return (node_t){
        .id = id,
        .connections = connections,
    };
}

int main(void)
{
    FILE * fp;
    char * line = NULL;
    size_t len = 0;
    ssize_t read;

    char *path = "src/input.txt";

    fp = fopen(path, "r");
    if (fp == NULL) {
        perror(path);
	exit(EXIT_FAILURE);
    }

    dyn_node_arr_t all_nodes = {0};

    while ((read = getline(&line, &len, fp)) != -1) {
        line[strcspn(line, "\n")] = '\0'; // strips '\n'

        //printf("Retrieved line of length %zu:\n", read);
        //printf("%s\n", line);

        node_t new_node = parse_node(line);
        for (int k = 0; k < (int)new_node.connections.length; k++) {
            node_t back = { .id = new_node.connections.nodes[k].id };
            dna_append(&back.connections, (node_t){ .id = new_node.id });
            dna_smart_append(&all_nodes, back);
        }
        dna_smart_append(&all_nodes, new_node);
    }

    // find the four corners
    node_t *corners[4];
    int n_nodes = all_nodes.length;
    
    int corner = 0;
    for (int i = 0; i < n_nodes; i++) {
        node_t *node = &all_nodes.nodes[i];
        
        if (corner < 4 && node->connections.length == 2) { // if it's a corner
            corners[corner] = node;
            corner++;
        }
    }

    printf("Found %d corners\n", corner);
    for (int i = 0; i < corner; i++) {
        printf("Corner %d has id: %d\n", i + 1, corners[i]->id);
    }

    for (int i = 0; i < n_nodes; i++) {
       // printf("%d ,", all_nodes.nodes[i].id);
    }


    dyn_node_arr_t queue = {0}; // a queue of the nodes that have not yet been observed
    int head = 0; // the index of the first item in queue;
    
    for (int i = 0; i < corner; i++) {
        queue.length = 0, head = 0; // reset queue
        for (int n = 0; n < n_nodes; n++) {
            all_nodes.nodes[n].dist = -1; // reset distances
        }
        node_t *curr_corner = corners[i];
        curr_corner->dist = 0;

        dna_append(&queue, (node_t){ .id = curr_corner->id });
        
        while (head < (int)queue.length) { // while the queue isn't empty
            node_t *current = dna_find(&all_nodes, queue.nodes[head].id); // take the first item in the queue
            head++;

            for (int j = 0; j < (int)current->connections.length; j++) { // for connection in current nodes connections
                node_t *neighbour = dna_find(&all_nodes, current->connections.nodes[j].id);
                if (neighbour == NULL) {
                    fprintf(stderr, "node %d lists a connection to id %d, which doesn't exist\n", current->id, current->connections.nodes[j].id);
                    exit(EXIT_FAILURE);
                }

                if (neighbour->dist == -1) {
                    neighbour->dist = current->dist + 1;
                    dna_append(&queue, (node_t){ .id = neighbour->id });
                }
            }
        }

        for (int n = 0; n < n_nodes; n++) { // iterate over all nodes
            int curr_node_dist = all_nodes.nodes[n].dist;
            int curr_node_worst_dist = all_nodes.nodes[n].to_worst_corner;
            
            if (curr_node_dist > curr_node_worst_dist) {
                all_nodes.nodes[n].to_worst_corner = curr_node_dist;
            }
        }
    }    
        
    // iterate over all_nodes, to find the one with the smallest to_worst_dist. That's the middle
    int min_worst = 1000000;
    int middle_id = -1;
    for (int i = 0; i < n_nodes; i++) {
        node_t curr = all_nodes.nodes[i];
        if (curr.to_worst_corner < min_worst) {
            min_worst = curr.to_worst_corner;
            middle_id = curr.id;
        }
    }

    printf("The ID of the middle light: %d\n", middle_id);

    dna_free(&queue);
    dna_free_all(&all_nodes);
    fclose(fp);
    if (line)
        free(line);

    return 0;
}
