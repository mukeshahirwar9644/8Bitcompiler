#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"
#include "codegen.h"
#include "ast.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input.simple> <output.asm>\n", argv[0]);
        return 1;
    }
    
    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        perror("Failed to open input file");
        return 1;
    }
    
    FILE *output = fopen(argv[2], "w");
    if (output == NULL) {
        perror("Failed to open output file");
        fclose(input);
        return 1;
    }
    
    init_parser(input);
    ASTNode *ast = parse_program();
    
    if (get_parser_error_count() > 0) {
        fprintf(stderr, "Parsing failed with %d errors\n", get_parser_error_count());
        free_ast(ast);
        fclose(input);
        fclose(output);
        return 1;
    }
    
    init_codegen(output);
    generate_code(ast);
    
    free_ast(ast);
    free_symbol_table();
    fclose(input);
    fclose(output);
    
    printf("Compilation successful! Output written to %s\n", argv[2]);
    return 0;
}

