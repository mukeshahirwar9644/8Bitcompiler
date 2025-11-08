# Compilation Guide - SimpleLang Compiler

## Windows pe Compile Kaise Karein

### Method 1: Direct GCC Command (Recommended)

1. **Command Prompt ya PowerShell open karo**
2. **Compiler directory mein jao:**
   ```bash
   cd C:\Users\hp\Desktop\CPU\simplelang_compiler
   ```

3. **Compile karo:**
   ```bash
   gcc -Wall -Wextra -std=c99 -g -o simplelang.exe main.c lexer.c parser.c ast.c codegen.c
   ```

4. **Agar sab sahi hai, toh `simplelang.exe` file ban jayegi**

### Method 2: Makefile Use Karein (Agar make installed hai)

```bash
cd C:\Users\hp\Desktop\CPU\simplelang_compiler
make
```

**Note:** Windows pe make usually installed nahi hota, isliye Method 1 use karo.

## Linux/Mac pe Compile Kaise Karein

```bash
cd simplelang_compiler
make
```

Ya phir:

```bash
gcc -Wall -Wextra -std=c99 -g -o simplelang main.c lexer.c parser.c ast.c codegen.c
```

## Compiler Use Kaise Karein

### Step 1: SimpleLang Program Banao

Ek file banao `example.simple`:

```simplelang
int a;
int b;
int sum;

a = 10;
b = 20;
sum = a + b;
```

### Step 2: Compile Karo SimpleLang Program

```bash
.\simplelang.exe example.simple example.asm
```

Ya Linux/Mac pe:

```bash
./simplelang example.simple example.asm
```

### Step 3: Output Check Karo

`example.asm` file mein assembly code generate ho jayega.

## Troubleshooting

### Error: 'gcc' is not recognized

**Solution:** 
- MinGW ya MSYS2 install karo
- Ya phir Visual Studio with C++ tools install karo
- GCC ko PATH mein add karo

### Error: Cannot find header files

**Solution:**
- Check karo ki sab `.h` files same directory mein hain
- `lexer.h`, `parser.h`, `ast.h`, `codegen.h` sab honi chahiye

### Error: Multiple definition errors

**Solution:**
- Check karo ki koi function multiple files mein define nahi hai
- Header files mein proper include guards hain

## Quick Test

Compile hone ke baad test karo:

```bash
.\simplelang.exe test.simple test_output.asm
```

Agar "Compilation successful!" message aaye, toh sab sahi hai! ✅

