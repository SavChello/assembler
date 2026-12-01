// FIXME: compilation error
// g++ -o vm -DFLAG_DEBUG disasm.cpp asm.cpp vm.cpp  - красивый дамп всего
// g++ -o vm stacks.cpp disasm.cpp asm.cpp vm.cpp              - нет дебага
#pragma once
#include "stack.h"

// FIXME: enum mangling
enum funcs {
    HLT   = 0,   // выключение
    PUSH  = 1,   // добавление в стек
    ADD   = 2,   // сложение
    SUB   = 3,   // вычитание
    DIV   = 4,   // деление
    OUT   = 5,   // вывод значения
    POP   = 6,   // регистровое заполнение
    PUSHr = 7,   // передача по регистру
    MUT   = 8,   // умножение
    JMP   = 9,   // переход по метке
    JA    = 10,  // переход если больше
    JAE   = 11,  // переход если больше равно
    JB    = 12,  // переход если меньше
    JBE   = 13,  // переход если меньше равно
    JE    = 14,  // переход если равно
    JNE   = 15,  // переход если не равно
    LAB   = 16,  // :метка
    IN    = 17,  // ввод с клавиатуры в стек
    CALL  = 18,  // вызов функции
    RET   = 19,  // выход из функции
    PUSHm = 20,
    POPm  = 21,
    MOD   = 22,
    SQRT  = 23
};

// FIXME: enum mangling
enum registrs {
    AX = 1,
    BX = 2,
    CX = 3,
    DX = 4
};

struct registr_t {
    stackElem_t ax;
    stackElem_t bx;
    stackElem_t cx;
    stackElem_t dx;
};

// FIXME: use UPPERCASE for consts
const int count_elem_stk = 10;
const int count_labels = 5;
const int max_labels = 10;
const int max_ram = 100;

// TODO: naming: maybe SPU - soft processor unit, not central
struct CPU {
    stacks_t stk;
    
    stacks_t reverse_go;
    stackElem_t* byte_cod;
    stackElem_t RAM[max_ram];
    registr_t regs;

    int labels[max_labels];
    int count_elems;
};

// TODO: declare define in cpp
#define REDIRECT_ADR(num) do { *(cpu->byte_cod) = (num); (cpu->byte_cod)++; (*count)++; } while(0)
#define RED               "\033[31m"
#define DEFAULT           "\033[0m"

const char* const file_dump = "log.txt";



int    asmToByte(char* str_code, CPU* cpu, int* count);
int    byteCode(CPU* cpu);
int    initCPU(CPU* cpu, char* text_buffer);
void   destructCPU(CPU* cpu);
void   assert_cpu(CPU* cpu);
void   printCircle(CPU* cpu);
int    cutIndexAsm(CPU* cpu, char* buffer, size_t count_chars);
int    countEnters(char* buffer, size_t count_chars);
size_t readFile(char* filename, char** buffer);
int    cpDump(CPU* cpu, int num);
int    metkToAdr(CPU* cpu);
// TODO: 'do*' functions may be made static
void   doPUSH  (CPU* cpu, int* i);
void   doADD   (CPU* cpu);
void   doSUB   (CPU* cpu);
void   doDIV   (CPU* cpu);
void   doOUT   (CPU* cpu);
void   doPOP   (CPU* cpu, int* i);
void   doPUSHr (CPU* cpu, int* i);
void   doMUT   (CPU* cpu);
void   doJMP   (CPU* cpu, int* i);
void   doJA    (CPU* cpu, int* i);
void   doJAE   (CPU* cpu, int* i);
void   doJB    (CPU* cpu, int* i);
void   doJBE   (CPU* cpu, int* i);
void   doJE    (CPU* cpu, int* i);
void   doJNE   (CPU* cpu, int* i);
void   doIN    (CPU* cpu);
void   doCALL  (CPU* cpu, int* i);
void   doRET   (CPU* cpu, int* i);
void   doPUSHm (CPU* cpu, int* i);
void   doPOPm  (CPU* cpu, int* i);
void   doMOD   (CPU* cpu);
void   doSQRT  (CPU* cpu);
