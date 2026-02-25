#ifndef LOADER_H
#define LOADER_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t *data;
    size_t size;

    uint8_t *code_section;
    size_t code_size;
    uint64_t entry_point;
} Binary;

int load_binary(const char *filename, Binary *binary);

void unload_binary(Binary *binary);

#endif 