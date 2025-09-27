#include<main.h>
#include<do_parseProgram.h>
#include <elf.h>
#include<stdio.h>
void do_parseProgram64(elf_args *args,program64 *pro)
{
    if (!args || !pro || !args->Start) return;
    Elf64_Ehdr *header = header64(args);

    if (header==NULL||header->e_ident[EI_CLASS] != ELFCLASS64) {
        fprintf(stderr,"error\n");
        return;
    }
    if (header->e_phoff + header->e_phnum * header->e_phentsize > args->file_size) {
        fprintf(stderr,"program header out of range\n");
        return;
    }
    pro->program_headers=(Elf64_Phdr *)((uint8_t *)args->Start+header->e_phoff);
    if(header->e_phnum!=PN_XNUM)
    {
        pro->phnum=(uint32_t)header->e_phnum;
    }
    else{
        if (header->e_shoff + sizeof(Elf64_Shdr) > args->file_size) {
            fprintf(stderr, "64位ELF：节头表超出文件范围，无法获取真实程序头数量\n");
            pro->phnum = 0;
            return;
        }
        if (header->e_shnum == 0) {
            fprintf(stderr, "64位ELF：无节头表，无法获取真实程序头数量\n");
            pro->phnum = 0;
            return;
        }
        Elf64_Shdr *sec = (Elf64_Shdr *)((uint8_t *)args->Start + header->e_shoff);
        pro->phnum = sec->sh_info;
        if (pro->phnum == 0 || pro->phnum > 1000000) {
            fprintf(stderr, "64位ELF：获取的程序头数量异常（%u）\n", pro->phnum);
            pro->phnum = 0;
            return;
        }
    }
    pro->phentsize=(uint16_t)header->e_phentsize;
}
void do_parseProgram32(elf_args *args,program32 *pro)
{
    if (!args || !pro || !args->Start) return;
    Elf32_Ehdr *header = header32(args);
    if (header==NULL||header->e_ident[EI_CLASS] != ELFCLASS32) {
        fprintf(stderr,"error\n");
        return;
    }
    if (header->e_phoff + header->e_phnum * header->e_phentsize > args->file_size) {
        fprintf(stderr,"program header out of range\n");
        return;
    }
    pro->program_headers=(Elf32_Phdr *)((uint8_t *)args->Start+header->e_phoff);
    if(header->e_phnum!=PN_XNUM)
    {
        pro->phnum=(uint32_t)header->e_phnum;
    }
    else{
        if (header->e_shoff + sizeof(Elf32_Shdr) > args->file_size) {
            fprintf(stderr, "32位ELF：节头表超出文件范围，无法获取真实程序头数量\n");
            pro->phnum = 0;
            return;
        }
        if (header->e_shnum == 0) {
            fprintf(stderr, "32位ELF：无节头表，无法获取真实程序头数量\n");
            pro->phnum = 0;
            return;
        }
        Elf32_Shdr *sec = (Elf32_Shdr *)((uint8_t *)args->Start + header->e_shoff);
        pro->phnum = sec->sh_info;
    }
    pro->phentsize=(uint16_t)header->e_phentsize;
}