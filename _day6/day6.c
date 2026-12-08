#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../day_interface.h"
#include "../lib/solid_vector.c"
#define MAX_LIGHT 2028
#define CORNER 2
#define EDGE 3

typedef struct {
    int val;
    int links_size;
    int links[4];
} Light;

typedef struct {
    int location;
    int steps_left;
} Walker;

void bind(Light* lights, int l1, int l2){
    if (lights[l1].links_size == 4){
        printf("False assumption. %d has >4 connections\n", l1);
        exit(1);
    }
    if (lights[l2].links_size == 4){
        printf("False assumption. %d has >4 connections\n", l2);
        exit(1);
    }
    if (l1 >= MAX_LIGHT || l2 >= MAX_LIGHT){
        printf("too big\n");
        exit(1);
    }
    lights[l1].links[lights[l1].links_size++] = l2;
    lights[l2].links[lights[l2].links_size++] = l1;
}

void edge_walk(int* length, Light* lights, int current, int previous){
    *length += 1;
    Light this = lights[current];
    for(int i = 0; i < this.links_size; i++){
        int dest = this.links[i];
        if (dest == previous) continue;

        if (lights[dest].links_size == EDGE){
            edge_walk(length, lights, dest, current);
        }
    }
}

char* p1(char** data, int rows){
    Light lights[MAX_LIGHT] = {0};
    int max_light = 0;
    for(size_t i = 0; i < rows; i++){
        char buffer[32];
        strcpy(buffer, data[i]);
        int l1 = atoi(buffer);
        char* token = buffer + strcspn(buffer, "-") + 1;
        int l2 = atoi(token);
        bind(lights, l1, l2);
        if (l1 == 2002 || l2 == 2002) printf("2002 @ %ld\n", i);
        if (l1 > max_light) max_light = l1;
        if (l2 > max_light) max_light = l2;

        token = strtok(buffer, ","); // throwaway first val (already bound)
        while((token = strtok(NULL, ",")) != NULL){
            l2 = atoi(token);
            bind(lights, l1, l2);
            if (l2 > max_light) max_light = l2;
            if (l2 == 2002) printf("2002 @ %ld\n", i);
        }
    }

    char enabled_lights[MAX_LIGHT] = {0};
    int num_edges1 = 0;
    int num_edges2 = 0;
    Vector tmp;
    vector_init(&tmp, sizeof(Walker));
    Vector* next_moves = &tmp;
    for(int i = 0; i <= max_light; i++){
        if (lights[i].links_size > CORNER){
            enabled_lights[i] = 1;
        }
        if (lights[i].links_size == CORNER){
            Walker walk = {
                .location = i,
                .steps_left = -1,
            };
            vector_add(next_moves, &walk);

            // first corner found walks the edge
            if (num_edges1 == 0){
                edge_walk(&num_edges1, lights, lights[i].links[0], i);
                edge_walk(&num_edges2, lights, lights[i].links[1], i);
            }
        }
    }

    /* 
    if edge length excludes corners, center is edge1/2 + edge2/2 + 2 steps from any corner,
    so disqualify all nodes within edge1/2 + edge2/2 + 1
    */

    const int moves = num_edges1/2 + num_edges2/2 + 1;
    while(next_moves->size > 0){
        Walker* tmp = (Walker*)vector_pop(next_moves);
        Walker walk = *tmp;
        free(tmp);

        if (walk.steps_left == -1) walk.steps_left = moves;
        if (walk.steps_left == 0) continue;

        for(int i = 0; i < lights[walk.location].links_size; i++){
            int dest = lights[walk.location].links[i];
            if (enabled_lights[dest]){
                enabled_lights[dest] = 0;
                Walker next = {
                    .location = dest,
                    .steps_left = walk.steps_left - 1,
                };
                vector_insert(next_moves, &next, 0);
            }
        }
    }

    long center = -1;
    for(int i = 0; i < MAX_LIGHT; i++){
        if (enabled_lights[i]){
            center = i;
            break;
        }
    }

    char* val = malloc(50);
    sprintf(val, "%ld", center);
    return val;
}

void callout(int beta, int alpha, int val){
    if ((val >= 1 && val <= 3) || val == 2026){
        printf("%d is at (%d,%d)\n", val, beta, alpha);
    }
}


