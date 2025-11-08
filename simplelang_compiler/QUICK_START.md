# Quick Start Guide

## Building the Compiler

### Windows (using gcc)
```powershell
cd simplelang_compiler
gcc -Wall -Wextra -std=c99 -g -o simplelang.exe main.c lexer.c parser.c ast.c codegen.c
```

### Linux/Mac (using make)
```bash
cd simplelang_compiler
make
```

## Compiling a SimpleLang Program

```bash
./simplelang input.simple output.asm
```

Example:
```bash
./simplelang test.simple test.asm
```

## Example SimpleLang Program

Create a file `example.simple`:
```simplelang
int a;
int b;
int sum;

a = 5;
b = 10;
sum = a + b;

if (sum == 15) {
    sum = sum + 1;
}
```

Compile it:
```bash
./simplelang example.simple example.asm
```

## Running on 8-bit CPU Simulator

1. Assemble the generated code (requires Python 2):
   ```bash
   python2 ../8bit-computer/asm/asm.py example.asm > memory.list
   ```

2. Run the simulator:
   ```bash
   cd ../8bit-computer
   make clean && make run
   ```

## Language Features

- **Variables**: `int variable_name;`
- **Assignment**: `variable = value;` or `variable = expression;`
- **Arithmetic**: `result = a + b;` or `result = a - b;`
- **Conditionals**: `if (condition == value) { statements }`

## Troubleshooting

- **Compilation errors**: Check that all source files are in the same directory
- **Parser errors**: Verify your SimpleLang syntax matches the specification
- **Assembly errors**: Ensure variables are declared before use

