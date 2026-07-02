#include <stdio.h>
#include "constants.h"
#include "parser.h" 
#include "symbol_table.h"
#include "assembler.h"
    

/* open a file with given mode */
FILE* open_file(const char *filename, const char *mode) {
    FILE *fp = fopen(filename, mode);

    /* check if file opened successfully */
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return NULL;
    }

    return fp;
}

/* close an open file */
void close_file(FILE *fp) {
    if (fp != NULL) {
        fclose(fp);
    }
}

/* read a single line from file into buffer */
int read_line(FILE *fp, char *buffer) {

    /* return 0 if end of file */
    if (fgets(buffer, MAX_LINE_LENGTH, fp) == NULL) {
        return 0;
    }

    return 1;
}