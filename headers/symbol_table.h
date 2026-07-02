#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdio.h>
#include <string.h>
#include "constants.h"



typedef struct {
    char name[MAX_LABEL_LENGTH];
    int address;
    int is_extern;
    int is_entry;
} Symbol;

void add_symbol(const char *name, int address);
void print_symbols(void);
int symbol_exists(const char *name);
int get_symbol_address(const char *label);

void mark_as_extern(const char *name);
void mark_as_entry(const char *name);

int is_extern(const char *name);
int is_entry(const char *name);
int parse_offset_register(const char *op, int *offset, int *reg);

 


#endif