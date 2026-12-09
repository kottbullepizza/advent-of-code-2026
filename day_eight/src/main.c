#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void create_string(char *destination, char *seed, int len) {
    int seed_len = strlen(seed);
    int pos  = 0;

    printf("------ PRINTING SEED: -------\n");
    for (int i = 0; i < seed_len; i++) {
        printf("%c ", seed[i]);
    }
    printf("\n---- DONE PRINTING SEED  ----\n");

    
    //for (int i = 0; i < number_of_chars && strlen(destination) - 1 < len; i++) {
    //printf("LENGTH OF DESTINATION ARRAY: %d\n", len);


    // copy seed to destination
    for (int i = 0; i < seed_len; i++) {
        destination[i] = seed[i];
        pos++;
    }

    int num_of_chars = 1;

    for (int i = 0, take = 0; pos < len - 1; pos++, take--) {
        //printf("Taking destination[take] = %c and setting it at pos: %d\n", destination[take], pos);
        destination[pos] = destination[take];

        if (i == take) {
            num_of_chars++;
            i++;
            take = i + num_of_chars;

            //destination[pos + 1] = '\0';
            //printf("\nNUMBER_OF_CHARS INCREASED TO: %d\n", num_of_chars);
            
            for (int i = 0; i < len; i++) {
                if (destination [i] == '\0') { break; }
                //printf("%c", destination[i]);
            }
        }
    }

    destination[len - 1] = '\0';


    num_of_chars++;
    destination[len - 1] = '\0';

    //printf("LENGTH OF FINAL DESTINATION ARRAY: %d\n", (int)strlen(destination));
    
    printf("--- PRINTING DESTINATION: ---\n");
    for (int i = 0; i < len; i++) {
        printf("%c", destination[i]);
    }
    printf("\n- DONE PRINTING DESTINATION -\n");
}

int main(void)
{
    char *seed = NULL;
    int start  = 0;
    int length = 0;

    FILE * fp;
    char * line = NULL;
    size_t len = 0;
    ssize_t read;

    char *path = "src/input1.txt";

    fp = fopen(path, "r");
    if (fp == NULL) {
        perror(path);
	exit(EXIT_FAILURE);
    }

    while ((read = getline(&line, &len, fp)) != -1) {
        line[strcspn(line, "\n")] = '\0'; // strips '\n'

        printf("Retrieved line of length %zu:\n", read);
        printf("%s\n", line);

        if (strstr(line, "Seed: ")) {
            size_t len = 50;
            seed = malloc(len + 1);
            strcpy(seed, line + 6);
            //printf("%s\n", seed);
        } else if (strstr(line, "Password start: ")) {
            for (int i = 16; i < (int)strlen(line); i++) {
                char c = line[i];
                start = start * 10 + (c - 48);
            }
            //printf("%s\n", seed);
        } else if (strstr(line, "Password length: ")) {
            for (int i = 17; i < (int)strlen(line); i++) {
                char c = line[i];
                length = length * 10 + (c - 48);
            }
        }
    }

    printf("\nseed:%s\nstart:%d\nlength:%d\n", seed, start, length);

    char full_pw[start + length]; // the full password is at most start + length - 1 + '\0'
    
    //create_string(full_pw, seed, start + length);

    // print the password
    printf("PART 1: PRINTING THE PASSWORD:\n");
    for (int i = start - 1; i < start + length; i++) {
        //printf("%c", full_pw[i]);
    }
    printf("\n");



    // part 2

    start += 100000000000000;

    char part2_full_pw[start + length]; 
    create_string(part2_full_pw, seed, start + length);

    // print the password
    printf("PART 1: PRINTING THE PASSWORD:\n");
    for (int i = start - 1; i < start + length; i++) {
        printf("%c", full_pw[i]);
    }
    printf("\n");


    fclose(fp);

    free(seed);
    if (line)
        free(line);

    return 0;
}
