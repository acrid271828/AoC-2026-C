#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "main.h"
#include "day_interface.h"
#include "ansi_colors.h"

int main(int argc, char* argv[]){
    char datafile_name[50];
    int parts = 0b11;
    for(int i = 1; i < argc; i++){
        if (!strcmp(argv[i], "-t")){
            sprintf(datafile_name, "_day%s/day%s_test.txt", day(), day());
        }
        if (argv[i][0] == '1'){
            parts = 0b01;
        }
        if (argv[i][0] == '2'){
            parts = 0b10;
        }
    }
    if (strlen(datafile_name) == 0){
        sprintf(datafile_name, "_day%s/day%s.txt", day(), day());
    }
    char** data;
    int rows = fparse(&data, datafile_name);
    if (rows < 0) return -1;

    printf("\33[33m---------\n");
    printf("| day%-2s |\n", day());
    printf("---------\33[0m\n");
    if (parts & 0b01){
        time_call("p1", &p1, data, rows);
        printf("---------\n");
    }
    if (parts & 0b10){
        time_call("p2", &p2, data, rows);
        printf("---------\n");
    }
    for(size_t i = 0; i < rows; i++){
        free(data[i]);
    }
    free(data);
}

void time_call(char* name, char* (*problem)(char**, int), char** data, int rows){
    struct timespec t1, t2;

    clock_gettime(CLOCK_MONOTONIC, &t1);
    char* res = problem(data,rows);
    clock_gettime(CLOCK_MONOTONIC, &t2);

    clipboard(res);
    printf("%s%s:%s %s\n", ANSI_GRAY, name, ANSI_RESET, res);
    free(res);

    printf("%sin: %s", ANSI_GRAY, ANSI_RESET);
    if (t2.tv_sec - t1.tv_sec > 0){
        printf("%lds ", t2.tv_sec - t1.tv_sec);
    }
    long del_nano = t2.tv_nsec - t1.tv_nsec;
    if (del_nano < 1e3){
        printf("%ldns\n", del_nano);
    } else if (del_nano < 1e6){
        printf("%.1f\u00B5s\n", del_nano / 1e3);
    } else if (del_nano < 1e9){
        printf("%.1fms\n", del_nano / 1e6);
    }
}

int clipboard(char* data) {
    char command[500] = {};
    
    snprintf(command, sizeof(command), "echo \"%s\" | /mnt/c/Windows/System32/clip.exe", data);

    return system(command);
}

int fparse(char*** data_addr, char* filename){
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    // Count rows
    size_t line_count = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            line_count++;
        }
    }
    if (line_count > 0 || ftell(file) > 0) {
        // Double check if last line didn't end in '\n'
        fseek(file, -1, SEEK_END);
        if (fgetc(file) != '\n') {
            line_count++;
        }
    }

    if (line_count == 0) {
        printf("File is empty.\n");
        fclose(file);
        return -1;
    }

    *data_addr = malloc(line_count * sizeof(char *));
    if (*data_addr == NULL) {
        perror("Memory allocation failed for rows");
        fclose(file);
        return -1;
    }

    // Allocate columns and read data
    rewind(file);
    
    char *buffer = NULL;
    size_t len = 0;
    ssize_t read;
    size_t current_line = 0;

    // POSIX getline dynamically allocates the exact size needed for each line
    while ((read = getline(&buffer, &len, file)) != -1) {
        if (read > 0 && buffer[read - 1] == '\n') {
            buffer[read - 1] = '\0';
            read--;
        }

        (*data_addr)[current_line] = malloc((read + 1) * sizeof(char));
        if ((*data_addr)[current_line] == NULL) {
            perror("Memory allocation failed for a line");
            // Clean up previously allocated lines to prevent leaks
            for (size_t i = 0; i < current_line; i++) free((*data_addr)[i]);
            free(*data_addr);
            free(buffer);
            fclose(file);
            return -1;
        }

        strcpy((*data_addr)[current_line], buffer);
        current_line++;
    }

    // Free the temporary buffer used by getline
    free(buffer);
    fclose(file);

    return line_count;
}