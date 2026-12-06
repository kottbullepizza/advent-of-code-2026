#include <stdio.h>
#include <stdlib.h>
#include "dynamic_array.h"

/* dynamic_btn_array_t helpers */

// Adds item to the end, growing the buffer when it's full.
void dba_append(dynamic_btn_array_t *arr, button_t item) {
    if (arr->length == arr->capacity) {
        size_t new_capacity = arr->capacity ? arr->capacity * 2 : 8;
        button_t *tmp = realloc(arr->buttons, new_capacity * sizeof *arr->buttons);
        if (tmp == NULL) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
        arr->buttons  = tmp;
        arr->capacity = new_capacity;
    }

    arr->buttons[arr->length] = item;
    arr->length++;
}

// Removes the last item and returns it. Exits if the array is empty.
button_t dba_pop(dynamic_btn_array_t *arr) {
    if (arr->length == 0) {
        fprintf(stderr, "da_pop: array is empty\n");
        exit(EXIT_FAILURE);
    }

    arr->length--;
    return arr->buttons[arr->length];
}

// Frees the buffer and resets the array to empty.
void dba_free(dynamic_btn_array_t *arr) {
    free(arr->buttons);
    arr->buttons  = NULL;
    arr->length   = 0;
    arr->capacity = 0;
}



/* dynamic_array_t helpers */

// Adds item to the end, growing the buffer when it's full.
void da_append(dynamic_array_t *arr, int item) {
    if (arr->length == arr->capacity) {
        size_t new_capacity = arr->capacity ? arr->capacity * 2 : 8;
        int *tmp = realloc(arr->numbers, new_capacity * sizeof *arr->numbers);
        
        if (tmp == NULL) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
        arr->numbers  = tmp;
        arr->capacity = new_capacity;
    }

    arr->numbers[arr->length] = item;
    arr->length++;
}

// Removes the last item and returns it. Exits if the array is empty.
int da_pop(dynamic_array_t *arr) {
    if (arr->length == 0) {
        fprintf(stderr, "da_pop: array is empty\n");
        exit(EXIT_FAILURE);
    }

    arr->length--;
    return arr->numbers[arr->length];
}

// Checks whether the array contains a given item
bool da_contains(dynamic_array_t *arr, int item) {
    for (int i = 0; i < (int)arr->length; i++) {
        if (arr->numbers[i] == item) {
            return true;
        }
    }
    return false;
}

// Sums the values in the array and returns it
int da_sum(dynamic_array_t *arr) {
    int sum = 0;
    for (int i = 0; i < (int)arr->length; i++) {
        sum += arr->numbers[i];
    }
    return sum;
}

// Frees the buffer and resets the array to empty.
void da_free(dynamic_array_t *arr) {
    free(arr->numbers);
    arr->numbers  = NULL;
    arr->length   = 0;
    arr->capacity = 0;
}
