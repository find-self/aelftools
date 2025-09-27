#ifndef SECTION_H
#define SECTION_H
#include <elf.h>    // 包含 ELF 类型定义（Elf64_Ehdr、Elf64_Shdr 等）
#include <stdint.h> // 包含标准整数类型定义（uint16_t 等）
#include "main.h"
extern Elf64_Ehdr *header64(elf_args *args);
extern Elf32_Ehdr *header32(elf_args *args);
typedef struct{
    uint16_t shentsize;
    uint16_t shnum;
    Elf64_Shdr *section_headers;//首个Elf64_Shdr的地址
    char *shstrtab;
}section64;
typedef struct{
    uint16_t shentsize;
    uint16_t shnum;
    Elf32_Shdr *section_headers;//首个Elf32_Shdr的地址
    char *shstrtab;
}section32;
extern void do_parseSection32(elf_args *args,section32 *sec32);
extern void do_parseSection64(elf_args *args,section64 *sec64);
extern void do_parseSection(elf_args *args);
#endif