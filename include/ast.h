#ifndef AST_H
#define AST_H

/* -------- AST Node Types -------- */
typedef enum {
    AST_PROGRAM,
    AST_BLOCK,
    AST_VAR_DECL,
    AST_ASSIGN,
    AST_IF,
    AST_WHILE,
    AST_BINOP,
    AST_UNARYOP,
    AST_INT,
    AST_IDENT
} ASTNodeType;

/* -------- Operators -------- */
typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV,
    OP_EQ, OP_NEQ, OP_LT, OP_GT, OP_LE, OP_GE
} Operator;

/* -------- AST Node -------- */
typedef struct ASTNode {
    ASTNodeType type;

    union {
        /* Integer literal */
        int int_value;

        /* Identifier */
        char *ident;

        /* Binary operation */
        struct {
            Operator op;
            struct ASTNode *left;
            struct ASTNode *right;
        } binop;

        /* Unary operation */
        struct {
            Operator op;
            struct ASTNode *expr;
        } unaryop;

        /* Variable declaration */
        struct {
            char *name;
            struct ASTNode *init;
        } var_decl;

        /* Assignment */
        struct {
            char *name;
            struct ASTNode *value;
        } assign;

        /* If statement */
        struct {
            struct ASTNode *cond;
            struct ASTNode *then_branch;
            struct ASTNode *else_branch;
        } if_stmt;

        /* While statement */
        struct {
            struct ASTNode *cond;
            struct ASTNode *body;
        } while_stmt;

        /* Block / Program */
        struct {
            struct ASTNode **statements;
            int count;
        } block;
    };
} ASTNode;

/* -------- Constructors -------- */
ASTNode *ast_int(int value);
ASTNode *ast_ident(char *name);
ASTNode *ast_binop(Operator op, ASTNode *l, ASTNode *r);
ASTNode *ast_unaryop(Operator op, ASTNode *expr);
ASTNode *ast_var_decl(char *name, ASTNode *init);
ASTNode *ast_assign(char *name, ASTNode *value);
ASTNode *ast_if(ASTNode *cond, ASTNode *t, ASTNode *e);
ASTNode *ast_while(ASTNode *cond, ASTNode *body);
ASTNode *ast_block(void);
void ast_block_add(ASTNode *block, ASTNode *stmt);

/* -------- Debug -------- */
void ast_print(ASTNode *node, int indent);

#endif
