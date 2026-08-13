#include "bytecode.h"

/* -------- VM Configuration -------- */
#define STACK_SIZE 1024
#define VAR_SLOTS  256
#define MAX_HEAP_OBJECTS 1024




typedef struct HeapObj {
    int value;
    int marked;
    struct HeapObj *next;
} HeapObj;


typedef struct VM {
    Instr *code;
    int code_size;
    int pc;
    int sp;
    int running;

    HeapObj *stack[STACK_SIZE];
    HeapObj *vars[VAR_SLOTS];

    HeapObj *heap;      /* linked list */
    int heap_top;       /* object count */
} VM;


void vm_init(VM *vm, Instr *code, int code_size);
int vm_step(VM *vm);
void vm_run(VM *vm);
void vm_dump(VM *vm);