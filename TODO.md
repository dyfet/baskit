# More directives

Things like ds, db, etc.

# Pass 2

Second pass symbol resolution and final code generation.

# preprocessor .Include and .import

Ore-processor directives to include and compose source files

# preprocessor conditionals

Conditional source selection based on macros like .ifdef, .idarch, etc.

# Macro assembler

This would allow templating of macro instructions, like:
    .macro move arf1 arg2
        lda &arg1
        sta &arg1
    .endm
    @move $102 $222

# Chained expressions

Things like sym+..., etc, do do simple expressions in operands.

# More architectures

Intro families like intel (808x, Z80), 6809, etc

# System calls

Special opcodes to do explicit system calls, maybe just as macros

# Resource compiler

Composes a binary file into a db table

