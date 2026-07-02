



#ifndef ENCODER_H
#define ENCODER_H

#include "parser.h"
#include "instruction.h"

unsigned int encode_instruction(ParsedLine parsed, Instruction *inst, int IC);

#endif