#include <stdio.h>
#include "../include/ast.h"

extern int yyparse(void);
extern FILE *yyin;
extern ASTNode *root;

ASTNode* parse_program_file(const char *filename) {
    yyin = fopen(filename, "r");
    if (!yyin) {
        perror("open program file");
        return NULL;
    }

    root = NULL;

    if (yyparse() != 0) {
        printf("Parse failed\n");
        fclose(yyin);
        return NULL;
    }

    fclose(yyin);
    return root;
}
