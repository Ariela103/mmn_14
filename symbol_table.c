#include <stdio.h>
#include <string.h>
#include "symbol_table.h"
#include "constants.h"

/* symbol table array and current count */
static Symbol symbol_table[MAX_SYMBOLS];
static int symbol_count = 0;

/* add a new symbol to the table */
void add_symbol(const char *name, int address) {

    if (symbol_exists(name)) {
        return;
    }

    strcpy(symbol_table[symbol_count].name, name);
    symbol_table[symbol_count].address = address;

    /* default flags */
    symbol_table[symbol_count].is_extern = 0;
    symbol_table[symbol_count].is_entry = 0;

    symbol_count++;
}

/* check if a symbol already exists */
int symbol_exists(const char *name) {
    int i;

    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            return 1;
        }
    }

    return 0;
}



/* check if symbol is extern */
int is_extern(const char *name) {
    int i;

    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            return symbol_table[i].is_extern;
        }
    }

    return 0;
}

/* check if symbol is entry */
int is_entry(const char *name) {
    int i;

    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            return symbol_table[i].is_entry;
        }
    }

    return 0;
}

/* get address of a symbol */
int get_symbol_address(const char *label) {
    int i;

    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, label) == 0) {
            return symbol_table[i].address;
        }
    }

    return -1;
}

/* print all symbols (debug) */
void print_symbols(void) {
    int i;

    printf("\n--- SYMBOL TABLE ---\n");

    for (i = 0; i < symbol_count; i++) {
        printf("%s -> %d (ext=%d, ent=%d)\n",
               symbol_table[i].name,
               symbol_table[i].address,
               symbol_table[i].is_extern,
               symbol_table[i].is_entry);
    }

    printf("--------------------\n");
}

/* mark symbol as extern */
void mark_as_extern(const char *name) {
    int i;

    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            symbol_table[i].is_extern = 1;
            return;
        }
    }
}

/* mark symbol as entry */
void mark_as_entry(const char *name) {
    int i;

    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            symbol_table[i].is_entry = 1;
            return;
        }
    }
}