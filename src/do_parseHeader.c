#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <main.h>
#include <elf.h>
#include <do_parseHeader.h>
#include<parse_header.h>
void do_PrintHeader(elf_header *eh,elf_args *args);
void LoadEndian(elf_header *eh, unsigned char data)
{
    if(data==ELFDATA2LSB)
        eh->data=LSB;
    else if(data==ELFDATA2MSB)
        eh->data=MSB;
    else
    {
        printf("不支持的字节序\n");
        exit(98);
    }
}

void LoadOSABI(elf_header *eh, unsigned char osabi)
{
    switch(osabi)
    {
        case ELFOSABI_NONE:
            eh->osabi=ELFOSABI_STR_NONE;
            break;
        case ELFOSABI_HPUX:
            eh->osabi=ELFOSABI_STR_HPUX;
            break;
        case ELFOSABI_NETBSD:
            eh->osabi=ELFOSABI_STR_NETBSD;
            break;
        case ELFOSABI_GNU:
            eh->osabi=ELFOSABI_STR_GNU;
            break;
        case ELFOSABI_SOLARIS:
            eh->osabi=ELFOSABI_STR_SOLARIS;
            break;
        case ELFOSABI_AIX:
            eh->osabi=ELFOSABI_STR_AIX;
            break;
        case ELFOSABI_IRIX:
            eh->osabi=ELFOSABI_STR_IRIX;
            break;
        case ELFOSABI_FREEBSD:
            eh->osabi=ELFOSABI_STR_FREEBSD;
            break;
        case ELFOSABI_TRU64:
            eh->osabi=ELFOSABI_STR_TRU64;
            break;
        case ELFOSABI_MODESTO:
            eh->osabi=ELFOSABI_STR_MODESTO;
            break;
        case ELFOSABI_OPENBSD:
            eh->osabi=ELFOSABI_STR_OPENBSD;
            break;
        case ELFOSABI_ARM_AEABI:
            eh->osabi=ELFOSABI_STR_ARM_AEABI;
            break;
        case ELFOSABI_ARM:
            eh->osabi=ELFOSABI_STR_ARM;
            break;
        case ELFOSABI_STANDALONE:
            eh->osabi=ELFOSABI_STR_STANDALONE;
            break;
        default:
            eh->osabi="Unknown OS/ABI";
    }
}

void LoadType(elf_header *eh, uint16_t type)
{
    switch(type)
    {
        case ET_NONE:
            eh->type="NONE (No file type)";
            break;
        case ET_REL:
            eh->type=REL;
            break;
        case ET_EXEC:
            eh->type=EXEC;
            break;
        case ET_DYN:
            eh->type=DYN;
            break;
        case ET_CORE:
            eh->type="CORE (Core file)";
            break;
        default:
            eh->type="Unknown type";
    }
}

void LoadHeaders64(Elf64_Ehdr *header,elf_args *args)
{
    if(header==NULL)
    {
        return ;
    }
    elf_header eh;
    eh.Class=CLASS64;
    LoadEndian(&eh,header->e_ident[EI_DATA]);
    eh.version=Version;
    LoadOSABI(&eh,header->e_ident[EI_OSABI]);
    eh.AbiVersion = header->e_ident[EI_ABIVERSION];
    LoadType(&eh,header->e_type);
    
    if(header->e_machine < sizeof(machine)/sizeof(machine[0]))
        eh.machine=machine[header->e_machine];
    else
        eh.machine="Unknown machine";
        
    eh.entry=(void *)(uintptr_t)header->e_entry;
    eh.phoff=(void *)(uintptr_t)header->e_phoff;
    eh.shoff=(void *)(uintptr_t)header->e_shoff;
    eh.phentsize=header->e_phentsize;
    
    if(eh.phentsize <= 0)
    {
        printf("程序头表项大小异常\n");
        exit(98);
    }
    
    eh.Flags=header->e_flags;
    eh.headerSize=header->e_ehsize;
    eh.phnum=header->e_phnum;
    eh.shentsize=header->e_shentsize;
    eh.shnum=header->e_shnum;
    eh.shstrndx=header->e_shstrndx;
    fprintf(args->output_f,"ELF Header:\nMagic:  ");
    for(int i=0;i<16;i++)
    {
        fprintf(args->output_f," %02x",header->e_ident[i]);
    }
    fprintf(args->output_f,"\n");
    do_PrintHeader(&eh,args);
}

void LoadHeaders32(Elf32_Ehdr *header,elf_args *args)
{
    if(header==NULL)
    {
        return ;
    }
    elf_header eh;
    eh.Class=CLASS32;
    LoadEndian(&eh,header->e_ident[EI_DATA]);
    eh.version=Version;
    LoadOSABI(&eh,header->e_ident[EI_OSABI]);
    eh.AbiVersion = header->e_ident[EI_ABIVERSION];
    LoadType(&eh,header->e_type);
    
    if(header->e_machine < sizeof(machine)/sizeof(machine[0]))
        eh.machine=machine[header->e_machine];
    else
        eh.machine="Unknown machine";
        
    eh.entry=(void *)(uintptr_t)header->e_entry;
    eh.phoff=(void *)(uintptr_t)header->e_phoff;
    eh.shoff=(void *)(uintptr_t)header->e_shoff;
    eh.phentsize=header->e_phentsize;
    
    if(eh.phentsize <= 0)
    {
        printf("程序头表项大小异常\n");
        exit(98);
    }
    
    eh.Flags=header->e_flags;
    eh.headerSize=header->e_ehsize;
    eh.phnum=header->e_phnum;
    eh.shentsize=header->e_shentsize;
    eh.shnum=header->e_shnum;
    eh.shstrndx=header->e_shstrndx;
    fprintf(args->output_f,"ELF Header:\nMagic:  ");
    for(int i=0;i<16;i++)
    {
        fprintf(args->output_f," %02x",header->e_ident[i]);
    }
    fprintf(args->output_f,"\n");
    do_PrintHeader(&eh,args);
}

void do_PrintHeader(elf_header *eh,elf_args *args)
{
    fprintf(args->output_f,
    "  Class:                             %s\n"
    "  Data:                              %s\n"
    "  Version:                           %s\n"
    "  OS/ABI:                            %s\n"
    "  ABI Version:                       %d\n"
    "  Type:                              %s\n"
    "  Machine:                           %s\n"
    "  Entry point address:               %p\n"
    "  Start of program headers:          %p (bytes into file)\n"
    "  Start of section headers:          %p (bytes into file)\n"
    "  Flags:                             0x%x\n"
    "  Size of this header:               %u (bytes)\n"
    "  Size of program headers:           %u (bytes)\n"
    "  Number of program headers:         %u\n"
    "  Size of section headers:           %u (bytes)\n"
    "  Number of section headers:         %u\n"
    "  Section header string table index: %u\n",
    eh->Class, eh->data, eh->version, eh->osabi, eh->AbiVersion,
    eh->type, eh->machine, eh->entry, eh->phoff, eh->shoff,
    eh->Flags, eh->headerSize, eh->phentsize, eh->phnum,
    eh->shentsize, eh->shnum, eh->shstrndx);
}

void do_parseHeader(elf_args *args)
{
    if(args==NULL)
    {
        return;
    }
    if(args->is64)
    {
        LoadHeaders64(header64(args),args);
    }
    else
    {
        LoadHeaders32(header32(args),args);
    }
}