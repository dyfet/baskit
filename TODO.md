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

Intro families like intel (8051, 8080, Z80), 6809, 1802, SC/MP, TMS9900, etc

More specialized variants.

# System calls

Special opcodes to do explicit system calls, maybe just as macros

# Resource compiler and utilities

Composes a binary file into a db table, may be .insert instead...

S-rec generation from hex and binary image.

