#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../day_interface.h"

char* p1(char** data, int rows){
    const char* sequence = "roygbv";
    const int seq_len = strlen(sequence);

    long moves = 0;
    int pos = 0;
    char* instructions = data[0];
    for(size_t i = 0; instructions[i] != '\0'; i++){
        char buffer[2] = {instructions[i], '\0'};
        int target = strcspn(sequence, buffer);
        if (target <= pos){
            pos -= seq_len;
        }
        moves += target - pos;
        pos = target;
    }  

    char* val = malloc(50);
    sprintf(val, "%ld", moves);
    return val;
}

char* p2(char** data, int rows){
    const char* sequence = "roygbv";
    const int seq_len = strlen(sequence);

    int pos = 0;
    long moves = 0;
    int counts[seq_len];
    memset(counts, 0, seq_len * sizeof(int));
    char* instructions = data[0];
    size_t size = 0;
    for(; instructions[size] != '\0'; size++){
        char buffer[2] = {instructions[size], '\0'};
        counts[strcspn(sequence, buffer)]++;
    }
    for(; size > 0; size--){
        int i = pos;
        while(1){
            if (counts[i]){
                counts[i]--;
                if (pos >= i){
                    pos -= seq_len;
                }
                moves += i - pos;
                pos = i;
                break;
            }
            i = i == 0 ? seq_len - 1 : i - 1;
        }
        
    }

    char* val = malloc(50);
    sprintf(val, "%ld", moves);
    return val;
}

char* day(){
    return "2";
}