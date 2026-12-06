#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynamic_array.h"

// This one took a lot of time for me, almost 6 hours in total: 5 for part 1, 45 minutes for part 2. Not that the task itself was particularly difficult,
// but rather that writing the data structures, helper-functions, loops etc. just took a lot of time
// Once part 1 was solved it took very little time to solve part 2

bool iswhitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

button_t parse_btn(char *button) {
    size_t btn_len = strlen(button);
    char copy[btn_len + 1];
    strncpy(copy, button, btn_len + 1);
    copy[btn_len] = '\0';


    // remove leading whitespace
    char *p = copy;
    while (iswhitespace(*p)) {
        p++;
    }

    // remove trailing whitespace
    size_t n = strlen(p);
    while (n > 0 && iswhitespace((unsigned char)p[n - 1])) {
        n--;
    }
    p[n] = '\0';
    
    Button btn = APP;

    for (int i = 1; i < (int)strlen(p) - 1; i++) { // iterate over the characters between '[' and ']'
        char c = p[i];
        if (c == '*' || c == '/') {
            btn = c == '*' ? MUL : DIV;
            
            int a = 0;
            for (int j = strlen(p) - 1; j > i; j--) {
                char c = p[j];
                if('0' <= c && c <= '9') { // is c an integer (not strictly necessary
                    a = a * 10 + (c - 48);
                }
            }

            return (button_t){
                .button = btn,
                .expression = {
                    .a = a,
                },
            };
        } else if (c == '-') {
            btn = RPC;

            int a = 0;
            for (int j = i - 1; j > 0; j--) {
                char c = p[j];
                if('0' <= c && c <= '9') { // is c an integer (not strictly necessary to check)
                    a = a * 10 + (c - 48);
                }
            }
            int b = 0;
            for (int j = strlen(p) - 1; j > i + 1; j--) {
                char c = p[j];
                if('0' <= c && c <= '9') { // is c an integer (not strictly necessary to check)
                    b = b * 10 + (c - 48);
                }
            }

            return (button_t){
                .button = btn,
                .replace = {
                    .a = a,
                    .b = b,
                }
            };
        } else if (c == 'o') {
            btn = OCT;
            return (button_t){
                .button = btn,
            };
        } else if (c == 'b') {
            btn = BKSP;
            return (button_t){
                .button = btn,
            };
        }
    }
    
    // the button must be an APP ([A])
    int a = 0;
    for (int j = strlen(p) - 1; j > 0; j--) {
        char c = p[j];
        if('0' <= c && c <= '9') { // is c an integer (not strictly necessary to check)
            a = a * 10 + (c - 48);
        }
    }

    return (button_t){
        .button = btn,
        .expression = {
            .a = a,
        },
    };
}

// a helper to execute a click of a button, returning the new value displayed
int click_btn(int display, button_t btn) {
    Button b = btn.button;

    if (b == APP) {
        return display * 10 + btn.expression.a;
    } else if (b == MUL) {
        return display * btn.expression.a;
    } else if (b == DIV) {
        return display / btn.expression.a;
    } else if (b == BKSP) {
        return display / 10;
    } else if (b == RPC) {
        int new_display = display;
        int digits = 1;

        while (new_display >= 10) {
            new_display /= 10;
            digits++;
        }

        new_display = display;
        int digit = 1;
        for (int exp = 0; exp < digits; exp++) {
            if ((new_display / digit) % 10 == btn.replace.a) {
                new_display -= (btn.replace.a * digit);
                new_display += (btn.replace.b * digit);
            }
            digit *= 10;
        }

        return new_display;
    } else if (b == OCT) {
        int new_display = 0;
        int place = 1;
        int value = display;

        while (value > 0) {
            new_display += (value % 8) * place;   // next octal digit, in the next decimal place
            place  *= 10;
            value  /= 8;
        }

        return new_display;
    }
    return -1;
}

int main(void)
{   
    dynamic_btn_array_t buttons = {0};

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

        printf("Retrieved line of length %zu:\n", read);
        printf("%s\n", line);
    
        int line_len = strlen(line);
        char buffer[line_len + 1];
        memset(buffer, ' ', line_len);
        buffer[line_len] = '\0';

        for (int i = 0; i < line_len + 1; i++) {
            char c = line[i];
            buffer[i] = c;

            if(c == ' ' || c == '\0') {
                // printf("Current buffer: %s\n", buffer);
                dba_append(&buttons, parse_btn(buffer));
                memset(buffer, ' ', line_len);
                buffer[line_len] = '\0';
            }
        }

        printf("Buttons contains %d items.\n", (int)buttons.length);

        dynamic_array_t nums = {0};
        dynamic_array_t vals_to_try = {0};
        da_append(&vals_to_try, 0);

        int display = 0;
        button_t *btns = buttons.buttons;

        
        for (int fst = 0; fst < (int)buttons.length; fst++) {
            
            int cp_a = click_btn(display, btns[fst]);
            if (!da_contains(&nums, cp_a)) {
                da_append(&nums, cp_a);
                //printf("Found unfound value: %d\n", cp_a);
            }

            for (int snd = 0; snd < (int)buttons.length; snd++) {

                int cp_b = click_btn(cp_a, btns[snd]);
                if (!da_contains(&nums, cp_b)) {
                    da_append(&nums, cp_b);
                    //printf("Found unfound value: %d\n", cp_b);
                }

                for (int trd = 0; trd < (int)buttons.length; trd++) {
                    
                    int cp_c = click_btn(cp_b, btns[trd]);
                    //printf("Value: %d\n", cp_c);
                    if (!da_contains(&nums, cp_c)) {
                        da_append(&nums, cp_c);
                        //printf("Found unfound value: %d\n", cp_c);
                    }
                }
            }
        }

        printf("Number of unique numbers by pressing up to 3 buttons found: %d\n", (int)nums.length);
        printf("Part 1: The sum of all unique numbers reachable by pressing up to 3 buttons: %d\n", da_sum(&nums));
        nums.length = 0;

        while (vals_to_try.length > 0) {
            int val = da_pop(&vals_to_try);
            
            for (int i = 0; i < (int)buttons.length; i++) {
                int w = click_btn(val, btns[i]);
                if (w < 10000 && !da_contains(&nums, w)) {
                    da_append(&nums, w);
                    //printf("Found unfound value: %d\n", w);
                    da_append(&vals_to_try, w);
                }
            }
        }

        printf("Number of unique numbers by reachable in any number of button presses: %d\n", (int)nums.length);
        printf("Part 2: The sum of every number reachable in any number of button presses: %d\n", da_sum(&nums));

        nums.length = 0;
        buttons.length = 0; // reset buttons
        da_free(&nums);
        da_free(&vals_to_try);
    }
    
    dba_free(&buttons);
    fclose(fp);
    if (line)
        free(line);

    return 0;
}
