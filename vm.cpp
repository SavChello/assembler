#include "pc.h"



int main(int argc, char* argv[]) {
    if (argc < 2) return printf("type smth please\n");

    CPU cpu;
    initCPU(&cpu, argv[1]);
    byteCode(&cpu);

    // FIXME: what ??? What is this stub needed for?
    if (strcmp(argv[1], "vdm.asm") == 0) printCircle(&cpu);

    destructCPU(&cpu);
}


// FIXME: assert, errors handling
int initCPU(CPU* cpu, char* text_buffer) {
    assert_cpu(cpu);

    #ifdef FLAG_DEBUG
    FILE* file = fopen(FILE_OUT, "w");
    fclose(file);
    #endif

    char* buffer;
    size_t count_chars = readFile(text_buffer, &buffer);
    memset(cpu->labels, -1, sizeof(cpu->labels));
    cpu->byte_cod = (stackElem_t*)calloc(1, (countEnters(buffer, count_chars)) * sizeof(stackElem_t) * 2);
    memset(cpu->RAM, 0, sizeof(cpu->RAM));
    if (!cpu->byte_cod) return 0;

    cpu->count_elems = cutIndexAsm(cpu, buffer, count_chars);
    STACK_INIT(cpu->stk, count_elem_stk);
    STACK_INIT(cpu->reverse_go, count_labels);
    cpu->regs.ax = 0;
    cpu->regs.bx = 0;
    cpu->regs.cx = 0;
    cpu->regs.dx = 0;

    free(buffer);
    assert_cpu(cpu);
    return 0;
}

// TODO: hmmm, maybe just use assert() instead of assert_cpu
void assert_cpu(CPU* cpu) {
    assert(cpu); 
    //assert(stackVerify(&cpu->stk) == ALL_OK);
    //assert(stackVerify(&cpu->reverse_go) == ALL_OK);
}

void destructCPU(CPU* cpu) {
    assert_cpu(cpu);
    // FIXME: assert_cpu and then if(cpu == NULL) { ... }
    // I think assert can be removed
    if (cpu == NULL) return;

    stackDestruct(&(cpu->stk));
    stackDestruct(&(cpu->reverse_go));
    if (cpu->byte_cod != NULL) {
        free(cpu->byte_cod);
        cpu->byte_cod = NULL;
    }
}

void printCircle(CPU* cpu) { 
	// TODO: assert
    for (int i = 0; i < cpu->regs.dx; i++) { 
        for (int j = 0; j < cpu->regs.dx; j++) { 
            if (cpu->RAM[i * (int)cpu->regs.dx + j] == 1) printf("#"); 
            else printf("."); 
        } 
        printf("\n"); 
    } 
} 


int cutIndexAsm(CPU* cpu, char* buffer, size_t count_chars) {
	// FIXME: assert(buffer)
    assert_cpu(cpu);
    char* start_line = buffer;
    int count = 0;
    for (size_t i = 0; i < count_chars; i++) {

        if (buffer[i] == '\r')
            buffer[i] = '\0';

        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            if (*start_line != '\0')
                asmToByte(start_line, cpu, &count);

            start_line = &buffer[i + 1];
        }
    }
    cpu->byte_cod -= count;
    return count;
}



int countEnters(char* buffer, size_t count_chars) {
	// FIXME: assert
    int count_strs = 0;

    for (size_t i = 0; i < count_chars; i++) {
        if (buffer[i] == '\n')
            count_strs++;
    }
    return count_strs * 2;
}


size_t readFile(char* filename, char** buffer) {
	// FIXME: assert
    FILE* file = fopen(filename, "rb");
    if (file == NULL)
        return 0; // FIXME: returning 0 means that there is no error
		  // return 1 or something != 0 to indicate that error
		  // occures

    struct stat file_info;
    fstat(fileno(file), &file_info);

    *buffer = (char *)malloc((size_t)(file_info.st_size) + 1);
    size_t count_elems = fread(*buffer, 1, (size_t)(file_info.st_size), file);
    (*buffer)[count_elems] = '\0';
    fclose(file);

    return count_elems;
}
