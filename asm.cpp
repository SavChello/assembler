#define F_DEBUG
#include "pc.h"

// TODO: naming: maybe labelToAddr ??
int metkToAdr(CPU* cpu) {
    assert_cpu(cpu);
    int i = -1;
    int label_num = 0;
    while(++i < cpu->count_elems) {
        switch ((int)(cpu->byte_cod[i])) {
            case JA:
            case JAE:
            case JB:
            case JBE:
            case JE:
            case JNE:
            case CALL:
            case JMP:
                label_num = (int)cpu->byte_cod[i + 1];
                cpu->byte_cod[i + 1] = cpu->labels[label_num];
                i++;
                break;
            case PUSH:
            case POP:
            case PUSHr:
            case POPm:
            case PUSHm:
                i++;
                break;
        }
    }
    return 0;
}

// NOTE:
// 1. Text assembler file (contains PUSH 1, PUSHr AX, ...)
// 2. Bytecode (array of commands writted as bytes: [100101, 111101])
// 3. Execution: read bytecode and do the corresponding instructions 
// Compilation (assembling): 1->2
// Execution: ./vm bytecode
// Disassembling: 2->1
int byteCode(CPU* cpu) {
    assert_cpu(cpu);
    int i = 0;
    metkToAdr(cpu);

    do {
        #ifdef FLAG_DEBUG
        cpDump(cpu, i);
        #endif

        switch ((int)(cpu->byte_cod[i])) {
            case PUSH:   doPUSH(cpu, &i); break;
            case ADD:    doADD(cpu); break;
            case SUB:    doSUB(cpu); break;
            case DIV:    doDIV(cpu); break;
            case SQRT:   doSQRT(cpu); break;
            case OUT:    doOUT(cpu); break;
            case POP:    doPOP(cpu, &i); break;
            case PUSHr:  doPUSHr(cpu, &i); break;
            case PUSHm:  doPUSHm(cpu, &i); break;
            case POPm:   doPOPm(cpu, &i); break;
            case MUT:    doMUT(cpu); break;
            case MOD:    doMOD(cpu); break;
            case JMP:    doJMP(cpu, &i); break;
            case JA:     doJA(cpu, &i); break;
            case JAE:    doJAE(cpu, &i); break;
            case JB:     doJB(cpu, &i); break;
            case JBE:    doJBE(cpu, &i); break;
            case JE:     doJE(cpu, &i); break;
            case JNE:    doJNE(cpu, &i); break;
            case IN:     doIN(cpu); break;
            case CALL:   doCALL(cpu, &i); break;
            case RET:    doRET(cpu, &i); break;
            case HLT:    return 1;
        }
    } while (++i < cpu->count_elems);
    return 0;
}

void doPUSH  (CPU* cpu, int* i)
{
    stackPush(&cpu->stk, cpu->byte_cod[++(*i)]);
}

