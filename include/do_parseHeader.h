#ifndef HEADER_H
#define HEADER_H
#include<elf.h>

#define CLASS32 "ELF32"
#define CLASS64 "ELF64"

#define LSB "2's complement, little endian"
#define MSB "2's complement, big endian"

#define Version "1 (current)"

// ELF OS ABI 对应的描述字符串宏定义
#define ELFOSABI_STR_NONE        "UNIX System V ABI"                  // 对应 ELFOSABI_NONE/ELFOSABI_SYSV
#define ELFOSABI_STR_HPUX        "HP-UX"                              // 对应 ELFOSABI_HPUX
#define ELFOSABI_STR_NETBSD      "NetBSD"                             // 对应 ELFOSABI_NETBSD
#define ELFOSABI_STR_GNU         "Object uses GNU ELF extensions,Linux (Compatibility alias for GNU)"     // 对应 ELFOSABI_GNU_LINUX
#define ELFOSABI_STR_SOLARIS     "Sun Solaris"                        // 对应 ELFOSABI_SOLARIS
#define ELFOSABI_STR_AIX         "IBM AIX"                            // 对应 ELFOSABI_AIX
#define ELFOSABI_STR_IRIX        "SGI Irix"                           // 对应 ELFOSABI_IRIX
#define ELFOSABI_STR_FREEBSD     "FreeBSD"                            // 对应 ELFOSABI_FREEBSD
#define ELFOSABI_STR_TRU64       "Compaq TRU64 UNIX"                  // 对应 ELFOSABI_TRU64
#define ELFOSABI_STR_MODESTO     "Novell Modesto"                     // 对应 ELFOSABI_MODESTO
#define ELFOSABI_STR_OPENBSD     "OpenBSD"                            // 对应 ELFOSABI_OPENBSD
#define ELFOSABI_STR_ARM_AEABI   "ARM EABI"                           // 对应 ELFOSABI_ARM_AEABI
#define ELFOSABI_STR_ARM         "ARM"                                // 对应 ELFOSABI_ARM
#define ELFOSABI_STR_STANDALONE  "Standalone (embedded) application"  // 对应 ELFOSABI_STANDALONE


#define REL "REL(Relocatable file)"
#define EXEC "EXEC(Executable file)"
#define DYN "DYN(Shared object file)"

#include <stddef.h>  // 可选：用于 size_t 等类型（若需遍历数组）

