#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    void *items;
    size_t size;
} Binary_Data;

bool load_file(Binary_Data *data, char *file_path) {
    FILE *f = fopen(file_path, "rb");

    if (f == NULL) {
        fprintf(stderr, "ERROR: could not open file: %s\n", file_path);
        return false;
    }
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    data->items = (uint8_t*) malloc(sizeof(uint8_t) * size);
    if (data->items == NULL) {
        fprintf(stderr, "ERROR: unable to allocate buffer: %s\n", file_path);
        return false;
    }
    
    fread(data->items, 1, size, f);
    data->size = size;
    
    fprintf(stdout, "DEBUG: %zu bytes of data read from %s\n", size, file_path);

    return true;
}

int main(int argc, char **argv) {
    char file_path[256];

    if (argc > 1) {
        strcpy(file_path, argv[1]);
    } else {
        fprintf(stderr, "Usage: %s <path-to-binary>\n", argv[0]);
        exit(1);
    }

    Binary_Data hex = {0};
    size_t line = 0;

    load_file(&hex, file_path);
    
    int max_width = 0;
    int tmp = hex.size;
    while (tmp != 0) {
        tmp /= 10;
        max_width += 1;
    }

    for (int i = 0; i < hex.size; ++i) {
        if (i % 8 == 0) {
            
            if (i != 0) {
                printf("\t[ ");

                for (int j = (i - 9); j < i; ++j) {
                    char curr = *(char*)(hex.items + j);
                    if (curr > 31 && curr < 256) {
                        printf("%c", *(char*)(hex.items + j));
                    } else {
                        printf(".");
                    }
                }
                printf(" ]");
                printf("\n");
            }

            printf("%*d: ", max_width, i);
        }

        printf("%.2X ", *(uint8_t*)(hex.items + i));
    }
    printf("\n");

    return 0;
}
