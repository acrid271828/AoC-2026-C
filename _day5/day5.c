#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../day_interface.h"
#include "../lib/int_hashset.c"
#define MAX_DISPLAY 9999

typedef enum {
    TYPE,
    MULT,
    DIV,
    MAP,
    OCT,
    BKSP
} ButtonType;

typedef struct {
    ButtonType type;
    int val1;
    int val2;
} Button;

int map(int val, char a, char b){
    char buffer[64];
    sprintf(buffer, "%d", val);
    for(int i = 0; buffer[i] != '\0'; i++){
        if (buffer[i] == a){
            buffer[i] = b;
        }
    }
    return atoi(buffer);
}

int oct(int val){
    char buffer[64];
    sprintf(buffer, "%o", val);
    return atoi(buffer);
}

int apply(int val, Button button){
    switch(button.type){
        case TYPE:
            return val * 10 + button.val1;
        case MULT:
            return val * button.val1;
        case DIV:
            return val / button.val1;
        case MAP:
            return map(val, '0' + button.val1, '0' + button.val2);
        case OCT:
            return oct(val);
        case BKSP:
            return val / 10;
        default:
            printf("unhandled button\n");
            return 0;
    }
}

void push_buttons(HashSet* results, Button* buttons, int buttons_len, int val, int recursions){
    hashset_add(results, val);
    if (recursions > 0){
        for(int i = 0; i < buttons_len; i++){
            push_buttons(results, buttons, buttons_len, apply(val, buttons[i]), recursions - 1);
        }
    }
}

char* p1(char** data, int rows){
    char buffer[128];
    strcpy(buffer, data[0]);
    const int max_presses = 3;
    Button buttons[10];
    int buttons_len = 0;
    char* token = strtok(buffer, "]");
    while(token != NULL){
        Button button = {
            .val1 = 0,
            .val2 = 0,
        };
        int offset = strcspn(token, "[") + 1;
        switch(token[offset]){
            case '*':
                button.type = MULT;
                button.val1 = token[offset + 1] - '0';
                break;
            case '/':
                button.type = DIV;
                button.val1 = token[offset + 1] - '0';
                break;
            case 'o':
                button.type = OCT;
                break;
            case 'b':
                button.type = BKSP;
                break;
            default:
                button.val1 = token[offset] - '0';
                if (strlen(token) > offset + 1){
                    button.type = MAP;
                    button.val2 = token[offset + 3] - '0';
                } else {
                    button.type = TYPE;
                }
        }

        buttons[buttons_len++] = button;

        token = strtok(NULL, "]");
    }
    HashSet *set = hashset_create(INITIAL_CAPACITY);

    push_buttons(set, buttons, buttons_len, 0, max_presses);   

    char* val = malloc(50);
    sprintf(val, "%ld", hashset_sum(set));
    hashset_free(set);
    return val;
}

void push_all_buttons(HashSet* results, Button* buttons, int buttons_len, int val){
    if (hashset_contains(results, val)){
        return;
    }
    hashset_add(results, val);
    for(int i = 0; i < buttons_len; i++){
        int result = apply(val, buttons[i]);
        if (result <= MAX_DISPLAY){
            push_all_buttons(results, buttons, buttons_len, result);
        }
    }
}

char* p2(char** data, int rows){
    char buffer[128];
    strcpy(buffer, data[0]);
    Button buttons[10];
    int buttons_len = 0;
    char* token = strtok(buffer, "]");
    while(token != NULL){
        Button button = {
            .val1 = 0,
            .val2 = 0,
        };
        int offset = strcspn(token, "[") + 1;
        switch(token[offset]){
            case '*':
                button.type = MULT;
                button.val1 = token[offset + 1] - '0';
                break;
            case '/':
                button.type = DIV;
                button.val1 = token[offset + 1] - '0';
                break;
            case 'o':
                button.type = OCT;
                break;
            case 'b':
                button.type = BKSP;
                break;
            default:
                button.val1 = token[offset] - '0';
                if (strlen(token) > offset + 1){
                    button.type = MAP;
                    button.val2 = token[offset + 3] - '0';
                } else {
                    button.type = TYPE;
                }
        }

        buttons[buttons_len++] = button;

        token = strtok(NULL, "]");
    }
    HashSet *set = hashset_create(INITIAL_CAPACITY);

    push_all_buttons(set, buttons, buttons_len, 0);   

    char* val = malloc(50);
    sprintf(val, "%ld", hashset_sum(set));
    hashset_free(set);
    return val;
}

char* day(){
    return "5";
}