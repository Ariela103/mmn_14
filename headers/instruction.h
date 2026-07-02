#ifndef INSTRUCTION_H
#define INSTRUCTION_H

typedef enum {
    R_TYPE,
    I_TYPE,
    J_TYPE
} InstructionType;

typedef struct {
    char *name;
    InstructionType type;
    int opcode;
    int funct;
} Instruction;

Instruction* find_instruction(const char *name);

#endif