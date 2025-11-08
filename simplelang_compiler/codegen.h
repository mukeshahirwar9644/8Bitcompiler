#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include <stdio.h>

typedef struct {
    char **var_names;
    int *var_addresses;
    int var_count;
    int next_address;
} SymbolTable;

void init_codegen(FILE *output);
void generate_code(ASTNode *ast);
void free_symbol_table(void);

#endif // CODEGEN_H

