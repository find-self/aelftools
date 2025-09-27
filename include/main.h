#ifndef MAIN_H
#define MAIN_H
#include<stdio.h>
#include <stdbool.h>
typedef enum
{
    MODE_HELP=0,
    MODE_HEADER=1,
    MODE_SECTION=2,
    MODE_PROGRAM=3,
    MODE_SYMBOL=4,
    MODE_RELOC=5,
    MODE_DYNAMIC=6,
    MODE_ALL=7
}command_mode;
typedef struct
{
    command_mode mode;
    void *Start;
    void *nowRead;
    void *END;
    char *file_path;
    long file_size;
    bool is64;
    FILE *output_f;
}elf_args;
void init_args(elf_args *args);
extern int parse_arguments(int argc, char **argv, elf_args *args);
extern int map_elf_file(const char *filename, elf_args *args);
extern void unmap_elf_file(elf_args *args);
#endif