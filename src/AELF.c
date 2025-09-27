#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include "main.h"
#include<parse_header.h>
#include<parseSection.h>
#include<do_parseProgram.h>

bool debug = false;

void init_args(elf_args *args) {
    if (args == NULL) return;
    args->mode = MODE_HELP;
    args->Start = NULL;
    args->nowRead = NULL;
    args->END = NULL;
    args->file_path = NULL;
    args->file_size = 0;
    args->output_f = stdout;
    args->is64 = false;
}

void help(const char *program_name) {
    fprintf(stdout, 
        "ELF文件格式分析工具\n\n"
        "用法: %s [选项] <elf文件>\n\n"
        "选项:\n"
        "  -h, --help            显示帮助信息\n"
        "  -H, --header          显示ELF头信息\n"
        "  -S, --section-headers 显示节区头信息\n"
        "  -l, --program-headers 显示程序头信息\n"
        "  -s, --syms            显示符号表\n"
        "  -r, --relocs          显示重定位信息\n"
        "  -d, --dynamic         显示动态段信息\n"
        "  -a, --all             显示所有信息\n\n"
        "  -o, --output          指定输出文件\n\n"
        "示例:\n"
        "  %s -H program.elf\n"
        "  %s -a program.elf\n",
        program_name, program_name, program_name);
    exit(0);
}



int analyze_elf_file(elf_args *args) {
    if (args == NULL || args->Start == NULL) return -1;
    
    printf("开始分析ELF文件...\n");

    switch (args->mode) {
        case MODE_HELP:
            help(args->file_path);
            break;
        case MODE_HEADER:
            fprintf(args->output_f,"显示ELF头信息\n");
            do_parseHeader(args);
            break;
        case MODE_SECTION:
            fprintf(args->output_f,"显示节区头信息\n");
            do_parseSection(args);
            break;
        case MODE_PROGRAM:
            fprintf(args->output_f,"显示程序头信息\n");
            do_parseProgram(args);
            break;
        case MODE_SYMBOL:
            fprintf(args->output_f,"显示符号表信息\n");
            break;
        case MODE_RELOC:
            fprintf(args->output_f,"显示重定位信息\n");
            break;
        case MODE_DYNAMIC:
            fprintf(args->output_f,"显示动态段信息\n");
            break;
        case MODE_ALL:
            fprintf(args->output_f,"显示所有信息\n");
            break;
        default:
            fprintf(args->output_f,"未知模式\n");
            return -1;
    }
    
    return 0;
}


int main(int argc, char **argv) {
    elf_args local_args;

    init_args(&local_args);
    elf_args *args = &local_args;

    if (parse_arguments(argc, argv, &local_args) != 0) {
        help(argv[0]);
        return 1;
    }
    if (args->file_path == NULL) {
        fprintf(stderr, "错误: 未指定ELF文件路径\n");
        help(argv[0]);
        return 1;
    }

    if (local_args.mode == MODE_HELP) {
        help(argv[0]);
        return 0;
    }
    
    if (map_elf_file(args->file_path, &local_args) != 0) {
        fprintf(stderr, "无法映射ELF文件\n");
        return 1;
    }
    args->file_size = (long)(args->END - args->Start);
    if (debug)
    {
        fprintf(stdout,"LOAD SUCCESS: %s\n", args->file_path);
        fprintf(stdout,"Start: %p\n", args->Start);
        fprintf(stdout,"End: %p\n", args->END);
        fprintf(stdout,"fileSize: %ld Bytes\n", args->file_size);
    }
    is64(args);

    int result = analyze_elf_file(&local_args);

    unmap_elf_file(&local_args);
    
    return result;
}