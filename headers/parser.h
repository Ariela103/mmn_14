#ifndef PARSER_H
#define PARSER_H

#include "constants.h"

/* line types */
#define LINE_EMPTY 0
#define LINE_COMMENT 1
#define LINE_LABEL 2
#define LINE_INSTRUCTION 3
#define LINE_ERROR 5

typedef struct {
    int type;
    char label[MAX_LABEL_LENGTH];
    char opcode[MAX_OPCODE_LENGTH];
    char operands[MAX_OPERANDS][MAX_LABEL_LENGTH];
    int operand_count;
} ParsedLine;

ParsedLine parse_line(char *line);
int is_valid_opcode(const char *opcode);
int is_valid_operand_count(const char *opcode, int count);
int is_valid_label(const char *label);
int is_valid_register(const char *op);
int is_valid_number(const char *str);


#endif