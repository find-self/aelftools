#include<parseSection.h>
#include<main.h>
#include<elf.h>
#include<stdio.h>
void do_parseSection64(elf_args *args, section64 *sec64) {
    if (!args || !sec64 || !args->Start) return;
    Elf64_Ehdr *header = header64(args);
    if (header->e_ident[EI_CLASS] != ELFCLASS64) {
        fprintf(stderr,"error\n");
        return;
    }
    
    if (header->e_shoff + header->e_shnum * header->e_shentsize > args->file_size) {
        fprintf(stderr,"section header out of range\n");
        return;
    }
    
    sec64->shnum = header->e_shnum;
    if (sec64->shnum == SHN_XINDEX) {
        fprintf(stderr,"Not Normal number\n");
        return;
    }
    
    sec64->shentsize = header->e_shentsize;
    sec64->section_headers = (Elf64_Shdr *)((uint8_t *)args->Start + header->e_shoff);
    
    if (header->e_shstrndx >= sec64->shnum) {
        fprintf(stderr,"shstrtab index out of range\n");
        return;
    }
    Elf64_Shdr *shstrtab_hdr = &sec64->section_headers[header->e_shstrndx];
    if (shstrtab_hdr->sh_offset + shstrtab_hdr->sh_size > args->file_size) {
        fprintf(stderr,"shstrtab out of range\n");
        return;
    }
    sec64->shstrtab = (char *)(args->Start + shstrtab_hdr->sh_offset);
}
void do_parseSection32(elf_args *args, section32 *sec32) {
    if (!args || !sec32 || !args->Start) return;
    Elf32_Ehdr *header = header32(args);
    if (header->e_ident[EI_CLASS] != ELFCLASS32) {
        fprintf(stderr,"error\n");
        return;
    }
    
    if (header->e_shoff + header->e_shnum * header->e_shentsize > args->file_size) {
        fprintf(stderr,"section header out of range\n");
        return;
    }

    sec32->shnum = header->e_shnum;
    if (sec32->shnum == SHN_XINDEX) {
        fprintf(stderr,"Not Normal number\n");
        return;
    }
    
    sec32->shentsize = header->e_shentsize;
    sec32->section_headers = (Elf32_Shdr *)((uint8_t *)args->Start + header->e_shoff);
    
    if (header->e_shstrndx >= sec32->shnum) {
        fprintf(stderr,"shstrtab index out of range\n");
        return;
    }
    Elf32_Shdr *shstrtab_hdr = &sec32->section_headers[header->e_shstrndx];
    if (shstrtab_hdr->sh_offset + shstrtab_hdr->sh_size > args->file_size) {
        fprintf(stderr,"shstrtab out of range\n");
        return;
    }
    sec32->shstrtab = (char *)(args->Start + shstrtab_hdr->sh_offset);
}