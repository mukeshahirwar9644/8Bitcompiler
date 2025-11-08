#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Parser parser;

static char *my_strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *dup = (char *)malloc(len);
    if (dup) {
        memcpy(dup, s, len);
    }
    return dup;
}

void init_parser(FILE *file) {
    init_lexer(file);
    parser.current_token = get_next_token();
    parser.error_count = 0;
}

void parser_error(const char *message) {
    fprintf(stderr, "Parser Error at line %d, column %d: %s\n", 
            parser.current_token.line, parser.current_token.column, message);
    parser.error_count++;
}

Token expect_token(TokenType expected_type) {
    if (parser.current_token.type == expected_type) {
        Token token = parser.current_token;
        parser.current_token = get_next_token();
        return token;
    } else {
        parser_error("Unexpected token");
        return parser.current_token;
    }
}

ASTNode *parse_expression(void);
ASTNode *parse_term(void);
ASTNode *parse_factor(void);

ASTNode *parse_factor(void) {
    ASTNode *node = NULL;
    
    if (parser.current_token.type == TOKEN_NUMBER) {
        int value = atoi(parser.current_token.text);
        node = create_number_node(value);
        expect_token(TOKEN_NUMBER);
    } else if (parser.current_token.type == TOKEN_IDENTIFIER) {
        char *name = my_strdup(parser.current_token.text);
        node = create_identifier_node(name);
        free(name);
        expect_token(TOKEN_IDENTIFIER);
    } else if (parser.current_token.type == TOKEN_LPAREN) {
        expect_token(TOKEN_LPAREN);
        node = parse_expression();
        expect_token(TOKEN_RPAREN);
    } else {
        parser_error("Expected number, identifier, or '('");
    }
    
    return node;
}

ASTNode *parse_term(void) {
    ASTNode *node = parse_factor();
    
    while (parser.current_token.type == TOKEN_PLUS || 
           parser.current_token.type == TOKEN_MINUS) {
        TokenType op = parser.current_token.type;
        expect_token(op);
        ASTNode *right = parse_factor();
        node = create_binary_op_node(op, node, right);
    }
    
    return node;
}

ASTNode *parse_expression(void) {
    ASTNode *node = parse_term();
    
    if (parser.current_token.type == TOKEN_EQUAL) {
        expect_token(TOKEN_EQUAL);
        ASTNode *right = parse_term();
        node = create_binary_op_node(TOKEN_EQUAL, node, right);
    }
    
    return node;
}

ASTNode *parse_statement(void) {
    ASTNode *node = NULL;
    
    if (parser.current_token.type == TOKEN_INT) {
        expect_token(TOKEN_INT);
        if (parser.current_token.type == TOKEN_IDENTIFIER) {
            char *name = my_strdup(parser.current_token.text);
            expect_token(TOKEN_IDENTIFIER);
            node = create_var_decl_node(name);
            free(name);
            expect_token(TOKEN_SEMICOLON);
        } else {
            parser_error("Expected identifier after 'int'");
        }
    }
    else if (parser.current_token.type == TOKEN_IDENTIFIER) {
        char *name = my_strdup(parser.current_token.text);
        expect_token(TOKEN_IDENTIFIER);
        
        if (parser.current_token.type == TOKEN_ASSIGN) {
            expect_token(TOKEN_ASSIGN);
            ASTNode *value = parse_expression();
            node = create_assign_node(name, value);
            expect_token(TOKEN_SEMICOLON);
        } else {
            parser_error("Expected '=' after identifier");
        }
        free(name);
    }
    else if (parser.current_token.type == TOKEN_IF) {
        expect_token(TOKEN_IF);
        expect_token(TOKEN_LPAREN);
        ASTNode *condition = parse_expression();
        expect_token(TOKEN_RPAREN);
        expect_token(TOKEN_LBRACE);
        
        ASTNode **body = NULL;
        int body_count = 0;
        
        while (parser.current_token.type != TOKEN_RBRACE && 
               parser.current_token.type != TOKEN_EOF) {
            ASTNode *stmt = parse_statement();
            if (stmt != NULL) {
                body_count++;
                body = (ASTNode **)realloc(body, body_count * sizeof(ASTNode *));
                body[body_count - 1] = stmt;
            } else {
                break;
            }
        }
        
        expect_token(TOKEN_RBRACE);
        node = create_if_stmt_node(condition, body, body_count);
    }
    else {
        parser_error("Unexpected token in statement");
    }
    
    return node;
}

ASTNode *parse_program(void) {
    ASTNode *program = create_program_node();
    
    while (parser.current_token.type != TOKEN_EOF) {
        ASTNode *stmt = parse_statement();
        if (stmt != NULL) {
            add_statement_to_program(program, stmt);
        } else {
            while (parser.current_token.type != TOKEN_EOF &&
                   parser.current_token.type != TOKEN_SEMICOLON &&
                   parser.current_token.type != TOKEN_RBRACE) {
                parser.current_token = get_next_token();
            }
            if (parser.current_token.type == TOKEN_SEMICOLON) {
                expect_token(TOKEN_SEMICOLON);
            }
        }
    }
    
    return program;
}

int get_parser_error_count(void) {
    return parser.error_count;
}

