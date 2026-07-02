#include <stdio.h>
#include "constants.h"
#include "parser.h" 
#include "symbol_table.h"
#include "assembler.h"


/* program entry point: processes input files */
int main(int argc, char *argv[]) {
    int i;

    /* check if at least one file was provided */
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ...\n", argv[0]);
        return 1;
    }

    /* loop over all input files */
    for (i = 1; i < argc; i++) {
      
        printf("\nProcessing file: %s\n", argv[i]);

        /* run assembler on each file */
        if (assemble_file(argv[i]) != 0) {
            printf("\nError processing file: %s\n", argv[i]);
        } else {
            printf("\nFinished processing file: %s\n", argv[i]);
        }
    }

    return 0;
}