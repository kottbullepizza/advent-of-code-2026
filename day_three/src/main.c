#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This day I really wanted a 2D-array, as it would be very easy to search through,
// but holy smokes I blundered like 200 times with pointers and memory-related stuff.

typedef struct {
    int rows;
    int cols;
    char **slots;
} grid_t;

int main(void)
{
    grid_t data = {
        .rows = 1000,
        .cols = 1000,
        .slots = NULL,
    };

    data.slots = malloc(data.rows * sizeof(char *));
    if (data.slots == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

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

    int index = 0;
    while (index < data.rows && (read = getline(&line, &len, fp)) != -1) {
        line[strcspn(line, "\n")] = '\0';

        // printf("Retrieved line of length %zu:\n", read);
        // printf("%s", line);

        data.slots[index] = malloc(strlen(line) + 1);   // room for the chars + '\0'
        strcpy(data.slots[index], line);
        index++;
    }

    data.rows = index;
    data.cols = strlen(data.slots[0]);
    
    int total_squares = 0;

    for (int i = 0; i < data.rows; i++) {
        for (int j = 0; j < data.cols; j++) {
            char *top_l = &data.slots[i][j];
            if(*top_l == '#') { // is the char a possible top-left corner
                
                for(int n = j + 1; n < data.cols; n++) { // searching rest of line for possible top-right corners
                    char *top_r = &data.slots[i][n];
                    
                    if (*top_r == '#') { // is the char a possible top-right corner
                        int side_len = top_r - top_l;

                        if (i + side_len >= data.rows) {
                            continue;
                        }
                        char *btm_l = &data.slots[i + side_len][j];
                        char *btm_r = &data.slots[i + side_len][n];
                        if (*btm_l == '#' && *btm_r == '#') { // is it a full square
                            printf("\nfound a full square!\n");
                            printf("top_l: %c at [%d][%d]\n", *top_l, i, j);
                            printf("top_r: %c at [%d][%d]\n", *top_r, i, n);
                            printf("btm_l: %c at [%d][%d]\n", *btm_l, i + side_len, j);
                            printf("btm_r: %c at [%d][%d]\n", *btm_r, i + side_len, n);
                            total_squares++;
                        }
                    }
                }

            }
        }
    }

    
    printf("This map contains %d squares:\n", total_squares);

    for (int i = 0; i < data.rows; i++) {
        for (int j = 0; j < data.cols; j++) {
            printf("%c", data.slots[i][j]);
        }
        printf("\n");
    }

    fclose(fp);
        for (int r = 0; r < data.rows; r++) {
        free(data.slots[r]);
    }
    free(data.slots);
    if (line)
        free(line);

    return 0;
}
