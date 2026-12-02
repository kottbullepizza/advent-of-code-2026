#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int rs;
    int os;
    int ys;
    int gs;
    int bs;
    int vs;
} number_of_instructions_t;

/*
 * Returns number of steps the program takes from the current position
 * Returns -1, if for some reason the instruction doesn't exist in waypoints
 * */
int exec_instruction(char instruction, int position, char *waypoints) {
    int length = strlen(waypoints);
    int steps = -1;

    for (int i = 1; i <= length; i++) {
    	if (waypoints[(position + i) % length] == instruction) {
	    steps = i;
	    break;
	}
    }

    // printf("Instruction: %c Steps: %d in Waypoints: %s\n", instruction, steps, waypoints);

    return steps;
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
    
    char *waypoints    = "roygbv";
    char *instructions = {0};

    while ((read = getline(&line, &len, fp)) != -1) {
        line[strcspn(line, "\n")] = '\0';
	    
	// printf("Retrieved line of length %zu:\n", read);
        // printf("%s", line);

	instructions = line;
    }
 
    number_of_instructions_t ins = {0};
    
    for (unsigned int i = 0; i <= strlen(instructions) - 1; i++) {
        if (instructions[i] == 'r') { ins.rs++; }
        if (instructions[i] == 'o') { ins.os++; }
        if (instructions[i] == 'y') { ins.ys++; }
        if (instructions[i] == 'g') { ins.gs++; }
        if (instructions[i] == 'b') { ins.bs++; }
        if (instructions[i] == 'v') { ins.vs++; }
    }

    printf("Number of each: r: %d o: %d y: %d g: %d b: %d v: %d\n", ins.rs, ins.os, ins.ys, ins.gs, ins.bs, ins.vs);


    int total_steps = -1;
    int position    = -1;
    
    for (unsigned int i = 0; i <= strlen(instructions) - 1; i++) {
    	int steps = exec_instruction(instructions[i], position, waypoints);	

	position    += steps;
	total_steps += steps;
    }

    printf("A robot with that program would travel a total distance of %d\n", total_steps);

    fclose(fp);
    if (line)
        free(line);


    return 0;
}
