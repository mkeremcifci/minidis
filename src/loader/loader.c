#include "loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mach-o/loader.h>
#include <mach-o/swap.h>

int load_binary(const char *filename, Binary *binary){
    FILE *file = fopen(filename, "rb");

    if (!file)
    {
        perror("Failed to open file");
        return -1;
    }

    fseek(file, 0, SEEK_END);
    binary->size = ftell(file);
    fseek(file, 0, SEEK_SET);

    binary->data = (uint8_t *)malloc(binary->size);
    if (!binary->data)
    {
        fprintf(stderr, "Failed to allocate memory for binary data\n");
        fclose(file);
        return -1;
    }
    fread(binary->data, 1, binary->size, file);
    fclose(file);


    struct mach_header_64 *header = (struct mach_header_64 *)binary->data;

    if (header->magic != MH_MAGIC_64)
    {
        fprintf(stderr, "Unsupported file format\n");
        free(binary->data);
        return -1;
    }

    if(header->cputype != CPU_TYPE_ARM64)
    {
        fprintf(stderr, "Unsupported architecture\n");
        free(binary->data);
        return -1;
    }

    uint8_t *cmd_ptr = binary->data + sizeof(struct mach_header_64);
    for (uint32_t i = 0; i < header->ncmds; i++){
        struct load_command *lc = (struct load_command *) cmd_ptr;

        if (lc->cmd == LC_SEGMENT_64)
        {
            struct segment_command_64 *seg = (struct segment_command_64 *) cmd_ptr;
            
            struct section_64 *sections = (struct section_64 *)(cmd_ptr + sizeof(struct segment_command_64));

            for (uint32_t j = 0; j < seg->nsects; j++){
                if (strncmp(sections[j].sectname, "__text", 6) == 0 && strncmp(sections[j].segname, "__TEXT", 6) == 0)
                {
                    binary->code_section = binary->data + sections[j].offset;
                    binary->code_size = sections[j].size;
                    binary->entry_point = sections[j].addr;

                    printf("[Loader]Code section found at offset 0x%lx with size 0x%lx\n", sections[j].offset, sections[j].size);
                    break;
                }
                
            }
        }

        if (binary->code_section) break;
        cmd_ptr += lc->cmdsize;    
    }

    if (!binary->code_section)
    {
        fprintf(stderr, "Failed to find __TEXT, __text section\n");
        free(binary->data);
        return -1;
    }
    return 0;
}

void unload_binary(Binary *binary){
    if(binary->data){
        free(binary->data);
        binary->data = NULL;
    }
}
