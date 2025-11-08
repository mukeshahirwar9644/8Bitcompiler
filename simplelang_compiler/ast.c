#include "ast.h"
#include <string.h>
#include <stdlib.h>

static char *my_strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *dup = (char *)malloc(len);
    if (dup) {
        memcpy(dup, s, len);
    }
    return dup;
}

ASTNode *create_program_node(void) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    node->type = AST_PROGRAM;
    node->data.program.statements = NULL;
    node->data.program.statement_count = 0;
    return node;
}

ASTNode *create_var_decl_node(const char *name) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    node->type = AST_VAR_DECL;
    node->data.var_decl.name = my_strdup(name);
    return node;
}

ASTNode *create_assign_node(const char *name, ASTNode *value) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    node->type = AST_ASSIGN;
    node->data.assign.name = my_strdup(name);
    node->data.assign.value = value;
    return node;
}

ASTNode *create_binary_op_node(TokenType op, ASTNode *left, ASTNode *right) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    node->type = AST_BINARY_OP;
    node->data.binary_op.op = op;
    node->data.binary_op.left = left;
    node->data.binary_op.right = right;
    return node;
}

ASTNode *create_number_node(int value) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    node->type = AST_NUMBER;
    node->data.number.value = value;
    return node;
}

ASTNode *create_identifier_node(const char *name) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    node->type = AST_IDENTIFIER;
    node->data.identifier.name = my_strdup(name);
    return node;
}

ASTNode *create_if_stmt_node(ASTNode *condition, ASTNode **body, int body_count) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    node->type = AST_IF_STMT;
    node->data.if_stmt.condition = condition;
    node->data.if_stmt.body = body;
    node->data.if_stmt.body_count = body_count;
    return node;
}

void add_statement_to_program(ASTNode *program, ASTNode *stmt) {
    if (program->type != AST_PROGRAM) return;
    
    program->data.program.statement_count++;
    program->data.program.statements = (ASTNode **)realloc(
        program->data.program.statements,
        program->data.program.statement_count * sizeof(ASTNode *)
    );
    program->data.program.statements[program->data.program.statement_count - 1] = stmt;
}

void add_statement_to_if(ASTNode *if_stmt, ASTNode *stmt) {
    if (if_stmt->type != AST_IF_STMT) return;
    
    if_stmt->data.if_stmt.body_count++;
    if_stmt->data.if_stmt.body = (ASTNode **)realloc(
        if_stmt->data.if_stmt.body,
        if_stmt->data.if_stmt.body_count * sizeof(ASTNode *)
    );
    if_stmt->data.if_stmt.body[if_stmt->data.if_stmt.body_count - 1] = stmt;
}

void free_ast(ASTNode *node) {
    if (node == NULL) return;
    
    switch (node->type) {
        case AST_PROGRAM:
            for (int i = 0; i < node->data.program.statement_count; i++) {
                free_ast(node->data.program.statements[i]);
            }
            free(node->data.program.statements);
            break;
        case AST_VAR_DECL:
            free(node->data.var_decl.name);
            break;
        case AST_ASSIGN:
            free(node->data.assign.name);
            free_ast(node->data.assign.value);
            break;
        case AST_BINARY_OP:
            free_ast(node->data.binary_op.left);
            free_ast(node->data.binary_op.right);
            break;
        case AST_NUMBER:
            break;
        case AST_IDENTIFIER:
            free(node->data.identifier.name);
            break;
        case AST_IF_STMT:
            free_ast(node->data.if_stmt.condition);
            for (int i = 0; i < node->data.if_stmt.body_count; i++) {
                free_ast(node->data.if_stmt.body[i]);
            }
            free(node->data.if_stmt.body);
            break;
    }
    
    free(node);
}

