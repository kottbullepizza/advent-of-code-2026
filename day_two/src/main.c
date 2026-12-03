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
 
    int ins[6] = {0};

    for (unsigned int i = 0; i <= strlen(instructions) - 1; i++) {
    	switch (instructions[i]) {
		case 'r':
			ins[0]++;
			break;
		case 'o':
			ins[1]++;
			break;
		case 'y':
			ins[2]++;
			break;
		case 'g':
			ins[3]++;
			break;
		case 'b':
			ins[4]++;
			break;
		case 'v':
			ins[5]++;
			break;
		default:
			break;
	}
    }

    printf("Number of each: r: %d o: %d y: %d g: %d b: %d v: %d\n", ins[0], ins[1], ins[2], ins[3], ins[4], ins[5]);
    int total = 0;
    for (int i = 0; i < 6; i++) {
    	total += ins[i];
    }

    char *sorted_ins = malloc(total + 1);
    if (sorted_ins == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    int index = 0;
    for (int i = 6; i > 0; i--) {
	int count = ins[i % 6];
    	char c;
	if (count > 0) {
	    switch (i % 6) {
	        case 0:
		    c = 'r';
		    break;
		case 1:
		    c = 'o';
		    break;
		case 2:
		    c = 'y';
		    break;
		case 3:
		    c = 'g';
		    break;
		case 4:
		    c = 'b';
		    break;
		case 5:
		    c = 'v';
		    break;
		default:
		    break;
	    }

	    while (count > 0) {
	    	sorted_ins[index] = c;
		index++;
		count--;
	    }
	}
    }
    sorted_ins[total] = '\0';

    printf("Sorted input: %s\n", sorted_ins);

    int total_steps = 0;
    int position    = 0;
    
    for (unsigned int i = 0; i <= strlen(instructions) - 1; i++) {
    	int steps = exec_instruction(instructions[i], position, waypoints);	
	
	if (steps == -1) {
	    printf("The attempted execution of an instruction attempted wasn't found in the file and -1 was returned.");
	} else {	
	    position    += steps;
	    total_steps += steps;
	}
    }

    printf("A robot with that program would travel a total distance of %d\n", total_steps);

    total_steps = 0;
    position    = 0;
    
    for (unsigned int i = 0; i <= strlen(sorted_ins) - 1; i++) {
    	int steps = exec_instruction(sorted_ins[i], position, waypoints);	
	
	if (steps == -1) {
	    printf("The attempted execution of an instruction attempted wasn't found in the file and -1 was returned.");
	} else {	
	    position    += steps;
	    total_steps += steps;
	}
    }

    printf("Part 2: A robot with the sorted program would travel a total distance of %d\n", total_steps);

       

    free(sorted_ins);

    fclose(fp);
    if (line)
        free(line);


    return 0;
}
