/* ================= encoder.c ================= */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "constants.h"
#include "encoder.h"
#include "instruction.h"
#include "symbol_table.h"

unsigned int encode_instruction(ParsedLine parsed,
                                Instruction *inst,
                                int IC) {

    unsigned int code = 0;

    /* ===== R TYPE ===== */
    if (inst->type == R_TYPE) {

        int rs = 0;
        int rt = 0;
        int rd = 0;

        if (parsed.operand_count == 3) {

            rd = atoi(parsed.operands[0] + 1);
            rs = atoi(parsed.operands[1] + 1);
            rt = atoi(parsed.operands[2] + 1);
        }

        else if (parsed.operand_count == 2) {

            rd = atoi(parsed.operands[0] + 1);
            rs = atoi(parsed.operands[1] + 1);
        }

        code |= (inst->opcode << 26);
        code |= (rs << 21);
        code |= (rt << 16);
        code |= (rd << 11);
        code |= (inst->funct << 6);
    }

    /* ===== I TYPE ===== */
    else if (inst->type == I_TYPE) {

        int rs = 0;
        int rt = 0;
        int immed = 0;

        int offset;
        int reg;

        /* ===== memory instructions ===== */
        if (strcmp(parsed.opcode, "lb") == 0 ||
            strcmp(parsed.opcode, "sb") == 0 ||
            strcmp(parsed.opcode, "lw") == 0 ||
            strcmp(parsed.opcode, "sw") == 0 ||
            strcmp(parsed.opcode, "lh") == 0 ||
            strcmp(parsed.opcode, "sh") == 0) {

            rt = atoi(parsed.operands[0] + 1);

            if (!parse_offset_register(parsed.operands[1],
                                       &offset,
                                       &reg)) {

                printf("Error: invalid memory operand\n");
                return 0;
            }

            rs = reg;
            immed = offset;
        }

        /* ===== branch instructions ===== */
        else if (strcmp(parsed.opcode, "beq") == 0 ||
                 strcmp(parsed.opcode, "bne") == 0 ||
                 strcmp(parsed.opcode, "blt") == 0 ||
                 strcmp(parsed.opcode, "bgt") == 0) {

            rs = atoi(parsed.operands[0] + 1);
            rt = atoi(parsed.operands[1] + 1);

            immed =
                get_symbol_address(parsed.operands[2]) - IC;

            if (immed == -1 - IC) {

                printf("Error: undefined label %s\n",
                       parsed.operands[2]);

                return 0;
            }
        }

        /* ===== arithmetic immediate instructions ===== */
        else {

            rt = atoi(parsed.operands[0] + 1);

            if (!is_valid_number(parsed.operands[1])) {

                printf("Error: invalid immediate %s\n",
                       parsed.operands[1]);

                return 0;
            }

            immed = atoi(parsed.operands[1]);

            if (!is_valid_register(parsed.operands[2])) {

                printf("Error: invalid register %s\n",
                       parsed.operands[2]);

                return 0;
            }

            rs = atoi(parsed.operands[2] + 1);
        }

        code |= (inst->opcode << 26);
        code |= (rs << 21);
        code |= (rt << 16);
        code |= (immed & 0xFFFF);
    }

    /* ===== J TYPE ===== */
    else if (inst->type == J_TYPE) {

        code |= (inst->opcode << 26);

        if (parsed.operand_count == 1) {

            /* register operand */
            if (is_valid_register(parsed.operands[0])) {

                int reg = atoi(parsed.operands[0] + 1);

                code |= (1 << 25);
                code |= reg;
            }

            /* label operand */
            else {

                int addr =
                    get_symbol_address(parsed.operands[0]);

                if (addr == -1 &&
                    !is_extern(parsed.operands[0])) {

                    printf("Error: undefined label %s\n",
                           parsed.operands[0]);

                    return 0;
                }

                if (addr != -1)
                    code |= addr;
            }
        }
    }

    return code;
}