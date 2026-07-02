#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "constants.h"
#include "parser.h"
#include "symbol_table.h"
#include "assembler.h"
#include "instruction.h"
#include "encoder.h"
#include "pre_assembler.h"





/* internal functions */
static int first_pass(const char *filename);
static int second_pass(const char *filename);




/* ================= MAIN ================= */
int assemble_file(const char *filename) {

    printf("\nStarting assembly for: %s\n", filename);

    preprocess_file(filename, "tmp.am");

    if (first_pass("tmp.am") != 0) {
        printf("\nFirst pass failed\n");
        return 1;
    }

    if (second_pass("tmp.am") != 0) {
        printf("\nSecond pass failed\n");
        return 1;
    }

    printf("\nDone: %s\n", filename);
    return 0;
}



/* ================= FIRST PASS ================= */

static int first_pass(const char *filename) {

    FILE *fp;

    char line[MAX_LINE_LENGTH];

    ParsedLine parsed;

    Instruction *inst;

    int IC = INITIAL_IC;
    int DC = 0;

    int error_found = 0;

    printf("\nFirst pass...\n");

    fp = fopen(filename, "r");

    if (!fp) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {

        parsed = parse_line(line);

        if (parsed.type == LINE_EMPTY)
            continue;

        /* ===== DIRECTIVES ===== */

        if (parsed.opcode[0] == '.') {

            if (strcmp(parsed.opcode, ".extern") == 0) {

                add_symbol(parsed.operands[0], 0);

                mark_as_extern(parsed.operands[0]);
            }

            else if (strcmp(parsed.opcode, ".entry") == 0) {

                mark_as_entry(parsed.operands[0]);
            }

            else if (strcmp(parsed.opcode, ".db") == 0 ||
                     strcmp(parsed.opcode, ".dw") == 0) {

                if (parsed.label[0] != '\0')
                    add_symbol(parsed.label, DC);

                DC += parsed.operand_count;
            }

            else if (strcmp(parsed.opcode, ".dh") == 0) {

                if (parsed.label[0] != '\0')
                    add_symbol(parsed.label, DC);

                DC += 2 * parsed.operand_count;
            }

            else if (strcmp(parsed.opcode, ".asciz") == 0) {

                if (parsed.label[0] != '\0')
                    add_symbol(parsed.label, DC);

                DC += strlen(parsed.operands[0]) - 1;
            }

            continue;
        }

        /* ===== LABEL ===== */

        if (parsed.label[0] != '\0') {

            if (symbol_exists(parsed.label)) {

                printf("Error: duplicate label %s\n",
                       parsed.label);

                error_found = 1;
            }

            else {

                add_symbol(parsed.label, IC);
            }
        }

        /* ===== OPCODE ===== */

        inst = find_instruction(parsed.opcode);

        if (!inst) {

            printf("Error: invalid opcode %s\n",
                   parsed.opcode);

            error_found = 1;

            continue;
        }

        /* ===== OPERANDS ===== */

        if (strcmp(parsed.opcode, "move") == 0 ||
            strcmp(parsed.opcode, "mvhi") == 0 ||
            strcmp(parsed.opcode, "mvlo") == 0) {

            if (parsed.operand_count != 2) {

                printf("Error: %s needs 2 operands\n",
                       parsed.opcode);

                error_found = 1;
            }
        }

        else if (strcmp(parsed.opcode, "jmp") == 0 ||
                 strcmp(parsed.opcode, "la") == 0 ||
                 strcmp(parsed.opcode, "call") == 0) {

            if (parsed.operand_count != 1) {

                printf("Error: %s needs 1 operand\n",
                       parsed.opcode);

                error_found = 1;
            }
        }

        else if (strcmp(parsed.opcode, "hlt") == 0) {

            if (parsed.operand_count != 0) {

                printf("Error: hlt takes no operands\n");

                error_found = 1;
            }
        }

        else if (strcmp(parsed.opcode, "lb") == 0 ||
                 strcmp(parsed.opcode, "sb") == 0 ||
                 strcmp(parsed.opcode, "lw") == 0 ||
                 strcmp(parsed.opcode, "sw") == 0 ||
                 strcmp(parsed.opcode, "lh") == 0 ||
                 strcmp(parsed.opcode, "sh") == 0) {

            if (parsed.operand_count != 2) {

                printf("Error: %s needs 2 operands\n",
                       parsed.opcode);

                error_found = 1;
            }
        }

        else {

            if (parsed.operand_count != 3) {

                printf("Error: %s needs 3 operands\n",
                       parsed.opcode);

                error_found = 1;
            }
        }

        IC += 4;
    }

    fclose(fp);

    if (error_found)
        return 1;

    return 0;
}









/* ================= SECOND PASS ================= */

