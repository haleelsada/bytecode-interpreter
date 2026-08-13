#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/vm.h"

/* -------- VM Debugger State -------- */
#define MAX_BREAKPOINTS 64

static int breakpoints[MAX_BREAKPOINTS];
static int bp_count = 0;

static VM *dbg_vm = NULL;

/* -------- Breakpoint Helpers -------- */
static int is_breakpoint(int pc) {
    for (int i = 0; i < bp_count; i++)
        if (breakpoints[i] == pc)
            return 1;
    return 0;
}

static void add_breakpoint(int pc) {
    if (bp_count >= MAX_BREAKPOINTS) {
        printf("No free breakpoint slots\n");
        return;
    }
    breakpoints[bp_count++] = pc;
    printf("Breakpoint set at instruction %d\n", pc);
}

static void remove_breakpoint(int pc) {
    for (int i = 0; i < bp_count; i++) {
        if (breakpoints[i] == pc) {
            breakpoints[i] = breakpoints[--bp_count];
            printf("Breakpoint removed at %d\n", pc);
            return;
        }
    }
    printf("No breakpoint at %d\n", pc);
}

/* -------- Debug Actions -------- */
static void dump_vm_state() {
    vm_dump(dbg_vm);
}

static void step_vm() {
    if (!dbg_vm->running) {
        printf("Program already terminated\n");
        return;
    }
    vm_step(dbg_vm);
    dump_vm_state();
}

static void continue_vm() {
    while (dbg_vm->running) {
        if (is_breakpoint(dbg_vm->pc)) {
            printf("Hit breakpoint at instruction %d\n", dbg_vm->pc);
            dump_vm_state();
            return;
        }
        vm_step(dbg_vm);
    }
    printf("Program terminated\n");
}

/* -------- Debugger Loop -------- */
static void debugger_loop() {
    char line[128];

    /* Commands:
       regs        - dump VM state
       s           - step one instruction
       c           - continue until breakpoint / halt
       bp <pc>     - set breakpoint at instruction index
       rbp <pc>    - remove breakpoint
       quit        - exit debugger
    */

    while (1) {
        printf("(vm-dbg) ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin))
            continue;

        if (strncmp(line, "regs", 4) == 0)
            dump_vm_state();

        else if (strncmp(line, "s", 1) == 0)
            step_vm();

        else if (strncmp(line, "c", 1) == 0)
            continue_vm();

        else if (strncmp(line, "bp ", 3) == 0) {
            int pc = atoi(line + 3);
            add_breakpoint(pc);
        }

        else if (strncmp(line, "rbp ", 4) == 0) {
            int pc = atoi(line + 4);
            remove_breakpoint(pc);
        }

        else if (strncmp(line, "quit", 4) == 0)
            break;

        else
            printf("Commands: regs | s | c | bp <pc> | rbp <pc> | quit\n");
    }
}

/* -------- Shell Entry Point -------- */
int start_debugger_vm(VM *vm) {
    dbg_vm = vm;
    printf("VM debugger attached (PC=%d)\n", vm->pc);
    debugger_loop();
    return 0;
}
