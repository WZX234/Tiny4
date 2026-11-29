#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <windows.h>
#include <stdbool.h>

#define VERSION "1.0.0"  // 版本号
#define RAM_SIZE 256     // RAM 大小
#define ROM_SIZE 4096    // ROM 大小
#define IO_SIZE  32      // I/O 大小

FILE *fp;  // 输入文件指针

//------------------------------------------------ CPU 模拟器数据结构 -----------------------------------------------
// 隐式初始化为 0

int      reg [4]       ;  // 4 个通用寄存器
int      ram [RAM_SIZE];  // 256 个内存单元
int      io  [IO_SIZE] ;  // 32 个 I/O 单元
uint8_t  rom [ROM_SIZE];  // 4096 个 ROM 单元
bool zf, cf;    // 标志位
uint8_t  pc;    // 程序计数器

void read_rom (FILE *fp)         ;
void run         (const uint8_t ins);
void add         (int rd, int rs)   ;
void adc         (int rd, int rs)   ;
void nand        (int rd, int rs)   ;
void xor         (int rd, int rs)   ;
void load        (int ptr, int rd)  ;
void in          (int ptr, int rd)  ;
void store       (int ptr, int rs)  ;
void out         (int ptr, int rd)  ;
void jz          (int imm)          ;
void jc          (int imm)          ;
void ldi         (int rd, int imm)  ;
void print_state (void)             ;

int main(int argc, char *argv[])
{
    //=========================================== 参数解析 =========================================
    // 没有输入文件
    if (argc < 2) {
        fprintf(stderr, "Error: No input file specified\n");
        return 1;
    }
    // 多于一个输入文件
    else if (argc > 2) {
        fprintf(stderr, "Error: Too many arguments\n");
        return 1;
    }
    // 帮助
    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 0;
    }
    // 版本
    else if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0) {
        fprintf(stderr, "%s version %s\n", argv[0], VERSION);
        return 0;
    }
    else if (argv[1][0] == '-') {
        fprintf(stderr, "Error: Unknown option: %s\n", argv[1]);
        return 1;
    }
    // 检查输入文件是否存在
    if (!(fp = fopen(argv[1], "rb"))) {
        fprintf(stderr, "Error: Unable to open input file: %s\n", argv[1]);
        return 1;
    }
    read_rom(fp);
    fclose(fp);
    while(1) {
        print_state();
        run(rom[(io[1] << 8) | pc]);
        Sleep(200);
    }
    return 0;
}

// 读取 ROM 文件
void read_rom(FILE *fp)
{
    for (int i = 0, ch = 0; i < ROM_SIZE; i++)
    {
        ch = fgetc(fp);
        if (ch == EOF)
            break;
        rom[i] = (uint8_t)ch;
    }
}

void print_state(void)
{
    char buf [4096] = {0};
    char tem [2048] = {0};
    strcat(buf, "\033[2J\033[H");
    sprintf(tem, "R0: %1x  R1: %1x  R2: %1x  R3: %1x \n", reg[0], reg[1], reg[2], reg[3]);
    strcat(buf, tem);
    sprintf(tem, "PC: %2x ZF: %1x  CF: %1x  \n", pc, zf, cf);
    strcat(buf, tem);
    strcat(buf, "RAM:\n");
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 32; j++) {
            sprintf(tem, "%1x ", ram[(i << 5) | j] & 0x0F);
            strcat(buf, tem);
        }
        strcat(buf, "\n");
    }
    puts(buf);
}

