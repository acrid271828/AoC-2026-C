#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../day_interface.h"


char* p1(char** data, int rows){
    const size_t cols = strlen(data[0]);
    long sqaures = 0;
    for(size_t r = 0; r < rows; r++){
        for(size_t c = 0; c < cols - 1; c++){
            if (data[r][c] == '#'){
                for(int i = 1; i + c < cols && i + r < rows; i++){
                    sqaures += data[r][c] == '#' &&
                                data[r+i][c] == '#' &&
                                data[r][c+i] == '#' &&
                                data[r+i][c+i] == '#';
                }
            }
        }
    }


    char* val = malloc(50);
    sprintf(val, "%ld", sqaures);
    return val;
}

char* p2(char** data, int rows){
    const size_t cols = strlen(data[0]);
    long sqaures = 0;
    for(int r = 0; r < rows - 1; r++){
        for(int c = 0; c < cols - 1; c++){
            if (data[r][c] == '#'){
                for(int xi = 1; (xi + c) < cols && (xi + r) < rows; xi++){
                    for(int yi = 0; (r - yi) >= 0 && (c + xi + yi) < cols; yi++){
                        sqaures += data[r+xi][c+yi] == '#' &&
                                    data[r-yi][c+xi] == '#' &&
                                    data[r+xi-yi][c+xi+yi] == '#';
                    }
                }
            }
        }
    }

    char* val = malloc(50);
    sprintf(val, "%ld", sqaures);
    return val;
}

char* day(){
    return "3";
}