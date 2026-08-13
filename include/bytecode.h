#include "../include/ast.h"

/* -------- Bytecode Instruction Set -------- */
typedef enum {
    BC_PUSH_INT,
    BC_LOAD,
    BC_STORE,
    BC_ADD, BC_SUB, BC_MUL, BC_DIV,
    BC_EQ, BC_NEQ, BC_LT, BC_GT, BC_LE, BC_GE,
    BC_JMP,
    BC_JMP_IF_FALSE,
    BC_NOP,
    BC_HALT
} OpCode;

/* -------- Instruction -------- */
typedef struct {
    OpCode op;
    int operand;
} Instr;

/* -------- Bytecode Buffer -------- */
typedef struct {
    Instr *code;
    int size;
    int capacity;
} Bytecode;

Bytecode *compile_ast(ASTNode *root);