void alpha_walk(int (*grid)[41][41], Light* lights, int light, int idx){

    Light this = lights[light];
    (*grid)[0][idx] = light;
    callout(0, idx,   light);
    if (light == 2026) printf("26 on top\n");
    int calls = 0;
    for(int i = 0; i < this.links_size; i++){
        int dest = this.links[i];
        
        if (dest == (*grid)[0][idx - 1]) continue;

        if (lights[dest].links_size == EDGE){
            alpha_walk(grid, lights, dest, idx + 1);
        } else if (lights[dest].links_size == CORNER){
            (*grid)[0][idx + 1] = dest;
            callout(0, idx + 1,   dest);
        }
    }
}

void beta_walk(int (*grid)[41][41], Light* lights, int grid_len, int row){
    if (row + 1 >= grid_len) return;


    for(int i = 0; i < grid_len; i++){
        Light this = lights[(*grid)[row][i]];
        for(int j = 0; j < this.links_size; j++){
            int dest = this.links[j];
            if (row > 0 && (*grid)[row - 1][i] == dest) continue;
            if (i > 0 && (*grid)[row][i - 1] == dest) continue;
            if (i < grid_len - 1 && (*grid)[row][i + 1] == dest) continue;

            (*grid)[row + 1][i] = dest;     
            callout(row + 1, i,   dest);
        }
    }
    
    beta_walk(grid, lights, grid_len, row + 1);
}

char* p2(char** data, int rows){
    Light lights[MAX_LIGHT] = {0};
    int grid[41][41] = {0};
    int max_light = 0;
    for(size_t i = 0; i < rows; i++){
        char buffer[32];
        strcpy(buffer, data[i]);
        int l1 = atoi(buffer);
        char* token = buffer + strcspn(buffer, "-") + 1;
        int l2 = atoi(token);
        bind(lights, l1, l2);
        if (l1 == 2002 || l2 == 2002) printf("2002 @ %ld\n", i);
        if (l1 > max_light) max_light = l1;
        if (l2 > max_light) max_light = l2;

        token = strtok(buffer, ","); // throwaway first val (already bound)
        while((token = strtok(NULL, ",")) != NULL){
            l2 = atoi(token);
            bind(lights, l1, l2);
            if (l2 > max_light) max_light = l2;
            if (l2 == 2002) printf("2002 @ %ld\n", i);
        }
    }

    char enabled_lights[MAX_LIGHT] = {0};
    int num_edges1 = 0;
    int num_edges2 = 0;
    Vector tmp;
    vector_init(&tmp, sizeof(Walker));
    Vector* next_moves = &tmp;
    for(int i = 0; i <= max_light; i++){
        if (lights[i].links_size > CORNER){
            enabled_lights[i] = 1;
        }
        if (lights[i].links_size == CORNER){
            Walker walk = {
                .location = i,
                .steps_left = -1,
            };
            vector_add(next_moves, &walk);

            // first corner found walks the edge
            if (grid[0][0] == 0){
                grid[0][0] = i;
                callout(0, 0, i);
            }
        }
    }


    alpha_walk(&grid, lights, lights[grid[0][0]].links[0], 1);
    beta_walk(&grid, lights, 41, 0);

    /* 
    if edge length excludes corners, center is edge1/2 + edge2/2 + 2 steps from any corner,
    so disqualify all nodes within edge1/2 + edge2/2 + 1
    */

    // const int moves = num_edges1/2 + num_edges2/2 + 1;
    // while(next_moves->size > 0){
    //     Walker* tmp = (Walker*)vector_pop(next_moves);
    //     Walker walk = *tmp;
    //     free(tmp);

    //     if (walk.steps_left == -1) walk.steps_left = moves;
    //     if (walk.steps_left == 0) continue;

    //     for(int i = 0; i < lights[walk.location].links_size; i++){
    //         int dest = lights[walk.location].links[i];
    //         if (enabled_lights[dest]){
    //             enabled_lights[dest] = 0;
    //             Walker next = {
    //                 .location = dest,
    //                 .steps_left = walk.steps_left - 1,
    //             };
    //             vector_insert(next_moves, &next, 0);
    //         }
    //     }
    // }

    // long center = -1;
    // for(int i = 0; i < MAX_LIGHT; i++){
    //     if (enabled_lights[i]){
    //         center = i;
    //         break;
    //     }
    // }

    char* val = malloc(50);
    sprintf(val, "%ld", -1L);
    return val;
}

char* day(){
    return "6";
}