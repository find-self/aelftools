#include<main.h>
#include<elf.h>
#include<stdio.h>
#include<do_parseProgram.h>
#include<stdlib.h>
#include<string.h>
void LoadSection64(program64 *poc, elf_args *args, ConSec *Consec) {
    section64 sec;
    char *sec_name;
    do_parseSection64(args, &sec);
    if (sec.section_headers == NULL) {
        fprintf(stderr, "Can't extract section-header-table");
        return;
    }
    if (sec.shstrtab == NULL) {
        fprintf(stderr, "节名表shstrtab为空\n");
        return;
    }

    for (int i = 0; i < sec.shnum; i++) {
        sec_name = &sec.shstrtab[sec.section_headers[i].sh_name];
        uint64_t sec_offset = sec.section_headers[i].sh_offset;
        uint64_t sec_end = sec_offset + sec.section_headers[i].sh_size;

        for (int j = 0; j < poc->phnum; j++) {
            uint64_t ph_offset = poc->program_headers[j].p_offset;
            uint64_t ph_end = ph_offset + poc->program_headers[j].p_filesz;

            if (sec_offset >= ph_offset && sec_end <= ph_end) {
                uint8_t remaining = MAX_SECTIONIN_LEN - strlen(Consec[j].sectionin) - 1;
                if (remaining > 0) {
                    strncat(Consec[j].sectionin, sec_name, remaining);
                    strcat(Consec[j].sectionin, " ");
                }
            }
        }
    }
}

void LoadSection32(program32 *poc, elf_args *args, ConSec *Consec) {
    section32 sec;
    char *sec_name;
    do_parseSection32(args, &sec);
    if (sec.section_headers == NULL) {
        fprintf(stderr, "Can't extract section-header-table");
        return;
    }
    if (sec.shstrtab == NULL) {
        fprintf(stderr, "节名表shstrtab为空\n");
        return;
    }

    for (int i = 0; i < sec.shnum; i++) {
        sec_name = &sec.shstrtab[sec.section_headers[i].sh_name];
        uint32_t sec_offset = sec.section_headers[i].sh_offset;
        uint32_t sec_end = sec_offset + sec.section_headers[i].sh_size;

        for (int j = 0; j < poc->phnum; j++) {
            uint32_t ph_offset = poc->program_headers[j].p_offset;
            uint32_t ph_end = ph_offset + poc->program_headers[j].p_filesz;

            if (sec_offset >= ph_offset && sec_end <= ph_end) {
                uint8_t remaining = MAX_SECTIONIN_LEN - strlen(Consec[j].sectionin) - 1;
                if (remaining > 0) {
                    strncat(Consec[j].sectionin, sec_name, remaining);
                    strcat(Consec[j].sectionin, " ");
                }
            }
        }
    }
}

void LoadFlags(char *flags_buf, uint32_t p_flag_val) {
    if (flags_buf == NULL) {
        fprintf(stderr, "LoadFlags error: flags_buf is NULL (缓冲区指针无效)\n");
        return;
    }
    memset(flags_buf, 0, FLAGS_BUF_MAX_LEN);
    if (p_flag_val & PF_R) strcat(flags_buf, "R");
    if (p_flag_val & PF_W) strcat(flags_buf, "W");
    if (p_flag_val & PF_X) strcat(flags_buf, "X");

    uint32_t os_specific_flag = p_flag_val & PF_MASKOS;
    if (os_specific_flag != 0) {
        char os_flag_str[16];
        snprintf(os_flag_str, sizeof(os_flag_str), " OS:0x%x", os_specific_flag);
        strncat(flags_buf, os_flag_str, FLAGS_BUF_MAX_LEN - strlen(flags_buf) - 1);
    }

    uint32_t proc_specific_flag = p_flag_val & PF_MASKPROC;
    if (proc_specific_flag != 0) {
        char proc_flag_str[16];
        snprintf(proc_flag_str, sizeof(proc_flag_str), " PROC:0x%x", proc_specific_flag);
        strncat(flags_buf, proc_flag_str, FLAGS_BUF_MAX_LEN - strlen(flags_buf) - 1);
    }

    if (strlen(flags_buf) == 0) strcpy(flags_buf, "---");
}

void LoadConSec64(program64 *poc,elf_args *args,ConSec *Consec)
{
    for(int i=0;i < poc->phnum;i++)
    {
        Consec[i].type = PT_TYPE_TO_STR(poc->program_headers[i].p_type);
        LoadFlags(Consec[i].flags, poc->program_headers[i].p_flags);
        Consec[i].offset = poc->program_headers[i].p_offset;
        Consec[i].p_align = poc->program_headers[i].p_align;
        Consec[i].p_filesz = poc->program_headers[i].p_filesz;
        Consec[i].p_memsz = poc->program_headers[i].p_memsz;
        Consec[i].p_paddr = poc->program_headers[i].p_paddr;
        Consec[i].p_vaddr = poc->program_headers[i].p_vaddr;
    }
    LoadSection64(poc, args, Consec);
}

