#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *my_strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *dup = (char *)malloc(len);
    if (dup) {
        memcpy(dup, s, len);
    }
    return dup;
}

static FILE *output_file = NULL;
static SymbolTable symbol_table;
static int label_counter = 0;

void init_codegen(FILE *output) {
    output_file = output;
    symbol_table.var_names = NULL;
    symbol_table.var_addresses = NULL;
    symbol_table.var_count = 0;
    symbol_table.next_address = 0;
    label_counter = 0;
}

int get_var_address(const char *name) {
    for (int i = 0; i < symbol_table.var_count; i++) {
        if (strcmp(symbol_table.var_names[i], name) == 0) {
            return symbol_table.var_addresses[i];
        }
    }
    
    symbol_table.var_count++;
    symbol_table.var_names = (char **)realloc(
        symbol_table.var_names,
        symbol_table.var_count * sizeof(char *)
    );
    symbol_table.var_addresses = (int *)realloc(
        symbol_table.var_addresses,
        symbol_table.var_count * sizeof(int)
    );
    symbol_table.var_names[symbol_table.var_count - 1] = my_strdup(name);
    symbol_table.var_addresses[symbol_table.var_count - 1] = symbol_table.next_address++;
    return symbol_table.var_addresses[symbol_table.var_count - 1];
}

void free_symbol_table(void) {
    for (int i = 0; i < symbol_table.var_count; i++) {
        free(symbol_table.var_names[i]);
    }
    free(symbol_table.var_names);
    free(symbol_table.var_addresses);
}

void generate_expression(ASTNode *node);
void generate_statement(ASTNode *node);

void generate_expression(ASTNode *node) {
    if (node == NULL) return;
    
    switch (node->type) {
        case AST_NUMBER:
            fprintf(output_file, "ldi A %d\n", node->data.number.value);
            break;
            
        case AST_IDENTIFIER: {
            int addr = get_var_address(node->data.identifier.name);
            fprintf(output_file, "mov A M %d\n", addr);
            break;
        }
        
        case AST_BINARY_OP:
            generate_expression(node->data.binary_op.left);
            fprintf(output_file, "mov B A\n");
            generate_expression(node->data.binary_op.right);
            
            if (node->data.binary_op.op == TOKEN_PLUS) {
                fprintf(output_file, "add\n");
            } else if (node->data.binary_op.op == TOKEN_MINUS) {
                fprintf(output_file, "sub\n");
            }
            break;
        default:
            break;
    }
}

void generate_statement(ASTNode *node) {
    if (node == NULL) return;
    
    switch (node->type) {
        case AST_VAR_DECL:
            get_var_address(node->data.var_decl.name);
            break;
            
        case AST_ASSIGN:
            generate_expression(node->data.assign.value);
            {
                int addr = get_var_address(node->data.assign.name);
                fprintf(output_file, "mov M A %d\n", addr);
            }
            break;
            
        case AST_IF_STMT:
            if (node->data.if_stmt.condition->type == AST_BINARY_OP &&
                node->data.if_stmt.condition->data.binary_op.op == TOKEN_EQUAL) {
                generate_expression(node->data.if_stmt.condition->data.binary_op.left);
                fprintf(output_file, "mov B A\n");
                generate_expression(node->data.if_stmt.condition->data.binary_op.right);
                fprintf(output_file, "cmp\n");
                
                int label_true = label_counter++;
                int label_end = label_counter++;
                
                fprintf(output_file, "je %%label%d\n", label_true);
                fprintf(output_file, "jmp %%label%d\n", label_end);
                fprintf(output_file, "label%d:\n", label_true);
                
                for (int i = 0; i < node->data.if_stmt.body_count; i++) {
                    generate_statement(node->data.if_stmt.body[i]);
                }
                
                fprintf(output_file, "label%d:\n", label_end);
            } else {
                generate_expression(node->data.if_stmt.condition);
                int label_end = label_counter++;
                
                fprintf(output_file, "jz %%label%d\n", label_end);
                
                for (int i = 0; i < node->data.if_stmt.body_count; i++) {
                    generate_statement(node->data.if_stmt.body[i]);
                }
                
                fprintf(output_file, "label%d:\n", label_end);
            }
            break;
        default:
            break;
    }
}

void generate_code(ASTNode *ast) {
    if (ast == NULL || ast->type != AST_PROGRAM) {
        fprintf(stderr, "Error: Expected program node\n");
        return;
    }
    
    fprintf(output_file, ".text\n\n");
    
    for (int i = 0; i < ast->data.program.statement_count; i++) {
        generate_statement(ast->data.program.statements[i]);
    }
    
    fprintf(output_file, "\nhlt\n");
    
    if (symbol_table.var_count > 0) {
        fprintf(output_file, "\n.data\n\n");
    }
}

