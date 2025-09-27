#ifndef PARSEHEADER
#define PARSEHEADER
#include<elf.h>
#include <main.h>
typedef struct {
    char *Class;
    char *data;
    char *version;
    char *osabi;
    uint8_t AbiVersion;
    char *type;
    char *machine;
    void *entry;
    void *phoff;
    void *shoff;
    uint16_t Flags;
    uint16_t headerSize;
    uint16_t phentsize;
    uint16_t phnum;
    uint16_t shentsize;
    uint16_t shnum;
    uint16_t shstrndx;//标识 “节头字符串表”（Section Header String Table）在节头表中的索引
} elf_header;
extern void isELF(unsigned char *e_ident);
extern Elf64_Ehdr *header64(elf_args *args);
extern Elf32_Ehdr *header32(elf_args *args);
extern void is64(elf_args *args);
extern void do_parseHeader(elf_args *args);
#endif
