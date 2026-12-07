#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../day_interface.h"
#include "../lib/solid_vector.c"

typedef struct {
    int count;
    int val;
} ValCount;

char* p1(char** data, int rows){
    size_t max_val = 1;
    for(int i = 0; i < strlen(data[0]); i++){
        max_val *= 10;
    }

    int counts[max_val];
    memset(&counts, 0, sizeof(int) * max_val);

    for(size_t i = 0; i < rows; i++){
        counts[atoi(data[i])]++;
    }

    Vector maxes;
    vector_init(&maxes, sizeof(ValCount));
    for(size_t i = 0; i < max_val; i++){
        for(int j = 0; j < 3; j++){
            if (maxes.size <= j ||
                ((ValCount*)vector_get(&maxes, j))->count <= counts[i]){
                    ValCount val = {
                        .val = i,
                        .count = counts[i],
                    };
                    vector_insert(&maxes, &val, j);
                    if (maxes.size > 3){
                        free(vector_pop(&maxes));
                    }
                    break;
                }
        }
    }


    long count = 1;
    for (int i = 0; i < 3; i++){
        count *= ((ValCount*)vector_get(&maxes, i))->val;
    }

    vector_kill(&maxes);
    char* val = malloc(50);
    sprintf(val, "%ld", count);
    return val;
}

char* p2(char** data, int rows){
    size_t max_val = 1;
    for(int i = 0; i < strlen(data[0]); i++){
        max_val *= 10;
    }

    int counts[max_val];
    memset(&counts, 0, sizeof(int) * max_val);

    for(size_t i = 0; i < rows; i++){
        counts[atoi(data[i])]++;
    }

    Vector mins;
    vector_init(&mins, sizeof(ValCount));
    for(size_t i = 0; i < max_val; i++){
        for(int j = 0; j < 3; j++){
            if ((mins.size <= j ||
                ((ValCount*)vector_get(&mins, j))->count >= counts[i]) &&
                    counts[i] > 0){
                    ValCount val = {
                        .val = i,
                        .count = counts[i],
                    };
                    vector_insert(&mins, &val, j);
                    if (mins.size > 3){
                        free(vector_pop(&mins));
                    }
                    break;
                }
        }
    }


    long count = 1;
    for (int i = 0; i < 3; i++){
        count *= ((ValCount*)vector_get(&mins, i))->val;
    }

    vector_kill(&mins);
    char* val = malloc(50);
    sprintf(val, "%ld", count);
    return val;
}

char* day(){
    return "1";
}