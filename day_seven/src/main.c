#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#define NAME_LEN 16
#define MAX_INS 900

typedef enum {
    COORD,
    FROM,
    BTWN,
} Instruction;

typedef struct {
    int x;
    int y;
} coord_t;

typedef struct {
    Instruction ins_type;
    union {
        struct { char a[NAME_LEN]; coord_t coord; } coord;
        struct { char a[NAME_LEN]; coord_t coord; char b[NAME_LEN]; } from;
        struct { char a[NAME_LEN]; char b[NAME_LEN]; char c[NAME_LEN]; } btwn;
    };
} ins_t;

// Copies characters from src into dest until a space or the end of src.
// dest has room for size bytes, including the '\0'.
void copy_word(char *dest, size_t size, char *src) {
    size_t i = 0;
    while (src[i] != '\0' && src[i] != ' ' && i < size - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

ins_t parse_ins(char *line) {
    ins_t new_ins = {0};
    int len = strlen(line);
    
    if (strstr(line, " at ")) {
        new_ins.ins_type = COORD;
        
        for (int i = 0; i < len; i++) {
            char c = line[i];
            if (c == ' ') {
                copy_word(new_ins.coord.a, sizeof new_ins.coord.a, line);
                break;
            }
        }

        int past_at = strstr(line, " at ") - line + 4;
        int x = 0;
        int y = 0;
        bool past_comma = false;
        for (int i = past_at; i < len; i++) {
            char c = line[i];
            if (c == ',') {
                past_comma = true;
                continue;
            } else if (!past_comma) { 
                x = x * 10 + (c - 48);
            } else {
                y = y * 10 + (c - 48);
            }
        }

        new_ins.coord.coord.x = x;
        new_ins.coord.coord.y = y;
        
        return new_ins;

    } else if (strstr(line, " from ")) {
        new_ins.ins_type = FROM;
        
         for (int i = 0; i < len; i++) {
            char c = line[i];
            if (c == ' ') {
                copy_word(new_ins.from.a, sizeof new_ins.from.a, line);
                break;
            }
         }
        
        int past_is = strstr(line, " is ") - line + 4;
        int x = 0;
        int y = 0;
        bool past_comma = false;
        bool x_is_negative = false;
        bool y_is_negative = false;
        for (int i = past_is; i < len; i++) {
            char c = line[i];
            if (c == ',') {
                past_comma = true;
                continue;
            } else if (c == ' ') {
                break;
            } else if (!past_comma) {
                if (c == '-') {
                    x_is_negative = true;
                } else if (c == '+') {
                    // nothing to be done
                } else if ('0' <= c && c <= '9') {
                    x = x * 10 + (c - 48);
                }
            } else {
                if (c == '-') {
                    y_is_negative = true;
                } else if (c == '+') {
                    // nothing to be done
                } else if ('0' <= c && c <= '9') {
                    y = y * 10 + (c - 48);
                }
            }
        }
        if (x_is_negative) { x *= -1; }
        if (y_is_negative) { y *= -1; }

        new_ins.from.coord.x = x;
        new_ins.from.coord.y = y;

        copy_word(new_ins.from.b, sizeof new_ins.from.b, strstr(line, " from ") + 6);

        return new_ins;

    } else if (strstr(line, " between ")) {
        new_ins.ins_type = BTWN;

        for (int i = 0; i < len; i++) {
            char c = line[i];
            if (c == ' ') {
                copy_word(new_ins.btwn.a, sizeof new_ins.btwn.a, line);
                break;
            }
        }

        int past_between = strstr(line, " between ") - line + 9;
        for (int i = past_between; i < len; i++) {
            char c = line[i];
            if (c == ' ') {
                copy_word(new_ins.btwn.b, sizeof new_ins.btwn.b, strstr(line, " between ") + 9);
                break;
            }
        }

        copy_word(new_ins.btwn.c, sizeof new_ins.btwn.c, strstr(line, " and ") + 5);

        return new_ins;
    }

    printf("UH OH, THE INSTRUCTION TYPE WASN'T UNDERSTOOD FOR: %s", line);
    return (ins_t){0};
}

int locate(ins_t arr[], size_t len, char *name) {
    printf("Length: %d\n", (int)len);
    for (int pos = 0; pos < (int)len; pos++) {
        ins_t curr = arr[pos];
        if (curr.ins_type == COORD && !strcmp(curr.coord.a, name)) {
            return pos; 
        } else if (curr.ins_type == FROM && !strcmp(curr.from.a, name)) {
            printf("%s is specified at index: %d\n in all_ins", name, pos);
            return pos;
        } else if (curr.ins_type == BTWN && !strcmp(curr.btwn.a, name)) {
            printf("%s is specified at index: %d\n in all_ins", name, pos);
            return pos;
        }
    }
    return -1; // not found
}

coord_t get_coord(ins_t arr[], size_t len, int index) { // a recursive helper to solve the position of a given input
    if (0 > index || index >= (int)len) {
        printf("Get coord was passed an invalid index: %d\n", index);
        exit(EXIT_FAILURE);
    }
    ins_t ins = arr[index];
    if (ins.ins_type == COORD) {
        return (coord_t){
            .x = ins.coord.coord.x,
            .y = ins.coord.coord.y,
        };
    } else if (ins.ins_type == FROM) {
        int index_of_b = locate(arr, len, ins.from.b);
        coord_t new_coord = get_coord(arr, len, index_of_b); // recursively retrieve coord of b
        
        new_coord.x += ins.from.coord.x;
        new_coord.y += ins.from.coord.y;

        return new_coord;
    } else if (ins.ins_type == BTWN) {
        int index_of_b = locate(arr, len, ins.btwn.b);
        int index_of_c = locate(arr, len, ins.btwn.c);
        coord_t coord_b = get_coord(arr, len, index_of_b);
        coord_t coord_c = get_coord(arr, len, index_of_c);

        return (coord_t){
            .x = (coord_b.x + coord_c.x)/2,
            .y = (coord_b.y + coord_c.y)/2,
        };
    }

    printf("Failed to get coord, using index: %d\n", index);
    return (coord_t){
        .x = -1,
        .y = -1,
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

    int length = MAX_INS;
    ins_t all_ins[length];
    int pos = 0;
    while ((read = getline(&line, &len, fp)) != -1) {
        line[strcspn(line, "\n")] = '\0'; // strips '\n'

        // printf("Retrieved line of length %zu:\n", read);
        // printf("%s\n", line);
        
        ins_t curr = parse_ins(line);

        if (curr.ins_type == FROM && !strcmp(curr.from.b, "X")) {
            continue;
        }
        all_ins[pos] = parse_ins(line);
        pos++;
    }

    // find where the SHOVEL is specified
    int shovel_index     = locate(all_ins, pos, "SHOVEL");
    coord_t shovel_coord = get_coord(all_ins, pos, shovel_index);

    printf("Shovel coords are: x: %d y: %d\n", shovel_coord.x, shovel_coord.y);

    // find where the KBH is specified
    int x_index     = locate(all_ins, pos, "KBH");
    coord_t x_coord = get_coord(all_ins, pos, x_index);

    printf("KBH coords are: x: %d y: %d\n", x_coord.x, x_coord.y);

    fclose(fp);
    if (line)
        free(line);

    return 0;
}
