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

    free(full_ins);

    return are_equal;
}

// recursive helper for creating all candidates, and testing each for production of barcode
bool fill_and_test(char *candidate, char *barcode, int pos, int len) {
    if (pos == len) {
        candidate[len] = '\0';
        return ins_produces_bar(candidate, barcode);
    }

    if (barcode[pos] != '?') { // non wild-card
        candidate[pos] = barcode[pos];
        return fill_and_test(candidate, barcode, pos + 1, len);
    }

    for (int c = 0; c < strlen(BARCODE_COLORS); c++) {
        candidate[pos] = BARCODE_COLORS[c];
        if (fill_and_test(candidate, barcode, pos + 1, len)) {
            return true;
        }
    }

    return false;
}

// a helper to determine the minimum amount of instructions for a given barcode
int min_ins(char *barcode) {
    int bar_len = strlen(barcode);
    char *candidate = malloc(bar_len + 1);

    for (int l = 1; l <= bar_len; l++) { // iterate over all lengths
        if (fill_and_test(candidate, barcode, 0, l)) {
            printf("Barcode %s requires %d instructions, using: %s\n", barcode, l, candidate);
            free(candidate);
            return l;
        }
    }

    free(candidate);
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
    printf("Total chars for entire file (except 'newline and endline chars'): %d\n", total_chars);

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
