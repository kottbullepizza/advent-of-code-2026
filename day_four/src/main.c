#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BARCODE_COLORS "roygbv"

// After two rewrites, the algorithm is finally efficient enough to solve part 2.
// First: The first solution was very simple, but slow: testing every possible series of colors from length = 1 to length = barcode_length
// Second: The second solution was a significant improvement, taking length = 1 to length = barcode_length of characters from the barcode itself,
// but still too inefficient to complete part 2
// Third (current): It divides the barcode into length = 1 to length = barcode_length long substring (partitions),
// and then compares each char of the partitions against each other, then simply returns the length of the partition
// when it finds a valid partition length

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

bool fill_and_test(char *candidate, char *barcode, int len) {
    int bar_len = strlen(barcode);
    int total_parts = bar_len / len + (bar_len % len != 0); // ceil division, to determine the number of partitions
    
    memset(candidate, '?', len); // sets the first len chars in candidate to '?';
    candidate[len] = '\0';

    for (int col = 0; col < len; col++) { // iterate over every column
        candidate[col] = barcode[col];

        for (int part = 0; part < total_parts - 1; part++) { // iterate over every partition, except last one
            if (((part + 1) * len + col) >= bar_len) {
                break;
            }
            
            char fst = barcode[part * len + col]; // row = part * l
            char snd = barcode[(part + 1) * len + col];
            char cur = candidate[col];
            
            if (cur != '?') { // a color for this column has been set, and only needs double-checking
                if (fst != '?' && snd != '?' && (cur != fst || fst != snd)) { // both fst andsnd are colors
                    return false;
                } else if (fst == snd) { // both are wildcards ('?')
                    continue;
                } else if (fst == '?' && snd != cur) { // snd color is not equal to cur color
                    return false;
                } else if (snd == '?' && fst != cur) { // fst color is not equal to cur color
                    return false;
                }
            } else { // cur is a wildcard ('?')
                if (fst == snd) { // both are wildcards or the same color
                    candidate[col] = fst;
                } else if (fst == '?') {
                    candidate[col] = snd;
                } else if (snd == '?') {
                    candidate[col] = fst;
                } else { // both fst and snd are colors, but different
                    return false; // impossible solution for partition
                }
            }
        }
    }

    candidate[len] = '\0';
    if (ins_produces_bar(candidate, barcode)) {
        // printf("The result for the candidate above was: ins_produces_bar(%s, %s): %d\n", candidate, barcode, ins_produces_bar(candidate, barcode));
        return true;
    }
    return false;
}

// a helper for determining minimum amount of instructions to produce a given barcode
// using partitioning
int min_ins(char *barcode) {
    int bar_len = strlen(barcode);
    char *candidate = malloc(bar_len + 1);
    int ins = -1;

    for (int len = 1; len <= bar_len; len++) { // iterate over every length of partition
        if (fill_and_test(candidate, barcode, len)) {
            ins = len;
            break;
        }
    }
    free(candidate);
    return ins;
}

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

        //printf("Retrieved line of length %zu:", read);
        //printf("%s\n", line);

        total_chars += strlen(line);

        int m_ins = min_ins(line);
        if (m_ins > 0) {
            total_ins += m_ins;
        } else {
            printf("UH OH, DIDN'T FIND MIN_INSTRUCTIONS\n");
        }
    }

    printf("Part 1: Total required instructions: %d\n", total_ins);
    printf("Total instructions in file (except 'newline and endline chars'): %d\n", total_chars);

    rewind(fp);
    char long_bar[total_chars + 1];
    
    int index = 0;
    while ((read = getline(&line, &len, fp)) != -1) {
        line[strcspn(line, "\n")] = '\0'; // strips '\n'

        for (int i = 0; i < (int)strlen(line); i++) {
            long_bar[index] = line[i];
            index++;
        }
    }
    long_bar[index] = '\0';

    int m_long_ins = min_ins(long_bar);
    if (m_long_ins <= 0) {
        printf("UH OH, DIDN'T FIND MIN_INSTRUCTIONS FOR THE LONG BARCODE\n");
    }

    printf("Part 2: Min instructions for long barcode: %d\n", m_long_ins);

    fclose(fp);
    if (line)
        free(line);

    return 0;
}