// ----------------------------------------------- 指令分派 -----------------------------------------------
void run(const uint8_t ins)
{
    // 解析指令
    int opcode = (ins >> 4) & 0x0F;     // 高 4 位操作码
    int r0     = (ins >> 2) & 0x03;     // 中 2 位寄存器
    int r1     = ins & 0x03;            // 低 2 位寄存器
    int l_imm  = (((ins >> 4) & 0x03) << 2) | ((ins >> 0) & 0x03); // 拼接立即数
    int j_imm  = ins & 0x1F;            // 低 4 位立即数
        j_imm  = (j_imm ^ 0x10) - 0x10; // 将立即数转换为有符号数
    
    // 根据操作码执行相应的指令
    switch (opcode)
    {
    case 0x0:  // ADD
        add(r0, r1);
        break;
    case 0x1:  // ADC
        adc(r0, r1);
        break;
    case 0x2:  // NAND
        nand(r0, r1);
        break;
    case 0x3:  // XOR
        xor(r0, r1);
        break;
    case 0x4:  // LOAD
        load(r1, r0);
        break;
    case 0x5:  // IN
        in(r1, r0);
        break;
    case 0x6:  // STORE
        store(r1, r0);
        break;
    case 0x7:  // OUT
    out(r1, r0);
        break;
    case 0x8:
    case 0x9:  // JZ
        jz(j_imm);
        break;
    case 0xA:
    case 0xB:  // JC
        jc(j_imm);
        break;
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:  // LDI
        ldi(r0, l_imm);
        break;
    default:
        fprintf(stderr, "Error: Invalid opcode: 0x%X\n", opcode);
        break;
    }
    pc &= 0xFF; // 保证程序计数器在 0-255 范围内
}

// ------------------------------------------------ CPU 指令实现 -----------------------------------------------
// 执行加法指令
void add(int rd, int rs)
{
    reg[rd] = reg[rd] + reg[rs]; // 执行加法
    cf = (reg[rd] > 0x0F); // 检查是否溢出
    reg[rd] &= 0x0F;       // 保留低 4 位
    zf = ((reg[rd]) == 0); // 检查是否为零
    pc++; // 更新程序计数器
}

// 执行进位加法指令
void adc(int rd, int rs)
{
    reg[rd] = reg[rd] + reg[rs] + 1; // 执行加法
    cf = (reg[rd] > 0x0F); // 检查是否溢出
    reg[rd] &= 0x0F;       // 保留低 4 位
    zf = ((reg[rd]) == 0); // 检查是否为零
    pc++; // 更新程序计数器
}

// 执行 NAND 指令
void nand(int rd, int rs)
{
    reg[rd] = ~(reg[rd] & reg[rs]); // 执行 NAND
    reg[rd] &= 0x0F;                // 保留低 4 位
    zf = ((reg[rd]) == 0);          // 检查是否为零
    pc++; // 更新程序计数器
}

// 执行 XOR 指令
void xor(int rd, int rs)
{
    reg[rd] = reg[rd] ^ reg[rs]; // 执行 XOR
    reg[rd] &= 0x0F;             // 保留低 4 位
    zf = ((reg[rd]) == 0);       // 检查是否为零
    pc++; // 更新程序计数器
}

// 执行 LOAD 指令
void load(int ptr, int rd)
{
    reg[rd] = ram[(io[0] <<4) | reg[ptr]]; // 从内存加载数据到寄存器
    reg[rd] &= 0x0F;
    pc++; // 更新程序计数器
}

// 执行 IN 指令
void in(int ptr, int rd)
{
    reg[rd] = io[reg[ptr]]; // 从 I/O 端口读取数据到寄存器
    reg[rd] &= 0x0F;
    pc++; // 更新程序计数器
}

// 执行 STORE 指令
void store(int ptr, int rs)
{
    ram[(io[0] <<4) | reg[ptr]] = reg[rs]; // 将寄存器数据存储到内存
    pc++; // 更新程序计数器
}

// 执行 OUT 指令
void out(int ptr, int rs)
{
    io[reg[ptr]] = reg[rs]; // 将寄存器数据输出到 I/O 端口
    pc++; // 更新程序计数器
}

// 执行 JZ 指令
void jz(int imm)
{
    if (zf) pc += imm; // 如果零标志位为真，跳转到指定地址
    else    pc ++    ; // 否则继续执行下一条指令
}

// 执行 JC 指令
void jc(int imm)
{
    if (cf) pc += imm; // 如果进位标志位为真，跳转到指定地址
    else    pc ++    ; // 否则继续执行下一条指令
}

// 执行 LDI 指令
void ldi(int rd, int imm)
{
    reg[rd] = imm; // 将立即数加载到寄存器
    reg[rd] &= 0x0F;
    pc++; // 更新程序计数器
}