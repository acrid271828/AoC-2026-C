#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../day_interface.h"


char* p1(char** data, int rows){
    long instructions = 0;
    for(size_t r = 0; r < rows; r++){
        char* code = data[r];
        int len = strlen(code);
        for(int l = 1; l <= len; l++){
            int invalidPattern = 0;
            for(int i = 0; i < l && !invalidPattern; i++){
                char color = '\0';
                for(int idx = i; idx < len && !invalidPattern; idx += l){
                    if (code[idx] != '?'){
                        if (color == '\0'){
                            color = code[idx];
                        } else {
                            if (color != code[idx]){
                                invalidPattern = 1;
                            }
                        }
                    }
                }
            }
            if (!invalidPattern){
                instructions += l;
                break;
            }
        }
    }

    char* val = malloc(50);
    sprintf(val, "%ld", instructions);
    return val;
}

char* p2(char** data, int rows){
    size_t total_size = 0;
    for(int i = 0; i < rows; i++){
        total_size += strlen(data[i]);
    }
    char code[total_size];
    int pos = 0;
    for(int i = 0; i < rows; i++){
        int n = strcspn(data[i], "\n");
        strncpy(code + pos, data[i], n);
        pos += n;
    }

    long instructions = 0;
    for(int l = 1; l <= total_size; l++){
        int invalidPattern = 0;
        for(int i = 0; i < l && !invalidPattern; i++){
            char color = '\0';
            for(int idx = i; idx < total_size && !invalidPattern; idx += l){
                if (code[idx] != '?'){
                    if (color == '\0'){
                        color = code[idx];
                    } else {
                        if (color != code[idx]){
                            invalidPattern = 1;
                        }
                    }
                }
            }
        }
        if (!invalidPattern){
            instructions = l;
            break;
        }
    }

    char* val = malloc(50);
    sprintf(val, "%ld", instructions);
    return val;
}

char* day(){
    return "4";
}