static int second_pass(const char *filename) {

    FILE *fp, *ob, *ent = NULL, *ext = NULL;

    char line[MAX_LINE_LENGTH];
    ParsedLine parsed;
    Instruction *inst;

    unsigned int code;

    unsigned int code_image[MAX_CODE];
    unsigned int data_image[MAX_DATA];

    int code_count = 0;
    int data_count = 0;

    int IC = INITIAL_IC;

    int i, j;
    unsigned int word;
    unsigned char b1, b2, b3, b4;
    int address;

    int error_found = 0;

    printf("\nSecond pass...\n");

    fp = fopen(filename, "r");

    if (!fp)
        return 1;

    while (fgets(line, sizeof(line), fp)) {

        parsed = parse_line(line);

        /* ===== DIRECTIVES ===== */
        if (parsed.opcode[0] == '.') {

            /* ===== .db ===== */
            if (strcmp(parsed.opcode, ".db") == 0) {

                for (i = 0; i < parsed.operand_count; i++) {

                    data_image[data_count++] =
                        (unsigned char)atoi(parsed.operands[i]);
                }
            }

            /* ===== .dh ===== */
            else if (strcmp(parsed.opcode, ".dh") == 0) {

                for (i = 0; i < parsed.operand_count; i++) {

                    int val = atoi(parsed.operands[i]);

                    data_image[data_count++] =
                        val & 0xFF;

                    data_image[data_count++] =
                        (val >> 8) & 0xFF;
                }
            }

            /* ===== .dw ===== */
            else if (strcmp(parsed.opcode, ".dw") == 0) {

                for (i = 0; i < parsed.operand_count; i++) {

                    int val = atoi(parsed.operands[i]);

                    data_image[data_count++] =
                        val & 0xFF;

                    data_image[data_count++] =
                        (val >> 8) & 0xFF;

                    data_image[data_count++] =
                        (val >> 16) & 0xFF;

                    data_image[data_count++] =
                        (val >> 24) & 0xFF;
                }
            }

            /* ===== .asciz ===== */
            else if (strcmp(parsed.opcode, ".asciz") == 0) {

                char *str = parsed.operands[0];

                for (j = 1;
                     str[j] != '"' && str[j] != '\0';
                     j++) {

                    data_image[data_count++] =
                        (unsigned char)str[j];
                }

                data_image[data_count++] = 0;
            }

            /* ===== .entry ===== */
            else if (strcmp(parsed.opcode, ".entry") == 0) {

                int addr =
                    get_symbol_address(parsed.operands[0]);

                if (addr != -1) {

                    if (!ent)
                        ent = fopen("output.ent", "w");

                    fprintf(ent,
                            "%s %04d\n",
                            parsed.operands[0],
                            addr);
                }
            }

            continue;
        }

        /* ===== INSTRUCTION ===== */

        inst = find_instruction(parsed.opcode);

        if (parsed.type != LINE_INSTRUCTION ||
            inst == NULL) {

            continue;
        }

        /* ===== EXTERN USAGE ===== */

        for (i = 0; i < parsed.operand_count; i++) {

            if (is_extern(parsed.operands[i])) {

                if (!ext)
                    ext = fopen("output.ext", "w");

                fprintf(ext,
                        "%s %04d\n",
                        parsed.operands[i],
                        IC);
            }
        }

        /* ===== ENCODE ===== */

        code = encode_instruction(parsed,
                                  inst,
                                  IC);

        if (code == 0 &&
            parsed.operand_count > 0) {

            error_found = 1;

            IC += 4;

            continue;
        }

        code_image[code_count++] = code;

        IC += 4;
    }

    fclose(fp);

    if (error_found) {

        printf("Second pass failed\n");

        return 1;
    }

    /* ===== WRITE OBJECT FILE ===== */

    ob = fopen("output.ob", "w");

    if (!ob)
        return 1;

    fprintf(ob,
            "%d %d\n",
            code_count,
            data_count);

    address = INITIAL_IC;

    /* ===== CODE IMAGE ===== */

    for (i = 0; i < code_count; i++) {

        word = code_image[i];

        b1 = word & 0xFF;
        b2 = (word >> 8) & 0xFF;
        b3 = (word >> 16) & 0xFF;
        b4 = (word >> 24) & 0xFF;

        fprintf(ob,
                "%04d %02X %02X %02X %02X\n",
                address,
                b1,
                b2,
                b3,
                b4);

        address += 4;
    }

    /* ===== DATA IMAGE ===== */

    for (i = 0; i < data_count; i++) {

        fprintf(ob,
                "%04d %02X\n",
                address,
                data_image[i] & 0xFF);

        address += 1;
    }

    fclose(ob);

    if (ent)
        fclose(ent);

    if (ext)
        fclose(ext);

    return 0;
}
