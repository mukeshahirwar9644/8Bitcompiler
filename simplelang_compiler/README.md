# SimpleLang Compiler

A compiler for SimpleLang, a minimalistic high-level language designed to run on an 8-bit CPU. This compiler translates SimpleLang code into assembly code for the 8-bit CPU simulator.

## Overview

SimpleLang is a basic high-level language that includes:
- Variable declarations (`int`)
- Variable assignments
- Arithmetic operations (`+`, `-`)
- Conditional statements (`if`)

The compiler is implemented in C and consists of three main phases:
1. **Lexical Analysis (Lexer)**: Tokenizes the source code
2. **Syntax Analysis (Parser)**: Builds an Abstract Syntax Tree (AST)
3. **Code Generation**: Converts the AST to 8-bit CPU assembly code

## Project Structure

```
simplelang_compiler/
├── lexer.h/c          # Lexical analyzer
├── parser.h/c          # Parser and AST builder
├── ast.h/c             # Abstract Syntax Tree structures
├── codegen.h/c         # Assembly code generator
├── main.c              # Main compiler program
├── Makefile            # Build configuration
├── test.simple         # Example SimpleLang program
├── test2.simple        # Additional test case
├── test3.simple        # Conditional test case
└── README.md           # This file
```

## Language Syntax

### Variable Declaration
```simplelang
int variable_name;
```

### Assignment
```simplelang
variable_name = expression;
```

### Arithmetic Operations
```simplelang
result = a + b;
result = a - b;
```

### Conditional Statements
```simplelang
if (condition == value) {
    statement1;
    statement2;
}
```

## Example Program

```simplelang
// Variable declaration
int a;
int b;
int c;

// Assignment
a = 10;
b = 20;
c = a + b;

// Conditional
if (c == 30) {
    c = c + 1;
}
```

## Building the Compiler

### Using Make (if available)
```bash
cd simplelang_compiler
make
```

### Manual Compilation
```bash
gcc -Wall -Wextra -std=c99 -g -o simplelang main.c lexer.c parser.c ast.c codegen.c
```

## Usage

```bash
./simplelang <input.simple> <output.asm>
```

Example:
```bash
./simplelang test.simple test.asm
```

## Compiler Architecture

### Lexer
The lexer tokenizes the input source code into tokens:
- Keywords: `int`, `if`
- Identifiers: variable names
- Numbers: integer literals
- Operators: `=`, `+`, `-`, `==`
- Punctuation: `;`, `{`, `}`, `(`, `)`

### Parser
The parser uses a recursive descent parsing approach to build an AST:
- Handles variable declarations
- Parses expressions with operator precedence
- Builds AST nodes for statements and expressions

### Code Generator
The code generator traverses the AST and emits 8-bit CPU assembly:
- Maps variables to memory addresses
- Generates load/store instructions
- Handles arithmetic operations using CPU registers A and B
- Implements conditionals using `cmp`, `je`, and `jmp` instructions

## 8-bit CPU Assembly Output

The compiler generates assembly code compatible with the 8-bit CPU simulator. The generated code uses:
- `ldi r D`: Load immediate value into register
- `mov r1 r2`: Copy register r2 to r1
- `mov r M D`: Load from memory address D into register r
- `mov M r D`: Store register r to memory address D
- `add`: A = A + B
- `sub`: A = A - B
- `cmp`: Compare A and B (sets flags)
- `je D`: Jump if equal (zero flag set)
- `jmp D`: Unconditional jump
- `hlt`: Halt CPU

## Testing

The compiler includes several test programs:
- `test.simple`: Complete example with variables, arithmetic, and conditionals
- `test2.simple`: Simple arithmetic test
- `test3.simple`: Conditional statement test

To test:
```bash
./simplelang test.simple test.asm
```

## Integration with 8-bit CPU Simulator

The generated assembly code can be assembled and run on the 8-bit CPU simulator:

1. Assemble the generated code:
   ```bash
   python2 8bit-computer/asm/asm.py test.asm > memory.list
   ```

2. Run the simulator:
   ```bash
   cd 8bit-computer
   make clean && make run
   ```

## Design Decisions

1. **Variable Storage**: Variables are stored in memory starting from address 0. Each variable gets a unique memory address.

2. **Register Usage**: The code generator uses registers A and B for arithmetic operations:
   - Left operand is loaded into A, then moved to B
   - Right operand is loaded into A
   - Operation is performed (A = A op B)

3. **Conditional Handling**: Equality comparisons are implemented using:
   - Load left operand into A, move to B
   - Load right operand into A
   - Use `cmp` to compare (A - B)
   - Use `je` (jump if equal) to jump to the if body
   - Use `jmp` to skip the if body

4. **Label Generation**: Unique labels are generated for conditional jumps using a counter.

## Limitations

- No loops (as per language specification)
- Only supports `+` and `-` arithmetic operations
- Only supports `==` comparison operator
- No function calls or subroutines
- Variables must be declared before use
- No type checking (all variables are integers)

## Future Enhancements

Potential improvements:
- Support for more operators (`*`, `/`, `%`)
- Support for more comparison operators (`!=`, `<`, `>`, `<=`, `>=`)
- Better error messages with line numbers
- Code optimization (e.g., register allocation)
- Support for constants
- Better handling of nested expressions

## Author

SimpleLang Compiler - Implementation for 8-bit CPU

## License

This project is part of an educational task for understanding compiler construction and 8-bit CPU architecture.

