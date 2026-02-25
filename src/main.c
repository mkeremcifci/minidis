#include "loader.h"
#include<stdio.h>

int main(int argc, char *argv[]) {
    if (argc < 2)
    {
        printf("Usage: %s <binary>\n", argv[0]);
        return 1;
    }

    printf("Loading binary: %s\n", argv[1]);

    Binary binary;

    if (load_binary(argv[1], &binary) != 0)
    {
        return 1;
    }

    printf("Binary loaded successfully!\n");
    printf("First 16 bytes of code section:\n");

    for (size_t i = 0; i < 16 && i < binary.code_size; i++)
    {
        printf("%02x ", binary.code_section[i]);
    }
    printf("\n");

    unload_binary(&binary);
    
    return 1;
}