#include "lexer.h"

static FILE *input_file = NULL;
static int current_line = 1;
static int current_column = 1;

void init_lexer(FILE *file) {
    input_file = file;
    current_line = 1;
    current_column = 1;
}

Token get_next_token(void) {
    Token token;
    int c;
    
    if (input_file == NULL) {
        token.type = TOKEN_EOF;
        token.text[0] = '\0';
        token.line = current_line;
        token.column = current_column;
        return token;
    }
    
    while ((c = fgetc(input_file)) != EOF) {
        if (isspace(c)) {
            if (c == '\n') {
                current_line++;
                current_column = 1;
            } else {
                current_column++;
            }
            continue;
        }
        
        token.line = current_line;
        token.column = current_column;
        
        if (isalpha(c) || c == '_') {
            int len = 0;
            token.text[len++] = c;
            current_column++;
            
            while ((c = fgetc(input_file)) != EOF && (isalnum(c) || c == '_')) {
                if (len < MAX_TOKEN_LEN - 1) {
                    token.text[len++] = c;
                }
                current_column++;
            }
            
            ungetc(c, input_file);
            token.text[len] = '\0';
            
            if (strcmp(token.text, "int") == 0) {
                token.type = TOKEN_INT;
            } else if (strcmp(token.text, "if") == 0) {
                token.type = TOKEN_IF;
            } else {
                token.type = TOKEN_IDENTIFIER;
            }
            
            return token;
        }
        
        if (isdigit(c)) {
            int len = 0;
            token.text[len++] = c;
            current_column++;
            
            while ((c = fgetc(input_file)) != EOF && isdigit(c)) {
                if (len < MAX_TOKEN_LEN - 1) {
                    token.text[len++] = c;
                }
                current_column++;
            }
            
            ungetc(c, input_file);
            token.text[len] = '\0';
            token.type = TOKEN_NUMBER;
            return token;
        }
        
        current_column++;
        switch (c) {
            case '=':
                c = fgetc(input_file);
                if (c == '=') {
                    token.type = TOKEN_EQUAL;
                    token.text[0] = '=';
                    token.text[1] = '=';
                    token.text[2] = '\0';
                    current_column++;
                } else {
                    ungetc(c, input_file);
                    token.type = TOKEN_ASSIGN;
                    token.text[0] = '=';
                    token.text[1] = '\0';
                }
                return token;
            case '+':
                token.type = TOKEN_PLUS;
                token.text[0] = '+';
                token.text[1] = '\0';
                return token;
            case '-':
                token.type = TOKEN_MINUS;
                token.text[0] = '-';
                token.text[1] = '\0';
                return token;
            case '{':
                token.type = TOKEN_LBRACE;
                token.text[0] = '{';
                token.text[1] = '\0';
                return token;
            case '}':
                token.type = TOKEN_RBRACE;
                token.text[0] = '}';
                token.text[1] = '\0';
                return token;
            case '(':
                token.type = TOKEN_LPAREN;
                token.text[0] = '(';
                token.text[1] = '\0';
                return token;
            case ')':
                token.type = TOKEN_RPAREN;
                token.text[0] = ')';
                token.text[1] = '\0';
                return token;
            case ';':
                token.type = TOKEN_SEMICOLON;
                token.text[0] = ';';
                token.text[1] = '\0';
                return token;
            case '/':
                c = fgetc(input_file);
                if (c == '/') {
                    while ((c = fgetc(input_file)) != EOF && c != '\n') {
                    }
                    if (c == '\n') {
                        current_line++;
                        current_column = 1;
                    }
                    continue;
                } else {
                    ungetc(c, input_file);
                    token.type = TOKEN_UNKNOWN;
                    token.text[0] = '/';
                    token.text[1] = '\0';
                    return token;
                }
            default:
                token.type = TOKEN_UNKNOWN;
                token.text[0] = c;
                token.text[1] = '\0';
                return token;
        }
    }
    
    token.type = TOKEN_EOF;
    token.text[0] = '\0';
    token.line = current_line;
    token.column = current_column;
    return token;
}

void print_token(Token token) {
    const char *type_names[] = {
        "TOKEN_INT", "TOKEN_IDENTIFIER", "TOKEN_NUMBER", "TOKEN_ASSIGN",
        "TOKEN_PLUS", "TOKEN_MINUS", "TOKEN_IF", "TOKEN_EQUAL",
        "TOKEN_LBRACE", "TOKEN_RBRACE", "TOKEN_LPAREN", "TOKEN_RPAREN",
        "TOKEN_SEMICOLON", "TOKEN_UNKNOWN", "TOKEN_EOF"
    };
    printf("Token: %s, Text: %s (line %d, col %d)\n", 
           type_names[token.type], token.text, token.line, token.column);
}

