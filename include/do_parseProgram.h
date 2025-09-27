#ifndef PROG_H
#define PROG_H
#include <parseSection.h>
typedef struct{
    uint16_t phentsize;
    uint32_t phnum;
    Elf64_Phdr *program_headers;
}program64;
typedef struct{
    uint16_t phentsize;
    uint32_t phnum;
    Elf32_Phdr *program_headers;
}program32;
#define FLAGS_BUF_MAX_LEN 9
#define MAX_SECTIONIN_LEN 256
typedef struct ConSec {
    char *type;
    char flags[FLAGS_BUF_MAX_LEN];
    uint64_t offset;        // 替换 void*，存储 Elf64_Off/Elf32_Off（偏移）
    uint64_t p_align;       // 替换 void*，存储 Elf64_Xword/Elf32_Word（对齐）
    uint64_t p_filesz;      // 替换 void*，存储 Elf64_Xword/Elf32_Word（文件大小）
    uint64_t p_memsz;       // 替换 void*，存储 Elf64_Xword/Elf32_Word（内存大小）
    uint64_t p_paddr;       // 替换 void*，存储 Elf64_Addr/Elf32_Addr（物理地址）
    uint64_t p_vaddr;       // 替换 void*，存储 Elf64_Addr/Elf32_Addr（虚拟地址）
    char sectionin[MAX_SECTIONIN_LEN];
} ConSec;

#define PT_TYPE_TO_STR(pt) \
    ((pt) == PT_NULL) ? "NULL" : \
    ((pt) == PT_LOAD) ? "LOAD" : \
    ((pt) == PT_DYNAMIC) ? "DYNAMIC" : \
    ((pt) == PT_INTERP) ? "INTERP" : \
    ((pt) == PT_NOTE) ? "NOTE" : \
    ((pt) == PT_SHLIB) ? "SHLIB" : \
    ((pt) == PT_PHDR) ? "PHDR" : \
    ((pt) == PT_TLS) ? "TLS" : \
    ((pt) >= PT_LOOS && (pt) <= PT_HIOS) ? "OS-specific" : \
    ((pt) == PT_GNU_EH_FRAME) ? "GNU_EH_FRAME" : \
    ((pt) == PT_GNU_STACK) ? "GNU_STACK" : \
    ((pt) == PT_GNU_RELRO) ? "GNU_RELRO" : \
    ((pt) == PT_GNU_PROPERTY) ? "GNU_PROPERTY" : \
    ((pt) >= PT_LOSUNW && (pt) <= PT_HISUNW) ? "Sun-specific" : \
    ((pt) == PT_SUNWBSS) ? "SUNWBSS (Sun-specific BSS)" : \
    ((pt) == PT_SUNWSTACK) ? "SUNWSTACK (Sun-specific stack)" : \
    ((pt) >= PT_LOPROC && (pt) <= PT_HIPROC) ? "Processor-specific" : \
    "Unknown type"
extern void do_parseProgram(elf_args *args);
extern void do_parseProgram64(elf_args *args,program64 *pro);
extern void do_parseProgram32(elf_args *args,program32 *pro);
extern void do_parseSection32(elf_args *args,section32 *sec32);
extern void do_parseSection64(elf_args *args,section64 *sec64);

#endif
