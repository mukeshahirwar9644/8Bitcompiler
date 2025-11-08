#ifndef AST_H
#define AST_H

#include "lexer.h"
#include <stdlib.h>

typedef enum {
    AST_PROGRAM,
    AST_VAR_DECL,
    AST_ASSIGN,
    AST_BINARY_OP,
    AST_NUMBER,
    AST_IDENTIFIER,
    AST_IF_STMT
} ASTNodeType;

typedef struct ASTNode ASTNode;

struct ASTNode {
    ASTNodeType type;
    union {
        struct {
            ASTNode **statements;
            int statement_count;
        } program;
        
        struct {
            char *name;
        } var_decl;
        
        struct {
            char *name;
            ASTNode *value;
        } assign;
        
        struct {
            TokenType op;
            ASTNode *left;
            ASTNode *right;
        } binary_op;
        
        struct {
            int value;
        } number;
        
        struct {
            char *name;
        } identifier;
        
        struct {
            ASTNode *condition;
            ASTNode **body;
            int body_count;
        } if_stmt;
    } data;
};

ASTNode *create_program_node(void);
ASTNode *create_var_decl_node(const char *name);
ASTNode *create_assign_node(const char *name, ASTNode *value);
ASTNode *create_binary_op_node(TokenType op, ASTNode *left, ASTNode *right);
ASTNode *create_number_node(int value);
ASTNode *create_identifier_node(const char *name);
ASTNode *create_if_stmt_node(ASTNode *condition, ASTNode **body, int body_count);
void free_ast(ASTNode *node);
void add_statement_to_program(ASTNode *program, ASTNode *stmt);
void add_statement_to_if(ASTNode *if_stmt, ASTNode *stmt);

#endif // AST_H

