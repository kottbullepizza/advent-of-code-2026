#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>   // for size_t

typedef enum {
    APP,  // [A]
    MUL,  // [*A]
    DIV,  // [/A]
    RPC,  // [A->B]
    OCT,  // [oct]
    BKSP, // [bksp]
} Button;

typedef struct {
    Button button;
    union {
        struct {
            int a;
        } expression;

        struct {
            int a;
            int b;
        } replace;
    };
} button_t;

typedef struct {
    button_t *buttons;
    size_t length;     // slots in use
    size_t capacity;   // slots allocated
} dynamic_btn_array_t;

typedef struct {
    int *numbers;
    size_t length;     // slots in use
    size_t capacity;   // slots allocated
} dynamic_array_t;

void     dba_append(dynamic_btn_array_t *arr, button_t item);
button_t dba_pop(dynamic_btn_array_t *arr);
void     dba_free(dynamic_btn_array_t *arr);

void     da_append(dynamic_array_t *arr, int number);
int      da_pop(dynamic_array_t *arr);
bool     da_contains(dynamic_array_t *arr, int item);
int      da_sum(dynamic_array_t *arr);
void     da_free(dynamic_array_t *arr);

#endif
