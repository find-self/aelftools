#include<elf.h>
#include<main.h>
#include<stdio.h>
#include <stdlib.h> 
#include <string.h>   
void isELF(unsigned char *e_ident)
{
    if(e_ident[EI_MAG0]!=ELFMAG0 || e_ident[EI_MAG1]!=ELFMAG1 || e_ident[EI_MAG2]!=ELFMAG2 || e_ident[EI_MAG3]!=ELFMAG3)
    {
        printf("这不是一个ELF文件\n");
        exit(98);
    }
}
Elf64_Ehdr *header64(elf_args *args) 
{
    if (args == NULL || args->Start == NULL) { 
        fprintf(stderr, "错误：header64传入空指针\n");
        return NULL;
    }
    return (Elf64_Ehdr *)(args->Start);
}

Elf32_Ehdr *header32(elf_args *args) 
{
    if (args == NULL || args->Start == NULL) { 
        fprintf(stderr, "错误：header32传入空指针\n");
        return NULL;
    }
    return (Elf32_Ehdr *)(args->Start);

}
void is64(elf_args *args)
{
    if (args == NULL || args->Start == NULL) {  
        fprintf(stderr, "错误：is64传入空指针或文件数据未初始化\n");
        exit(98);
    }
    unsigned char	e_ident[EI_NIDENT];
    memcpy(e_ident, args->Start, EI_NIDENT);  
    isELF(e_ident);
    // 判断是32位还是64位
    if(e_ident[EI_CLASS]==ELFCLASS32)
    {
        args->is64=0;
    }
    else if(e_ident[EI_CLASS]==ELFCLASS64)
    {
        args->is64=1;
    }
    else
    {
        printf("不支持的ELF类型\n");
        exit(98);
    }
}