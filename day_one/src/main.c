#define _GNU_SOURCE
#define MAX_ID 999
#include <stdio.h>
#include <stdlib.h>

// This is a reasonably efficient way to solve the problem, but my primary goal was to practice my C writing, using structs, arrays, for- and while loops.
// The most prominent bug I encountered was:
// - Not initializing the array, so garbage values were left and ran with, returning some rather interesting results.

typedef struct {
    int a;
    int b;
    int c;
    unsigned char as;
    unsigned char bs;
    unsigned char cs;
} three_most_common_t;

three_most_common_t replace_least_common_if_more_common(three_most_common_t abcs, int d, unsigned char ds) {
    if(abcs.as > abcs.bs) {
	if(abcs.bs > abcs.cs && ds > abcs.cs) { // cs is smallest
	    abcs.c  = d;
	    abcs.cs = ds;
	} else if (ds > abcs.bs) { // bs is smallest
	    abcs.b  = d;
	    abcs.bs = ds;
	}
    } else {
	if(abcs.as > abcs.cs && ds > abcs.cs) { // cs is smallest
	    abcs.c  = d;
	    abcs.cs = ds;
	} else if (ds > abcs.as) { // as is smallest
            abcs.a  = d;
	    abcs.as = ds;
        }
    }

    return abcs;
}

three_most_common_t replace_most_common_if_less_common(three_most_common_t abcs, int d, unsigned char ds) {
    if(ds == 0) { return abcs; } // only IDs that actually appear are considered "appearing least amount of times"
    
    if(abcs.as < abcs.bs) {
	if(abcs.bs < abcs.cs && ds < abcs.cs) { // cs is largest
	    abcs.c  = d;
	    abcs.cs = ds;
	} else if (ds < abcs.bs) { // bs is largest
	    abcs.b  = d;
	    abcs.bs = ds;
	}
    } else {
	if(abcs.as < abcs.cs && ds < abcs.cs) { // cs is largest
	    abcs.c  = d;
	    abcs.cs = ds;
	} else if (ds < abcs.as) { // as is largest
            abcs.a  = d;
	    abcs.as = ds;
        }
    }

    return abcs;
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

    // The index represents the ID. The value at that index represents the number of times it occurs in input.txt.
    unsigned char index_arr[MAX_ID + 1] = {0}; // all values (IDs) in the input file are in-between 1 and 999. 
				  // For type unsigned char: no ID should exist more than 255 times.

    while ((read = getline(&line, &len, fp)) != -1) {
        // printf("Retrieved line of length %zu:\n", read);
        // printf("%s", line);

	int id = atoi(line);
	index_arr[id] += 1;
    }

    fclose(fp);
    if (line)
        free(line);

    three_most_common_t abcs = {0};
    three_most_common_t least_common = {
        .as = 255,
	.bs = 255,
	.cs = 255,
    };
    for(int i = 0; i <= MAX_ID; i++) {
	abcs         = replace_least_common_if_more_common(abcs, i, index_arr[i]); // uncomment for first part
	least_common = replace_most_common_if_less_common(least_common, i, index_arr[i]); // uncomment for second part
    }
    
    printf("ID (a): %d occurred %d times\n", abcs.a, abcs.as);
    printf("ID (b): %d occurred %d times\n", abcs.b, abcs.bs);
    printf("ID (c): %d occurred %d times\n", abcs.c, abcs.cs);

    printf("Multiplying the three most common IDs gives: %d * %d * %d = %d\n", abcs.a, abcs.b, abcs.c, abcs.a * abcs.b * abcs.c);

     
    printf("ID (a): %d occurred %d times\n", least_common.a, least_common.as);
    printf("ID (b): %d occurred %d times\n", least_common.b, least_common.bs);
    printf("ID (c): %d occurred %d times\n", least_common.c, least_common.cs);

    printf("Multiplying the three least common IDs gives: %d * %d * %d = %d\n",
        least_common.a, least_common.b, least_common.c, least_common.a * least_common.b * least_common.c);

    return 0;
}

