#include<main.h>
#include<parseSection.h>
#include<elf.h>
#include<stddef.h>
char *GetType(uint32_t type)
{
    switch (type)
    {
    case SHT_NULL:
        return "NULL";
    case SHT_PROGBITS:
        return "PROGBITS";
    case SHT_SYMTAB:
        return "SYMTAB";
    case SHT_STRTAB:
        return "STRTAB";
    case SHT_RELA:
        return "RELA";
    case SHT_HASH:
        return "HASH";
    case SHT_DYNAMIC:
        return "DYNAMIC";
    case SHT_NOTE:
        return "NOTE";
    case SHT_NOBITS:
        return "NOBITS";
    case SHT_REL:
        return "REL";
    case SHT_SHLIB:
        return "SHLIB";
    case SHT_DYNSYM:
        return "DYNSYM";
    case SHT_INIT_ARRAY:
        return "INIT";
    case SHT_FINI_ARRAY:
        return "FINI";
    case SHT_PREINIT_ARRAY:
        return "PREINIT";
    case SHT_GROUP:
        return "GROUP";
    case SHT_SYMTAB_SHNDX:
        return "SYMTAB";
    case SHT_NUM:
        return "NUM";
    case SHT_LOOS:
        return "LOOS";
    case SHT_GNU_ATTRIBUTES:
        return "ATTRIBUTES";
    case SHT_GNU_HASH:
        return "HASH";
    case SHT_GNU_LIBLIST:
        return "LIBLIST";
    case SHT_CHECKSUM:
        return "CHECKSUM";
    case SHT_LOSUNW:    
        return "LOSUNW";
    case SHT_SUNW_COMDAT:
        return "COMDAT";
    case SHT_SUNW_syminfo:  
        return "syminfo";
    case SHT_GNU_verdef:
        return "verdef";
    case SHT_GNU_verneed:
        return "verneed";
    case SHT_GNU_versym:
        return "versym";
    case SHT_LOPROC:
        return "LOPROC";    
    case SHT_HIPROC:
        return "HIPROC";
    case SHT_LOUSER:
        return "LOUSER";
    case SHT_HIUSER:
        return "HIUSER";
    default:
        return "UNKNOWN";
    }
}
void Get64Flag(uint64_t flag,char *flags)
{
    int idx=0;
    if(flag & SHF_WRITE)
        flags[idx++]='W';
    if(flag & SHF_ALLOC)
        flags[idx++]='A';
    if(flag & SHF_EXECINSTR)
        flags[idx++]='X';
    if(flag & SHF_MERGE)
        flags[idx++]='M';
    if(flag & SHF_STRINGS)
        flags[idx++]='S';
    if(flag & SHF_INFO_LINK)
        flags[idx++]='I';
    if(flag & SHF_LINK_ORDER)
        flags[idx++]='L';
    if(flag & SHF_OS_NONCONFORMING)
        flags[idx++]='O';
    if(flag & SHF_GROUP)
        flags[idx++]='G';
    if(flag & SHF_TLS)
        flags[idx++]='T';
    flags[idx]='\0';
}
void Get32Flag(uint32_t flag,char *flags)
{
    int idx=0;
    if(flag & SHF_WRITE)
        flags[idx++]='W';
    if(flag & SHF_ALLOC)
        flags[idx++]='A';
    if(flag & SHF_EXECINSTR)
        flags[idx++]='X';
    if(flag & SHF_MERGE)
        flags[idx++]='M';
    if(flag & SHF_STRINGS)
        flags[idx++]='S';
    if(flag & SHF_INFO_LINK)
        flags[idx++]='I';
    if(flag & SHF_LINK_ORDER)
        flags[idx++]='L';
    if(flag & SHF_OS_NONCONFORMING)
        flags[idx++]='O';
    if(flag & SHF_GROUP)
        flags[idx++]='G';
    if(flag & SHF_TLS)
        flags[idx++]='T';
    flags[idx]='\0';
}
//分析段表
void do_PrintSection64(section64 *sec64, elf_args *args)
{
    fprintf(args->output_f, "There are %d section headers, starting at offset 0x%lx:\n",
        sec64->shnum,
        sec64->section_headers[0].sh_offset); 
    fprintf(args->output_f,"\n");
    fprintf(args->output_f,"  [Nr] Name              Type             Address           Offset\
        Size              EntSize          Flags  Link  Info  Align\n");
    char *type;
    char flag[16];
    const char *sec_name;
    for(int i=0;i<sec64->shnum;i++)
    {
        type=GetType(sec64->section_headers[i].sh_type);
        Get64Flag(sec64->section_headers[i].sh_flags,flag);
        Elf64_Shdr *shdr=&sec64->section_headers[i];
        
        sec_name = sec64->shstrtab + shdr->sh_name;
        if (sec_name == NULL || *sec_name == '\0') {
            sec_name = "(none)";
        }
        fprintf(args->output_f, 
                "[%2d] %-18s %10s 0x%08lx 0x%08lx 0x%08lx 0x%8lx  %-4s %4d %4d %4ld\n",
                i,
                sec_name,
                type,
                shdr->sh_addr,
                shdr->sh_offset,
                shdr->sh_size,
                shdr->sh_entsize,
                flag,
                shdr->sh_link,
                shdr->sh_info,
                shdr->sh_addralign);
    }
}
void do_PrintSection32(section32 *sec32, elf_args *args)
{
    fprintf(args->output_f, "There are %d section headers, starting at offset 0x%x:\n",
        sec32->shnum,
        sec32->section_headers[0].sh_offset);
    
    fprintf(args->output_f,"\n");
    fprintf(args->output_f,"  [Nr] Name              Type             Address           Offset\
        Size              EntSize          Flags  Link  Info  Align\n");
    char *type;
    char flag[16];
    const char *sec_name;
    for(int i=0;i<sec32->shnum;i++)
    {
        type=GetType(sec32->section_headers[i].sh_type);
        Get32Flag(sec32->section_headers[i].sh_flags,flag);
        Elf32_Shdr *shdr=&sec32->section_headers[i];
        sec_name = sec32->shstrtab + shdr->sh_name;
        if (sec_name == NULL || *sec_name == '\0') {
            sec_name = "(none)";
        }
        fprintf(args->output_f, 
                "[%2d] %-18s %10s 0x%08x  0x%08x  0x%08x  0x%06x  %-4s %4d %4d %4d\n",
                i,
                sec_name,
                type,
                shdr->sh_addr, 
                shdr->sh_offset, 
                shdr->sh_size,  
                shdr->sh_entsize,
                flag,
                shdr->sh_link,
                shdr->sh_info,
                shdr->sh_addralign);
    }
}
void do_parseSection(elf_args *args)
{
    if(args->is64)
    {   
        section64 sec;
        sec.shstrtab=NULL;
        sec.section_headers=NULL;
        sec.shnum=0;
        sec.shentsize=0;
        do_parseSection64(args,&sec);
        do_PrintSection64(&sec,args);
    }
    else
    {
        section32 sec;
        sec.shstrtab=NULL;
        sec.section_headers=NULL;
        sec.shnum=0;
        sec.shentsize=0;        
        do_parseSection32(args,&sec);
        do_PrintSection32(&sec,args);
    }
    fprintf(args->output_f,"Key to Flags:\nW (write), A (alloc), X (execute), M (merge), S (strings), I (info),L (link order), O (extra OS processing required), G (group), T (TLS),C (compressed), x (unknown), o (OS specific), E (exclude),D (mbind), l (large), p (processor specific)\n");
}