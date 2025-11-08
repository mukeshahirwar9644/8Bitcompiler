#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"

typedef struct {
    Token current_token;
    int error_count;
} Parser;

void init_parser(FILE *file);
ASTNode *parse_program(void);
void parser_error(const char *message);
Token expect_token(TokenType expected_type);
int get_parser_error_count(void);

#endif // PARSER_H

