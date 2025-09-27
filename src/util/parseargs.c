#include "main.h"
#include <sys/mman.h>
#include <sys/stat.h>
#include<stddef.h>
#include<string.h>
#include <fcntl.h>
#include<unistd.h>
#include <stdlib.h>
int parse_arguments(int argc, char **argv, elf_args *args) {
    if (argc < 2) {
        return -1; 
    }
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            args->mode = MODE_HELP;
        } else if (strcmp(argv[i], "-H") == 0 || strcmp(argv[i], "--header") == 0) {
            args->mode = MODE_HEADER;
        } else if (strcmp(argv[i], "-S") == 0 || strcmp(argv[i], "--section-headers") == 0) {
            args->mode = MODE_SECTION;
        } else if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--program-headers") == 0) {
            args->mode = MODE_PROGRAM;
        } else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--syms") == 0) {
            args->mode = MODE_SYMBOL;
        } else if (strcmp(argv[i], "-r") == 0 || strcmp(argv[i], "--relocs") == 0) {
            args->mode = MODE_RELOC;
        } else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--dynamic") == 0) {
            args->mode = MODE_DYNAMIC;
        } else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--all") == 0) {
            args->mode = MODE_ALL;
        }  else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--all") == 0) {
            if (i + 1 < argc) {
            args->output_f = fopen(argv[++i],"w");
            } 
            else {
                fprintf(stderr, "错误：%s 需要指定输出文件路径\n", argv[i]);
                exit(1);
            }
        }
        else {
            args->file_path = argv[i];
        }
    }
    
    return 0;
}

int map_elf_file(const char *filename, elf_args *args) {
    if (filename == NULL || args == NULL) return -1;
    
    int fd = open(filename, 'r');
    if (fd == -1) {
        perror("打开文件失败");
        return -1;
    }
    
    struct stat sb;
    if (fstat(fd, &sb) == -1) {
        perror("获取文件信息失败");
        close(fd);
        return -1;
    }
    
    char *map = mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED) {
        perror("内存映射失败");
        close(fd);
        return -1;
    }
    
    args->Start = map;
    args->nowRead = map;
    args->END = map + sb.st_size;
    
    close(fd);
    return 0;
}

void unmap_elf_file(elf_args *args) {
    char *map=args->Start;
    if (map != NULL && map != MAP_FAILED) {
        munmap(map, args->END - args->Start);
        map = NULL;
    }
}