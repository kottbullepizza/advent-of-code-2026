#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_BARCODE_LEN 10
#define BARCODE_COLORS "roygbv"


// a helper for the helper, to check whether two barcodes are equal, taking the '?'-wildcard into account
bool ins_equals_bar(char *instructions, char *barcode) {
    size_t bar_len = strlen(barcode);
    if (strlen(instructions) != bar_len) { return false; }

    for(size_t i = 0; i < bar_len; i++) {
        if(instructions[i] != barcode[i] && barcode[i] != '?') {
            return false;
        }
    }

    return true;
}

// a helper to check whether a series of instructions produces the barcode, taking the '?'-wildcard into account
bool ins_produces_bar(char *instructions, char *barcode) {
    int  bar_len   = strlen(barcode);
    int ins_len = strlen(instructions);
    char *full_ins = NULL;

    if (bar_len == 0) { return false; }
    full_ins = malloc(bar_len + 1); // +1 for the trailing '\0'
    
    // repeat pattern until length is fulfilled
    for (int i = 0; i < bar_len; i++) {
        full_ins[i] = instructions[i % ins_len];
    }
    full_ins[bar_len] = '\0';

    bool are_equal = ins_equals_bar(full_ins, barcode);
    if(strcmp(instructions, "rgb") == 0) {
        printf("Instruction: %s Barcode: %s\n", instructions, barcode);
    }

    free(full_ins);

    return are_equal;
}

// a helper to determine the minimum amount of instructions for a gives barcode
int min_ins(char *barcode) {
    int base = strlen(BARCODE_COLORS);
    char candidate[MAX_BARCODE_LEN + 1];

    long long iterations = 1;
    for (int l = 1; l <= MAX_BARCODE_LEN; l++) { // iterate over all lengths
        iterations *= base;
        for (long long n = 0; n < iterations; n++) { // iterate over all strings for that length
            long long m = n;
            for (int pos = 0; pos < l; pos++) { // iterate over all the positions, to insert colors
                candidate[pos] = BARCODE_COLORS[m % base];
                m /= base;
            }
            candidate[l] = '\0';
            // if (strlen(candidate) < 4) printf("Current candidate: %s\n", candidate);
            if(ins_produces_bar(candidate, barcode)) {
                printf("Barcode %s requires %d instructions, using: %s\n", barcode, l, candidate);
                return l;
            }
        }
    }
    return -1;
}

// a loop, trying every combination of colors, starting with 0 chars, then 1, then 2...

int main(void)
{
    int total_ins = 0;
    int total_chars = 0;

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

        printf("Retrieved line of length %zu:", read);
        printf("%s\n", line);

        total_chars += strlen(line);

        int m_ins = min_ins(line);
        if (m_ins > 0) {
            total_ins += m_ins;
        } else {
            printf("UH OH, DIDN'T FIND MIN_INSTRUCTIONS\n");
        }
    }

    printf("Total required instructions: %d\n", total_ins);
    printf("Total chars for entire file (except 'newline and endline chars'): %d", total_chars);

    rewind(fp);
    char looong_ins[total_chars + 1];
    
    int index = 0;
    while ((read = getline(&line, &len, fp)) != -1) {
        line[strcspn(line, "\n")] = '\0'; // strips '\n'

        for (int i = 0; i < strlen(line); i++) {
            looong_ins[index] = line[i];
            index++;
        }
    }
    looong_ins[index] = '\0';

    int m_long_ins = min_ins(looong_ins);
    if (m_long_ins <= 0) {
        printf("UH OH, DIDN'T FIND MIN_INSTRUCTIONS FOR THE LOOONG INSTRUCTIONS\n");
    }

    printf("Min instructions for looong instructions: %d\n", m_long_ins);

    fclose(fp);
    if (line)
        free(line);

    return 0;
}
