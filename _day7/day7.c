#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../day_interface.h"
#include "../lib/str_hashmap.c"
#include "../lib/solid_vector.c"

void get_location(int* res, StrHashMap* map, const char* name){
    printf("lookin for a %s\n", name);
    const char* instructions = map_get(map, name);
    if (instructions[3] == 'a'){
        // is at...
        const int offset = strlen("is at ");
        res[0] = atoi(instructions + offset);
        const int delim = strcspn(instructions, ",") + 1;
        res[1] = atoi(instructions + delim);
    } else if (instructions[3] == 'b'){
        // is between...
        int loc1[2], loc2[2];
        char buffer[64];
        strcpy(buffer, instructions + strlen("is between "));

        char* token = strtok(buffer, " ");
        strtok(NULL, " ");
        char* token2 = strtok(NULL, " ");

        get_location(loc1, map, token);
        get_location(loc2, map, token2);
        

        res[0] = loc1[0] + loc2[0];
        if (res[0] & 1) printf("integer division loss\n");
        res[0] /= 2;
        res[1] = loc1[1] + loc2[1];
        if (res[1] & 1) printf("integer division loss\n");
        res[1] /= 2;
    } else {
        // is x,y from...
        int off_x = atoi(instructions + strlen("is "));
        int off_y = atoi(instructions + strcspn(instructions, ",") + 1);
        int from[2];
        get_location(from, map, 
            instructions + strcspn(instructions, "f") + strlen("from "));

        res[0] = from[0] + off_x;
        res[1] = from[1] + off_y;
    }
}

char* p1(char** data, int rows){
    StrHashMap* map = map_create();
    for(size_t i = 0; i < rows; i++){
        char buffer[64];
        strcpy(buffer, data[i]);
        char* name = strtok(buffer, " ");
        char* location = strtok(NULL, "\0");

        map_put(map, name, location);
    }

    int loc[2] = {0};
    get_location(loc, map, "SHOVEL");

    map_free(map);
    char* val = malloc(50);
    sprintf(val, "%d,%d", loc[0], loc[1]);
    return val;
}

int bind_alias(StrHashMap* map, const char* name, const char* incoming){
    const char* former = map_get(map, name);
    // is at... takes prio
    if (incoming[3] == 'a'){
        const char* temp = map_get(map, name);
        map_put(map, name, incoming);
        incoming = temp;
    }

    if (former[3] == 'b' && incoming[3] == 'b'){
        char buffer[64];

        strcpy(buffer, former + strlen("is between "));
        char* former_toks[2];
        former_toks[0] = strtok(buffer, " ");
        strtok(NULL, " ");
        former_toks[1] = strtok(NULL, " ");

        strcpy(buffer, incoming + strlen("is between "));
        char* incoming_toks[2];
        incoming_toks[0] = strtok(buffer, " ");
        strtok(NULL, " ");
        incoming_toks[1] = strtok(NULL, " ");

        for(int i = 0; i < 2; i++){
           for(int j = 0; j < 2; j++){
                if (!strcmp(former_toks[i], incoming_toks[j])){
                    int a_i = i ^ 1;
                    int a_j = j ^ 1;
                    if (map_get(map, former_toks[a_i]) == NULL){
                        sprintf(buffer, "is +0,+0 from %s", incoming_toks[a_j]);
                        map_put(map, former_toks[a_i], buffer);
                    } else if (map_get(map, former_toks[a_i]) == NULL){
                        sprintf(buffer, "is +0,+0 from %s", former_toks[a_i]);
                        map_put(map, incoming_toks[a_j], buffer);
                    } else {
                        printf("undefined case:\n%s %s\n%s %s\n", name, former, name, incoming);
                        return -1;
                    }
                }
           }
        }

    } else {
        printf("unimplemented case:\n%s %s\n%s %s\n", name, former, name, incoming);
        return -1;
    }
    return 0;
}

char* p2(char** data, int rows){
    StrHashMap* map = map_create();
    Vector alias_rows;
    vector_init(&alias_rows, sizeof(int));

    for(int i = 0; i < rows; i++){
        char buffer[64];
        strcpy(buffer, data[i]);
        char* name = strtok(buffer, " ");
        char* location = strtok(NULL, "\0");

        if (map_get(map, name) == NULL){
            map_put(map, name, location);
        } else {
            vector_add(&alias_rows, &i);
        }
    }

    while(alias_rows.size > 0){
        for(int i = 0; i < alias_rows.size; i++){
            int val = *(int*)vector_get(&alias_rows, i);
            char buffer[64];
            strcpy(buffer, data[val]);
            char* name = strtok(buffer, " ");
            char* location = strtok(NULL, "\0");

            int failed = bind_alias(map, name, location);

            if (!failed){
                vector_remove(&alias_rows, i);
                i--;
            }
            printf("%d/%d\n", i, alias_rows.size);
        }
        
    }

    int loc[2] = {0};
    get_location(loc, map, "X");

    map_free(map);
    char* val = malloc(50);
    sprintf(val, "%d,%d", loc[0], loc[1]);
    return val;
}

char* day(){
    return "7";
}