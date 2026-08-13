#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "../include/bytecode.h"


static void bc_init(Bytecode *bc) {
    bc->capacity = 128;
    bc->size = 0;
    bc->code = malloc(sizeof(Instr) * bc->capacity);
}

static int bc_emit(Bytecode *bc, OpCode op, int operand) {
    if (bc->size >= bc->capacity) {
        bc->capacity *= 2;
        bc->code = realloc(bc->code, sizeof(Instr) * bc->capacity);
    }
    bc->code[bc->size] = (Instr){op, operand};
    //printf("Done in bc_emit\n");
    return bc->size++;
}

static void bc_patch(Bytecode *bc, int at, int value) {
    bc->code[at].operand = value;
}

/* -------- Symbol Table (simple) -------- */
typedef struct Sym {
    char *name;
    int slot;
    struct Sym *next;
} Sym;

static Sym *symtab = NULL;
static int next_slot = 0;

static int sym_lookup(const char *name) {
    for (Sym *s = symtab; s; s = s->next)
        if (strcmp(s->name, name) == 0)
            return s->slot;
    Sym *n = malloc(sizeof(Sym));
    n->name = strdup(name);
    n->slot = next_slot++;
    n->next = symtab;
    symtab = n;
    //printf("Done in sym lookup\n");
    return n->slot;
}

/* -------- Code Generation -------- */

static void gen_expr(ASTNode *n, Bytecode *bc) {
    switch (n->type) {
    case AST_INT:{
        bc_emit(bc, BC_PUSH_INT, n->int_value);
        break;
    }
    case AST_IDENT: {
        bc_emit(bc, BC_LOAD, sym_lookup(n->ident));
        break;
    }
    case AST_BINOP: {
        gen_expr(n->binop.left, bc);
        gen_expr(n->binop.right, bc);
        switch (n->binop.op) {
        case OP_ADD: bc_emit(bc, BC_ADD, 0); break;
        case OP_SUB: bc_emit(bc, BC_SUB, 0); break;
        case OP_MUL: bc_emit(bc, BC_MUL, 0); break;
        case OP_DIV: bc_emit(bc, BC_DIV, 0); break;
        case OP_EQ:  bc_emit(bc, BC_EQ, 0); break;
        case OP_NEQ: bc_emit(bc, BC_NEQ, 0); break;
        case OP_LT:  bc_emit(bc, BC_LT, 0); break;
        case OP_GT:  bc_emit(bc, BC_GT, 0); break;
        case OP_LE:  bc_emit(bc, BC_LE, 0); break;
        case OP_GE:  bc_emit(bc, BC_GE, 0); break;
        }
        break;
    }
    default:
        break;
    }
}

static void gen(ASTNode *n, Bytecode *bc) {
    int jmp1, jmp2;
    switch (n->type) {
    case AST_VAR_DECL:
        if (n->var_decl.init) {
            gen_expr(n->var_decl.init, bc);
            bc_emit(bc, BC_STORE, sym_lookup(n->var_decl.name));
        }
        break;
    case AST_ASSIGN:
        gen_expr(n->assign.value, bc);
        bc_emit(bc, BC_STORE, sym_lookup(n->assign.name));
        break;
    case AST_IF:
        gen_expr(n->if_stmt.cond, bc);
        jmp1 = bc_emit(bc, BC_JMP_IF_FALSE, -1);
        gen(n->if_stmt.then_branch, bc);
        jmp2 = bc_emit(bc, BC_JMP, -1);
        bc_patch(bc, jmp1, bc->size);
        if (n->if_stmt.else_branch)
            gen(n->if_stmt.else_branch, bc);
        bc_patch(bc, jmp2, bc->size);
        break;
    case AST_WHILE:
        jmp1 = bc->size;
        gen_expr(n->while_stmt.cond, bc);
        jmp2 = bc_emit(bc, BC_JMP_IF_FALSE, -1);
        gen(n->while_stmt.body, bc);
        bc_emit(bc, BC_JMP, jmp1);
        bc_patch(bc, jmp2, bc->size);
        break;
    case AST_BLOCK:
    case AST_PROGRAM:
        for (int i = 0; i < n->block.count; i++)
            gen(n->block.statements[i], bc);
        break;
    default:
        gen_expr(n, bc);
        break;
    }
}

/* -------- Entry Point -------- */
Bytecode *compile_ast(ASTNode *root) {
    Bytecode *bc = malloc(sizeof(Bytecode));
    bc_init(bc);
    gen(root, bc);
    bc_emit(bc, BC_HALT, 0);
    return bc;
}