void LoadConsec32(program32 *poc,elf_args *args,ConSec *Consec)
{
    for(int i=0;i < poc->phnum;i++)
    {
        Consec[i].type = PT_TYPE_TO_STR(poc->program_headers[i].p_type);
        LoadFlags(Consec[i].flags, poc->program_headers[i].p_flags);
        Consec[i].offset = poc->program_headers[i].p_offset;
        Consec[i].p_align = poc->program_headers[i].p_align;
        Consec[i].p_filesz = poc->program_headers[i].p_filesz;
        Consec[i].p_memsz = poc->program_headers[i].p_memsz;
        Consec[i].p_paddr = poc->program_headers[i].p_paddr;
        Consec[i].p_vaddr = poc->program_headers[i].p_vaddr;
    }
    LoadSection32(poc, args, Consec);
}

void do_PrintInfo64(program64 *pro,elf_args *args, ConSec *Consec) {
    if (pro == NULL || args == NULL || args->output_f == NULL || Consec == NULL) {
        fprintf(stderr, "do_PrintInfo64: 无效参数\n");
        return;
    }
    if (pro->phnum == 0) {
        fprintf(args->output_f, "无程序头数据\n");
        return;
    }

    uint64_t ph_offset = (uint8_t *)pro->program_headers - (uint8_t *)args->Start;
    fprintf(args->output_f, "There are %d program headers, starting at offset %lu\n", 
            pro->phnum, ph_offset);

    fprintf(args->output_f, "Program Headers:\nType       Offset       VirtAddr      PhysAddr     FileSiz      MemSiz       Flags  Align\n");

    for (int i = 0; i < pro->phnum; i++) {
        fprintf(args->output_f, 
                "[%2d]  %12s 0x%-8lx 0x%-8lx 0x%-8lx 0x%-8lx 0x%-8lx %-9s 0x%-8lx\n",
                i,                     
                Consec[i].type,        
                Consec[i].offset,       
                Consec[i].p_vaddr,    
                Consec[i].p_paddr,    
                Consec[i].p_filesz,
                Consec[i].p_memsz,  
                Consec[i].flags,        
                Consec[i].p_align   
        );
    }

    fprintf(args->output_f, "Sections Class：\n");
    for (int i = 0; i < pro->phnum; i++) {
        fprintf(args->output_f, "[%2d]    %s\n", i, Consec[i].sectionin);
    }
    fprintf(args->output_f, "\n");

}

void do_PrintInfo32(program32 *pro,elf_args *args, ConSec *Consec) {
    if (pro == NULL || args == NULL || args->output_f == NULL || Consec == NULL) {
        fprintf(stderr, "do_PrintInfo32: 无效参数\n");
        return;
    }
    if (pro->phnum == 0) {
        fprintf(args->output_f, "无程序头数据\n");
        return;
    }

    uint32_t ph_offset = (uint8_t *)pro->program_headers - (uint8_t *)args->Start;
    fprintf(args->output_f, "There are %d program headers, starting at offset %u\n", 
            pro->phnum, ph_offset);

    fprintf(args->output_f, "Program Headers:\nType     Offset      VirtAddr     PhysAddr     FileSiz     MemSiz       Flags      Align\n");

    for (int i = 0; i < pro->phnum; i++) {
        fprintf(args->output_f, 
                "[%2d]  %12s 0x%-8lx 0x%-8lx 0x%-8lx 0x%-8lx 0x%-8lx %-9s 0x%-8lx\n",
                i,                      
                Consec[i].type,    
                Consec[i].offset, 
                Consec[i].p_vaddr,
                Consec[i].p_paddr,  
                Consec[i].p_filesz,   
                Consec[i].p_memsz,  
                Consec[i].flags,      
                Consec[i].p_align 
        );
    }

    fprintf(args->output_f, "Sections Class：\n");
    for (int i = 0; i < pro->phnum; i++) {
        fprintf(args->output_f, "[%2d]    %s\n", i, Consec[i].sectionin);
    }
    fprintf(args->output_f, "\n");

}

void do_parseProgram(elf_args *args)
{
    if(args==NULL||args->Start==NULL)
    {
        fprintf(stderr, "错误：is64传入空指针或文件数据未初始化\n");
        exit(98);
    }
    if(args->is64)
    {
        program64 pro64;
        pro64.phentsize=0;
        pro64.phnum=0;
        pro64.program_headers=NULL;
        do_parseProgram64(args,&pro64);
        ConSec *Consec=malloc(sizeof(ConSec)*pro64.phnum);
        if (Consec == NULL) {
            fprintf(stderr, "ConSec内存分配失败\n");
            return;
        }
        for (int j = 0; j < pro64.phnum; j++) {
            Consec[j].sectionin[0] = '\0'; 
        }
        LoadConSec64(&pro64,args,Consec);
        do_PrintInfo64(&pro64,args,Consec);
        free(Consec);
    }
    else{
        program32 pro32;
        pro32.phentsize=0;
        pro32.phnum=0;
        pro32.program_headers=NULL;
        do_parseProgram32(args,&pro32);
        ConSec *Consec=malloc(sizeof(ConSec)*pro32.phnum);
        if (Consec == NULL) { 
            fprintf(stderr, "ConSec内存分配失败\n");
            return;
        }
        for (int j = 0; j < pro32.phnum; j++) {
            Consec[j].sectionin[0] = '\0'; 
        }
        LoadConsec32(&pro32,args,Consec);
        do_PrintInfo32(&pro32,args,Consec);
        free(Consec);
    }
}