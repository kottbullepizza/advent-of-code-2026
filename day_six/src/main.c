#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"

node_t parse_node(char *instruction) {
    node_t connections[4];

    int id = 0;
    bool found_to = false; // true if '-' has passed
    int buffer = 0;
    int index = 0;

    for (int i = 0; i < (int)strlen(instruction); i++) {
        char c = instruction[i];
        
        if (c == '-') {
            found_to = true; 
        } else if (!found_to && '0' <= c && c <= '9') {
            id = id * 10 + (c - 48);
        } else if (c == ',') {
            // append number into node.instruction and clear buffer
            connections[index] = (node_t){
                .id = buffer,
            };
            buffer = 0;
            index++;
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

    while ((read = getline(&line, &len, fp)) != -1) {
        line[strcspn(line, "\n")] = '\0'; // strips '\n'

        //printf("Retrieved line of length %zu:\n", read);
        //printf("%s\n", line);
    }

    fclose(fp);
    if (line)
        free(line);

    return 0;
}
