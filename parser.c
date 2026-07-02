/* ================= parser.c ================= */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "parser.h"
#include "constants.h"

int x = 0;

static void trim(char *str) {

    int len;

    while (isspace((unsigned char)*str)) {
        memmove(str, str + 1, strlen(str));
    }

    len = strlen(str);

    while (len > 0 &&
          (str[len - 1] == '\n' ||
           str[len - 1] == '\r' ||
           isspace((unsigned char)str[len - 1]))) {

        str[len - 1] = '\0';
        len--;
    }
}

int is_valid_register(const char *str) {

    int num;

    if (str == NULL || str[0] != '$')
        return 0;

    num = atoi(str + 1);

    return (num >= 0 && num <= 31);
}

int is_valid_number(const char *str) {

    int i = 0;

    if (str == NULL || str[0] == '\0')
        return 0;

    if (str[0] == '-' || str[0] == '+')
        i++;

    for (; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i]))
            return 0;
    }

    return 1;
}

int parse_offset_register(const char *op, int *offset, int *reg) {

    return sscanf(op, "%d.$%d", offset, reg) == 2;
}

ParsedLine parse_line(char *line){

    ParsedLine parsed;

    char *token;
    char *rest;

    int i;

    parsed.type = LINE_EMPTY;

    parsed.label[0] = '\0';
    parsed.opcode[0] = '\0';

    parsed.operand_count = 0;

    for (i = 0; i < MAX_OPERANDS; i++) {
        parsed.operands[i][0] = '\0';
    }

    trim(line);

    if (line[0] == '\0' || line[0] == ';')
        return parsed;

    parsed.type = LINE_INSTRUCTION;

    rest = line;

    token = strtok(rest, " \t");

    if (!token)
        return parsed;

    /* label */
    if (token[strlen(token) - 1] == ':') {

        token[strlen(token) - 1] = '\0';
        strcpy(parsed.label, token);

        token = strtok(NULL, " \t");

        if (!token)
            return parsed;
    }

    strcpy(parsed.opcode, token);

    /* operands */
    token = strtok(NULL, ",");

    while (token && parsed.operand_count < MAX_OPERANDS) {

        trim(token);

        strcpy(parsed.operands[parsed.operand_count], token);

        parsed.operand_count++;

        token = strtok(NULL, ",");
    }

    return parsed;
}