#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/vm.h"

// static HeapObj* vm_new_object(VM *vm, int value) {
//     if (vm->heap_top >= MAX_HEAP_OBJECTS) {
//         printf("VM ERROR: heap exhausted\n");
//         exit(1);
//     }

//     HeapObj* ref = vm->heap_top++;
//     vm->heap[ref].value  = value;
//     vm->heap[ref].marked = 0;
//     vm->heap[ref].alive  = 1;

//     return ref;
// }

static HeapObj *vm_new_object(VM *vm, int value) {
    
    if (vm->heap_top >= MAX_HEAP_OBJECTS) {
        printf("VM ERROR: heap exhausted\n");
        exit(1);
    }
    
    HeapObj *obj = malloc(sizeof(HeapObj));

    obj->value  = value;
    obj->marked = 0;
    obj->next   = vm->heap;

    vm->heap = obj;
    vm->heap_top++;

    return obj;
}

// HeapObj *vm_alloc(VM *vm, int value) {
//     HeapObj *obj = malloc(sizeof(HeapObj));
//     obj->value = value;
//     obj->marked = 0;
//     obj->next = vm->heap;

//     vm->heap = obj;
//     vm->heap_top++;
//     return obj;
// }

/* -------- VM API (Shell-facing) -------- */
void vm_init(VM *vm, Instr *code, int code_size) {
    vm->code = code;
    vm->code_size = code_size;
    vm->pc = 0;
    vm->sp = 0;
    vm->running = 1;

    for (int i = 0; i < VAR_SLOTS; i++)
        vm->vars[i] = NULL;
}

int vm_step(VM *vm) {
    if (!vm->running || vm->pc < 0 || vm->pc >= vm->code_size)
        return 0;

    Instr in = vm->code[vm->pc++];
    //printf("Opcode: %d\n",in.op);

    switch (in.op) {
    case BC_PUSH_INT: {
        HeapObj *obj = vm_new_object(vm, in.operand);
        vm->stack[vm->sp++] = obj;
        break;
    }

    case BC_LOAD:{
        vm->stack[vm->sp++] = vm->vars[in.operand];
        break;
    }

    case BC_STORE:{
        vm->vars[in.operand] = vm->stack[--vm->sp];
        break;
    }

    case BC_ADD: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value + b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_SUB: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value - b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_MUL: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value * b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_DIV: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value / b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_EQ: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value == b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_NEQ: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value != b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_LT: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value < b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_GT: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value > b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_LE: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value <= b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_GE: {
        HeapObj* b = vm->stack[--vm->sp];
        HeapObj* a = vm->stack[--vm->sp];

        HeapObj* r = vm_new_object(vm, a->value >= b->value);
        vm->stack[vm->sp++] = r;
        break;
    }

    case BC_JMP: {
        vm->pc = in.operand;
        break;
    }

    case BC_JMP_IF_FALSE: {
        HeapObj *cond = vm->stack[--vm->sp];
        if (cond->value == 0)
            vm->pc = in.operand;
        break;
    }

    case BC_NOP:
        break;

    case BC_HALT: {
        vm->running = 0;
        break;
    }
}

    return vm->running;
}

void vm_run(VM *vm) {
    while (vm->running)
        vm->running = vm_step(vm);
}

static void gc_mark_obj(HeapObj *obj) {
    if (!obj || obj->marked) return;
    obj->marked = 1;
}

static void gc_mark(VM *vm) {
    for (int i = 0; i < vm->sp; i++) {
        if (vm->stack[i])
            vm->stack[i]->marked = 1;
    }

    for (int i = 0; i < VAR_SLOTS; i++) {
        if (vm->vars[i])
            vm->vars[i]->marked = 1;
    }
}

static int gc_sweep(VM *vm) {
    HeapObj **obj = &vm->heap;
    int freed = 0;

    while (*obj) {
        if (!(*obj)->marked) {
            HeapObj *dead = *obj;
            *obj = dead->next;
            free(dead);
            freed++;
            vm->heap_top--;
        } else {
            (*obj)->marked = 0;
            obj = &(*obj)->next;
        }
    }
    return freed;
}

/* -------- Debug helpers for mini-shell -------- */
void vm_dump(VM *vm) {
    printf("========== VM DUMP ==========\n");

    /* Control state */
    printf("PC: %d\n", vm->pc);
    printf("SP: %d\n", vm->sp);

    /* Stack dump */
    printf("\n-- Operand Stack --\n");
    if (vm->sp == 0) {
        printf("  <empty>\n");
    } else {
        for (int i = 0; i < vm->sp; i++) {
            HeapObj *obj = vm->stack[i];
            if (obj) {
                printf("  [%02d] %p  value=%d  marked=%d\n",
                       i, (void *)obj, obj->value, obj->marked);
            } else {
                printf("  [%02d] NULL\n", i);
            }
        }
    }

    /* Variable dump */
    printf("\n-- Variables --\n");
    int empty = 1;
    for (int i = 0; i < VAR_SLOTS; i++) {
        HeapObj *obj = vm->vars[i];
        if (obj) {
            empty = 0;
            printf("  var[%02d] %p  value=%d  marked=%d\n",
                   i, (void *)obj, obj->value, obj->marked);
        }
    }
    if (empty) {
        printf("  <all variables NULL>\n");
    }

    /* Heap summary */
    printf("\n-- Heap Summary --\n");
    printf("  Total objects allocated: %d\n", vm->heap_top);

    printf("================================\n");
}

int vm_gc(VM *vm) {
    int before = vm->heap_top;
    gc_mark(vm);
    int freed = gc_sweep(vm);
    return freed;
}

void vm_report_leaks(VM *vm) {
    if (vm->heap_top == 0) {
        printf("GC: no leaks detected\n");
        return;
    }

    printf("GC WARNING: %d heap objects leaked\n", vm->heap_top);
    HeapObj *o = vm->heap;
    while (o) {
        printf("  leaked object @%p value=%d\n", (void*)o, o->value);
        o = o->next;
    }
}