void doADD   (CPU* cpu)
{   
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, elem1 + elem2);
}
void doSUB   (CPU* cpu) 
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, elem2 - elem1);
} 
void doDIV   (CPU* cpu)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, elem2 / elem1);
}
void doOUT   (CPU* cpu)
{
    printf(RED "[%0.0lf]\n" DEFAULT, stackPop(&cpu->stk));
}
void doPOP   (CPU* cpu, int* i)
{
    switch ((int)cpu->byte_cod[++(*i)]) {
        case 1: cpu->regs.ax = stackPop(&cpu->stk); break;
        case 2: cpu->regs.bx = stackPop(&cpu->stk); break;
        case 3: cpu->regs.cx = stackPop(&cpu->stk); break;
        case 4: cpu->regs.dx = stackPop(&cpu->stk); break;
    }
}
void doPUSHr (CPU* cpu, int* i)
{
    switch ((int)cpu->byte_cod[++(*i)]) {
        case 1: stackPush(&cpu->stk, cpu->regs.ax); break;
        case 2: stackPush(&cpu->stk, cpu->regs.bx); break;
        case 3: stackPush(&cpu->stk, cpu->regs.cx); break;
        case 4: stackPush(&cpu->stk, cpu->regs.dx); break;
    }
}
void doMUT   (CPU* cpu)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, elem1 * elem2);
}
void doJMP   (CPU* cpu, int* i)
{
    *i = (int)cpu->byte_cod[*i + 1] - 1;
}
void doJA    (CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (elem2 > elem1) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}
void doJAE   (CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (elem2 >= elem1) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}
void doJB    (CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (elem2 < elem1) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}
void doJBE   (CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (elem2 <= elem1) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}
void doJE    (CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (fabs(elem2 - elem1) < eps) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}
void doJNE   (CPU* cpu, int* i)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    if (fabs(elem2 - elem1) > eps) *i = (int)cpu->byte_cod[*i + 1] - 1;
    else (*i)++;
}
void doIN    (CPU* cpu)
{
    stackElem_t elem = 0;
    printf("Type for command [IN]: ");
    scanf("%lf", &elem);
    printf("\n");
    stackPush(&cpu->stk, elem);
}
void doCALL  (CPU* cpu, int* i)
{
    stackPush(&cpu->reverse_go, *i);
    *i = (int)cpu->byte_cod[*i + 1] - 1;
}
void doRET   (CPU* cpu, int* i)
{
    *i = stackPop(&cpu->reverse_go) + 1;
}
void doPUSHm (CPU* cpu, int* i)
{
    switch ((int)cpu->byte_cod[++(*i)]) {
        case 1: stackPush(&cpu->stk, cpu->RAM[(int)cpu->regs.ax]); break;
        case 2: stackPush(&cpu->stk, cpu->RAM[(int)cpu->regs.bx]); break;
        case 3: stackPush(&cpu->stk, cpu->RAM[(int)cpu->regs.cx]); break;
        case 4: stackPush(&cpu->stk, cpu->RAM[(int)cpu->regs.dx]); break;
    }
}
void doPOPm  (CPU* cpu, int* i)
{   
    switch ((int)cpu->byte_cod[++(*i)]) {
        case 1: cpu->RAM[(int)cpu->regs.ax] = stackPop(&cpu->stk); break;
        case 2: cpu->RAM[(int)cpu->regs.bx] = stackPop(&cpu->stk); break;
        case 3: cpu->RAM[(int)cpu->regs.cx] = stackPop(&cpu->stk); break;
        case 4: cpu->RAM[(int)cpu->regs.dx] = stackPop(&cpu->stk); break;
    }
}
void doMOD   (CPU* cpu)
{
    stackElem_t elem1 = stackPop(&cpu->stk);
    stackElem_t elem2 = stackPop(&cpu->stk);
    stackPush(&cpu->stk, fmod(elem2, elem1));
}
void doSQRT  (CPU* cpu)
{
    stackElem_t elem = stackPop(&cpu->stk);
    stackPush(&cpu->stk, sqrt(elem));
}


int cpDump(CPU* cpu, int num) {
    FILE* file = fopen(file_dump, "a");
    fprintf(file, "void Dump (CPU* cpu) {\n");
    fprintf(file, " [Ax] = %lg\n", cpu->regs.ax);
    fprintf(file, " [Bx] = %lg\n", cpu->regs.bx);
    fprintf(file, " [Cx] = %lg\n", cpu->regs.cx);
    fprintf(file, " [Dx] = %lg\n", cpu->regs.dx);

    fprintf(file, "\nlabels:\n");
    for (int i = 0; i < max_labels; i++) fprintf(file, "[%2.0d]", i);

    fprintf(file, "\n");
    for (int i = 0; i < max_labels; i++) fprintf(file, "[%2.d]", cpu->labels[i]);

    fprintf(file, "\nbyteCode:\n[NUMs]:");
    for (int i = 0; i < cpu->count_elems; i++) fprintf(file, "[%3.d]", i);

    fprintf(file, "\n[VALs]:");
    for (int i = 0; i < cpu->count_elems; i++) fprintf(file, "[%3.lf]", cpu->byte_cod[i]);

    fprintf(file, "\n");
    for (int i = 0; i < num * 5 + 7; i++) fprintf(file, " ");

    fprintf(file, " /|\\\n\n stk {\n");
    for (int i = 0; i < cpu->stk.size; i++) fprintf(file, "\t\t*[%d] = %lg\n", i, cpu->stk.info[i]);
    fprintf(file, "\t}\n}\n");

    fclose(file);
    return 0;
}
