#include "../include/ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *fptr;
#define FILE_PATH "./program.ast"

static const char *op_to_str(Operator op) {
    switch (op) {
        case OP_ADD: return "+";
        case OP_SUB: return "-";
        case OP_MUL: return "*";
        case OP_DIV: return "/";
        case OP_EQ:  return "==";
        case OP_NEQ: return "!=";
        case OP_LT:  return "<";
        case OP_GT:  return ">";
        case OP_LE:  return "<=";
        case OP_GE:  return ">=";
        default:     return "?";
    }
}

char* symtab[100];
int symcount = 0;

int lookup(char *name) {
    for (int i = 0; i < symcount; i++)
        if (strcmp(symtab[i], name) == 0)
            return i;
    return -1;
}

/* -------- Utility -------- */
static ASTNode *new_node(ASTNodeType type) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = type;
    return n;
}

/* -------- Constructors -------- */
ASTNode *ast_int(int value) {
    ASTNode *n = new_node(AST_INT);
    n->int_value = value;
    return n;
}

ASTNode *ast_ident(char *name) {
    ASTNode *n = new_node(AST_IDENT);
    n->ident = name;
    return n;
}

ASTNode *ast_binop(Operator op, ASTNode *l, ASTNode *r) {
    ASTNode *n = new_node(AST_BINOP);
    n->binop.op = op;
    n->binop.left = l;
    n->binop.right = r;
    return n;
}

ASTNode *ast_unaryop(Operator op, ASTNode *expr) {
    ASTNode *n = new_node(AST_UNARYOP);
    n->unaryop.op = op;
    n->unaryop.expr = expr;
    return n;
}

ASTNode *ast_var_decl(char *name, ASTNode *init) {
    ASTNode *n = new_node(AST_VAR_DECL);
    n->var_decl.name = name;
    n->var_decl.init = init;
    return n;
}

ASTNode *ast_assign(char *name, ASTNode *value) {
    ASTNode *n = new_node(AST_ASSIGN);
    n->assign.name = name;
    n->assign.value = value;
    return n;
}

ASTNode *ast_if(ASTNode *cond, ASTNode *t, ASTNode *e) {
    ASTNode *n = new_node(AST_IF);
    n->if_stmt.cond = cond;
    n->if_stmt.then_branch = t;
    n->if_stmt.else_branch = e;
    return n;
}

ASTNode *ast_while(ASTNode *cond, ASTNode *body) {
    ASTNode *n = new_node(AST_WHILE);
    n->while_stmt.cond = cond;
    n->while_stmt.body = body;
    return n;
}

ASTNode *ast_block(void) {
    ASTNode *n = new_node(AST_BLOCK);
    n->block.statements = NULL;
    n->block.count = 0;
    return n;
}

void ast_block_add(ASTNode *block, ASTNode *stmt) {
    block->block.statements =
        realloc(block->block.statements,
                sizeof(ASTNode *) * (block->block.count + 1));
    block->block.statements[block->block.count++] = stmt;
}



static void indent(int n) {
    fptr = fopen(FILE_PATH, "a+");
    for (int i = 0; i < n; i++)
        fprintf(fptr,"  ");
    
    fclose(fptr);
}

void ast_print(ASTNode *n, int depth) {
    if (!n) return;

    indent(depth);

    switch (n->type) {

    case AST_BLOCK:
        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"BLOCK\n");
        fclose(fptr);

        for (int i = 0; i < n->block.count; i++)
            ast_print(n->block.statements[i], depth + 1);
        break;

    case AST_VAR_DECL:
        if (lookup(n->var_decl.name) >= 0) {
                    printf("Error: redeclaration of %s\n", n->var_decl.name);
                    exit(1);
        }
        symtab[symcount] = n->var_decl.name;
        symcount++;

        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"VAR_DECL name=%s\n", n->var_decl.name);
        fclose(fptr);

        if (n->var_decl.init){
            ast_print(n->var_decl.init, depth + 1);
        }
        break;

    case AST_ASSIGN:
        int i = lookup(n->assign.name);
        if (i < 0) {
            printf("Error: assignment to undeclared %s\n", n->assign.name);
            exit(1);
        }

        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"ASSIGN name=%s\n", n->assign.name);
        fclose(fptr);
        
        ast_print(n->assign.value, depth + 1);
        break;

    case AST_IF:
        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"IF\n");
        fclose(fptr);

        indent(depth + 1); 
        
        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"COND:\n");
        fclose(fptr);

        ast_print(n->if_stmt.cond, depth + 2);

        indent(depth + 1); 

        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"THEN:\n");
        fclose(fptr);

        ast_print(n->if_stmt.then_branch, depth + 2);

        if (n->if_stmt.else_branch) {
            indent(depth + 1);
            
            fptr = fopen(FILE_PATH, "a+");
            fprintf(fptr,"ELSE:\n");
            fclose(fptr);
            ast_print(n->if_stmt.else_branch, depth + 2);
        }
        break;

    case AST_WHILE:
        fptr = fopen(FILE_PATH,"a+");
        fprintf(fptr,"WHILE\n");
        fclose(fptr);

        indent(depth + 1);
        
        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"COND:\n");
        fclose(fptr);

        ast_print(n->while_stmt.cond, depth + 2);

        indent(depth + 1);

        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"BODY:\n");
        fclose(fptr);

        ast_print(n->while_stmt.body, depth + 2);
        break;

    case AST_BINOP:
        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"BINOP %s\n", op_to_str(n->binop.op));
        fclose(fptr);

        ast_print(n->binop.left, depth + 1);
        ast_print(n->binop.right, depth + 1);
        break;

    case AST_UNARYOP:
        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"UNARY %s\n", op_to_str(n->unaryop.op));
        fclose(fptr);

        ast_print(n->unaryop.expr, depth + 1);
        break;

    case AST_INT:
        fptr = fopen(FILE_PATH, "a+");
        fprintf(fptr,"INT %d\n", n->int_value);
        fclose(fptr);
        break;

    case AST_IDENT:
        int j = lookup(n->ident);
        if (j < 0) {
            printf("Error: referenced before assignment %s\n", n->ident);
            exit(1);
        }

        fptr = fopen(FILE_PATH,"a+");
        fprintf(fptr,"IDENT %s\n", n->ident);
        fclose(fptr);
        break;

    default:
        printf("UNKNOWN\n");
    }
}