// EM_* 宏对应机器架构描述的完整数组
// 下标 = EM_* 宏的数值，元素 = 对应的机器架构字符串
char *machine[] = {
        /* 0 */ "No machine",                          // EM_NONE
    /* 1 */ "AT&T WE 32100",                      // EM_M32
    /* 2 */ "SUN SPARC",                          // EM_SPARC
    /* 3 */ "Intel 80386",                        // EM_386
    /* 4 */ "Motorola m68k family",               // EM_68K
    /* 5 */ "Motorola m88k family",               // EM_88K
    /* 6 */ "Intel MCU",                          // EM_IAMCU
    /* 7 */ "Intel 80860",                        // EM_860
    /* 8 */ "MIPS R3000 big-endian",              // EM_MIPS
    /* 9 */ "IBM System/370",                     // EM_S370
    /* 10 */ "MIPS R3000 little-endian",          // EM_MIPS_RS3_LE
    /* 11 */ "null",                     // 预留
    /* 12 */ "null",                     // 预留
    /* 13 */ "null",                     // 预留
    /* 14 */ "null",                     // 预留
    /* 15 */ "HPPA",                              // EM_PARISC
    /* 16 */ "null",                     // 预留
    /* 17 */ "Fujitsu VPP500",                    // EM_VPP500
    /* 18 */ "Sun's \"v8plus\"",                  // EM_SPARC32PLUS
    /* 19 */ "Intel 80960",                       // EM_960
    /* 20 */ "PowerPC",                           // EM_PPC
    /* 21 */ "PowerPC 64-bit",                    // EM_PPC64
    /* 22 */ "IBM S390",                          // EM_S390
    /* 23 */ "IBM SPU/SPC",                       // EM_SPU
    /* 24 */ "null",                     // 预留
    /* 25 */ "null",                     // 预留
    /* 26 */ "null",                     // 预留
    /* 27 */ "null",                     // 预留
    /* 28 */ "null",                     // 预留
    /* 29 */ "null",                     // 预留
    /* 30 */ "null",                     // 预留
    /* 31 */ "null",                     // 预留
    /* 32 */ "null",                     // 预留
    /* 33 */ "null",                     // 预留
    /* 34 */ "null",                     // 预留
    /* 35 */ "null",                     // 预留
    /* 36 */ "NEC V800 series",                   // EM_V800
    /* 37 */ "Fujitsu FR20",                      // EM_FR20
    /* 38 */ "TRW RH-32",                         // EM_RH32
    /* 39 */ "Motorola RCE",                      // EM_RCE
    /* 40 */ "ARM",                               // EM_ARM
    /* 41 */ "Digital Alpha",                     // EM_FAKE_ALPHA
    /* 42 */ "Hitachi SH",                        // EM_SH
    /* 43 */ "SPARC v9 64-bit",                   // EM_SPARCV9
    /* 44 */ "Siemens Tricore",                   // EM_TRICORE
    /* 45 */ "Argonaut RISC Core",                // EM_ARC
    /* 46 */ "Hitachi H8/300",                    // EM_H8_300
    /* 47 */ "Hitachi H8/300H",                   // EM_H8_300H
    /* 48 */ "Hitachi H8S",                       // EM_H8S
    /* 49 */ "Hitachi H8/500",                    // EM_H8_500
    /* 50 */ "Intel Merced",                      // EM_IA_64
    /* 51 */ "Stanford MIPS-X",                   // EM_MIPS_X
    /* 52 */ "Motorola Coldfire",                 // EM_COLDFIRE
    /* 53 */ "Motorola M68HC12",                  // EM_68HC12
    /* 54 */ "Fujitsu MMA Multimedia Accelerator",// EM_MMA
    /* 55 */ "Siemens PCP",                       // EM_PCP
    /* 56 */ "Sony nCPU embeeded RISC",           // EM_NCPU
    /* 57 */ "Denso NDR1 microprocessor",         // EM_NDR1
    /* 58 */ "Motorola Start*Core processor",     // EM_STARCORE
    /* 59 */ "Toyota ME16 processor",             // EM_ME16
    /* 60 */ "STMicroelectronic ST100 processor", // EM_ST100
    /* 61 */ "Advanced Logic Corp. Tinyj emb.fam",// EM_TINYJ
    /* 62 */ "AMD x86-64 architecture",           // EM_X86_64
    /* 63 */ "Sony DSP Processor",                // EM_PDSP
    /* 64 */ "Digital PDP-10",                    // EM_PDP10
    /* 65 */ "Digital PDP-11",                    // EM_PDP11
    /* 66 */ "Siemens FX66 microcontroller",      // EM_FX66
    /* 67 */ "STMicroelectronics ST9+ 8/16 mc",   // EM_ST9PLUS
    /* 68 */ "STmicroelectronics ST7 8 bit mc",   // EM_ST7
    /* 69 */ "Motorola MC68HC16 microcontroller", // EM_68HC16
    /* 70 */ "Motorola MC68HC11 microcontroller", // EM_68HC11
    /* 71 */ "Motorola MC68HC08 microcontroller", // EM_68HC08
    /* 72 */ "Motorola MC68HC05 microcontroller", // EM_68HC05
    /* 73 */ "Silicon Graphics SVx",              // EM_SVX
    /* 74 */ "STMicroelectronics ST19 8 bit mc",  // EM_ST19
    /* 75 */ "Digital VAX",                       // EM_VAX
    /* 76 */ "Axis Communications 32-bit emb.proc",// EM_CRIS
    /* 77 */ "Infineon Technologies 32-bit emb.proc",// EM_JAVELIN
    /* 78 */ "Element 14 64-bit DSP Processor",   // EM_FIREPATH
    /* 79 */ "LSI Logic 16-bit DSP Processor",    // EM_ZSP
    /* 80 */ "Donald Knuth's educational 64-bit proc",// EM_MMIX
    /* 81 */ "Harvard University machine-independent object files",// EM_HUANY
    /* 82 */ "SiTera Prism",                      // EM_PRISM
    /* 83 */ "Atmel AVR 8-bit microcontroller",   // EM_AVR
    /* 84 */ "Fujitsu FR30",                      // EM_FR30
    /* 85 */ "Mitsubishi D10V",                   // EM_D10V
    /* 86 */ "Mitsubishi D30V",                   // EM_D30V
    /* 87 */ "NEC v850",                          // EM_V850
    /* 88 */ "Mitsubishi M32R",                   // EM_M32R
    /* 89 */ "Matsushita MN10300",                // EM_MN10300
    /* 90 */ "Matsushita MN10200",                // EM_MN10200
    /* 91 */ "picoJava",                          // EM_PJ
    /* 92 */ "OpenRISC 32-bit embedded processor",// EM_OPENRISC
    /* 93 */ "ARC International ARCompact",       // EM_ARC_COMPACT
    /* 94 */ "Tensilica Xtensa Architecture",     // EM_XTENSA
    /* 95 */ "Alphamosaic VideoCore",             // EM_VIDEOCORE
    /* 96 */ "Thompson Multimedia General Purpose Proc",// EM_TMM_GPP
    /* 97 */ "National Semi. 32000",              // EM_NS32K
    /* 98 */ "Tenor Network TPC",                 // EM_TPC
    /* 99 */ "Trebia SNP 1000",                   // EM_SNP1K
    /* 100 */ "STMicroelectronics ST200",         // EM_ST200
    /* 101 */ "Ubicom IP2xxx",                    // EM_IP2K
    /* 102 */ "MAX processor",                    // EM_MAX
    /* 103 */ "National Semi. CompactRISC",       // EM_CR
    /* 104 */ "Fujitsu F2MC16",                   // EM_F2MC16
    /* 105 */ "Texas Instruments msp430",         // EM_MSP430
    /* 106 */ "Analog Devices Blackfin DSP",      // EM_BLACKFIN
    /* 107 */ "Seiko Epson S1C33 family",         // EM_SE_C33
    /* 108 */ "Sharp embedded microprocessor",    // EM_SEP
    /* 109 */ "Arca RISC",                        // EM_ARCA
    /* 110 */ "PKU-Unity & MPRC Peking Uni. mc series",// EM_UNICORE
    /* 111 */ "eXcess configurable cpu",          // EM_EXCESS
    /* 112 */ "Icera Semi. Deep Execution Processor",// EM_DXP
    /* 113 */ "Altera Nios II",                   // EM_ALTERA_NIOS2
    /* 114 */ "National Semi. CompactRISC CRX",   // EM_CRX
    /* 115 */ "Motorola XGATE",                   // EM_XGATE
    /* 116 */ "Infineon C16x/XC16x",              // EM_C166
    /* 117 */ "Renesas M16C",                     // EM_M16C
    /* 118 */ "Microchip Technology dsPIC30F",    // EM_DSPIC30F
    /* 119 */ "Freescale Communication Engine RISC",// EM_CE
    /* 120 */ "Renesas M32C",                     // EM_M32C
    /* 121 */ "null",                   // 预留
    /* 122 */ "null",                   // 预留
    /* 123 */ "null",                   // 预留
    /* 124 */ "null",                   // 预留
    /* 125 */ "null",                   // 预留
    /* 126 */ "null",                   // 预留
    /* 127 */ "null",                   // 预留
    /* 128 */ "null",                   // 预留
    /* 129 */ "null",                   // 预留
    /* 130 */ "null",                   // 预留
    /* 131 */ "Altium TSK3000",                   // EM_TSK3000
    /* 132 */ "Freescale RS08",                   // EM_RS08
    /* 133 */ "Analog Devices SHARC family",      // EM_SHARC
    /* 134 */ "Cyan Technology eCOG2",            // EM_ECOG2
    /* 135 */ "Sunplus S+core7 RISC",             // EM_SCORE7
    /* 136 */ "New Japan Radio (NJR) 24-bit DSP", // EM_DSP24
    /* 137 */ "Broadcom VideoCore III",           // EM_VIDEOCORE3
    /* 138 */ "RISC for Lattice FPGA",            // EM_LATTICEMICO32
    /* 139 */ "Seiko Epson C17",                  // EM_SE_C17
    /* 140 */ "Texas Instruments TMS320C6000 DSP",// EM_TI_C6000
    /* 141 */ "Texas Instruments TMS320C2000 DSP",// EM_TI_C2000
    /* 142 */ "Texas Instruments TMS320C55x DSP", // EM_TI_C5500
    /* 143 */ "Texas Instruments App. Specific RISC",// EM_TI_ARP32
    /* 144 */ "Texas Instruments Prog. Realtime Unit",// EM_TI_PRU
    /* 145 */ "null",                   // 预留
    /* 146 */ "null",                   // 预留
    /* 147 */ "null",                   // 预留
    /* 148 */ "null",                   // 预留
    /* 149 */ "null",                   // 预留
    /* 150 */ "null",                   // 预留
    /* 151 */ "null",                   // 预留
    /* 152 */ "null",                   // 预留
    /* 153 */ "null",                   // 预留
    /* 154 */ "null",                   // 预留
    /* 155 */ "null",                   // 预留
    /* 156 */ "null",                   // 预留
    /* 157 */ "null",                   // 预留
    /* 158 */ "null",                   // 预留
    /* 159 */ "null",                   // 预留
    /* 160 */ "STMicroelectronics 64bit VLIW DSP", // EM_MMDSP_PLUS
    /* 161 */ "Cypress M8C",                      // EM_CYPRESS_M8C
    /* 162 */ "Renesas R32C",                     // EM_R32C
    /* 163 */ "NXP Semi. TriMedia",               // EM_TRIMEDIA
    /* 164 */ "QUALCOMM DSP6",                    // EM_QDSP6
    /* 165 */ "Intel 8051 and variants",          // EM_8051
    /* 166 */ "STMicroelectronics STxP7x",        // EM_STXP7X
    /* 167 */ "Andes Tech. compact code emb. RISC",// EM_NDS32
    /* 168 */ "Cyan Technology eCOG1X",           // EM_ECOG1X
    /* 169 */ "Dallas Semi. MAXQ30 mc",           // EM_MAXQ30
    /* 170 */ "New Japan Radio (NJR) 16-bit DSP", // EM_XIMO16
    /* 171 */ "M2000 Reconfigurable RISC",        // EM_MANIK
    /* 172 */ "Cray NV2 vector architecture",     // EM_CRAYNV2
    /* 173 */ "Renesas RX",                       // EM_RX
    /* 174 */ "Imagination Tech. META",           // EM_METAG
    /* 175 */ "MCST Elbrus",                      // EM_MCST_ELBRUS
    /* 176 */ "Cyan Technology eCOG16",           // EM_ECOG16
    /* 177 */ "National Semi. CompactRISC CR16",  // EM_CR16
    /* 178 */ "Freescale Extended Time Processing Unit",
        /* 178 */ "Freescale Extended Time Processing Unit", // EM_ETPU
    /* 179 */ "Infineon Tech. SLE9X",                   // EM_SLE9X
    /* 180 */ "Intel L10M",                             // EM_L10M
    /* 181 */ "Intel K10M",                             // EM_K10M
    /* 182 */ "null",                         // 预留
    /* 183 */ "ARM AARCH64",                            // EM_AARCH64
    /* 184 */ "null",                         // 预留
    /* 185 */ "Amtel 32-bit microprocessor",            // EM_AVR32
    /* 186 */ "STMicroelectronics STM8",                // EM_STM8
    /* 187 */ "Tilera TILE64",                          // EM_TILE64
    /* 188 */ "Tilera TILEPro",                         // EM_TILEPRO
    /* 189 */ "Xilinx MicroBlaze",                      // EM_MICROBLAZE
    /* 190 */ "NVIDIA CUDA",                            // EM_CUDA
    /* 191 */ "Tilera TILE-Gx",                         // EM_TILEGX
    /* 192 */ "CloudShield",                            // EM_CLOUDSHIELD
    /* 193 */ "KIPO-KAIST Core-A 1st gen.",             // EM_COREA_1ST
    /* 194 */ "KIPO-KAIST Core-A 2nd gen.",             // EM_COREA_2ND
    /* 195 */ "Synopsys ARCv2 ISA",                     // EM_ARCV2
    /* 196 */ "Open8 RISC",                             // EM_OPEN8
    /* 197 */ "Renesas RL78",                           // EM_RL78
    /* 198 */ "Broadcom VideoCore V",                   // EM_VIDEOCORE5
    /* 199 */ "Renesas 78KOR",                          // EM_78KOR
    /* 200 */ "Freescale 56800EX DSC",                  // EM_56800EX
    /* 201 */ "Beyond BA1",                             // EM_BA1
    /* 202 */ "Beyond BA2",                             // EM_BA2
    /* 203 */ "XMOS xCORE",                             // EM_XCORE
    /* 204 */ "Microchip 8-bit PIC(r)",                  // EM_MCHP_PIC
    /* 205 */ "Intel Graphics Technology",              // EM_INTELGT
    /* 206 */ "null",                         // 预留
    /* 207 */ "null",                         // 预留
    /* 208 */ "null",                         // 预留
    /* 209 */ "null",                         // 预留
    /* 210 */ "KM211 KM32",                             // EM_KM32
    /* 211 */ "KM211 KMX32",                            // EM_KMX32
    /* 212 */ "KM211 KMX16",                            // EM_EMX16
    /* 213 */ "KM211 KMX8",                             // EM_EMX8
    /* 214 */ "KM211 KVARC",                            // EM_KVARC
    /* 215 */ "Paneve CDP",                             // EM_CDP
    /* 216 */ "Cognitive Smart Memory Processor",       // EM_COGE
    /* 217 */ "Bluechip CoolEngine",                    // EM_COOL
    /* 218 */ "Nanoradio Optimized RISC",               // EM_NORC
    /* 219 */ "CSR Kalimba",                            // EM_CSR_KALIMBA
    /* 220 */ "Zilog Z80",                              // EM_Z80
    /* 221 */ "Controls and Data Services VISIUMcore",  // EM_VISIUM
    /* 222 */ "FTDI Chip FT32",                         // EM_FT32
    /* 223 */ "Moxie processor",                        // EM_MOXIE
    /* 224 */ "AMD GPU",                                // EM_AMDGPU
    /* 225 */ "null",                         // 预留
    /* 226 */ "null",                         // 预留
    /* 227 */ "null",                         // 预留
    /* 228 */ "null",                         // 预留
    /* 229 */ "null",                         // 预留
    /* 230 */ "null",                         // 预留
    /* 231 */ "null",                         // 预留
    /* 232 */ "null",                         // 预留
    /* 233 */ "null",                         // 预留
    /* 234 */ "null",                         // 预留
    /* 235 */ "null",                         // 预留
    /* 236 */ "null",                         // 预留
    /* 237 */ "null",                         // 预留
    /* 238 */ "null",                         // 预留
    /* 239 */ "null",                         // 预留
    /* 240 */ "null",                         // 预留
    /* 241 */ "null",                         // 预留
    /* 242 */ "null",                         // 预留
    /* 243 */ "RISC-V",                                 // EM_RISCV
    /* 244 */ "null",                         // 预留
    /* 245 */ "null",                         // 预留
    /* 246 */ "null",                         // 预留
    /* 247 */ "Linux BPF -- in-kernel virtual machine",  // EM_BPF
    /* 248 */ "null",                         // 预留
    /* 249 */ "null",                         // 预留
    /* 250 */ "null",                         // 预留
    /* 251 */ "null",                         // 预留
    /* 252 */ "C-SKY",                                  // EM_CSKY
    /* 253 */ "Number of defined types (EM_NUM)"        // EM_NUM
};
#endif