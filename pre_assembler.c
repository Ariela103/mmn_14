#include <stdio.h>
#include <string.h>
#include "constants.h"
#include "pre_assembler.h"

typedef struct {
    char name[MAX_LABEL_LENGTH];
    char body[MAX_BODY];
} Macro;

static Macro macros[MAX_MACROS];
static int macro_count = 0;

static int find_macro(const char *name) {
    int i;
    for (i = 0; i < macro_count; i++) {
        if (strcmp(macros[i].name, name) == 0)
            return i;
    }
    return -1;
}

int preprocess_file(const char *input, const char *output) {

    FILE *in = fopen(input, "r");
    FILE *out = fopen(output, "w");

    char line[MAX_LINE_LENGTH];
    char macro_name[MAX_LABEL_LENGTH];

    int in_macro = 0;
    int current = -1;

    if (!in || !out) return 1;

    while (fgets(line, sizeof(line), in)) {

        /* C90: declarations at top */
        char original_line[MAX_LINE_LENGTH];
        char first_word[MAX_LABEL_LENGTH];
        char *ptr;
        int idx;

        strcpy(original_line, line);

        /* skip leading spaces */
        ptr = line;
        while (*ptr == ' ' || *ptr == '\t') ptr++;

        /* empty line */
        if (*ptr == '\n' || *ptr == '\0') {
            fprintf(out, "%s", original_line);
            continue;
        }


         /* ===== MACRO END ===== */
        if (strncmp(ptr, "mcroend", 7) == 0) {
            in_macro = 0;
            continue;
        }

        /* ===== MACRO START ===== */
        if (strncmp(ptr, "mcro ", 5) == 0) {
            sscanf(ptr, "mcro %s", macro_name);

            current = macro_count++;
            strcpy(macros[current].name, macro_name);
            macros[current].body[0] = '\0';

            in_macro = 1;
            continue;
        }

       

        /* ===== INSIDE MACRO ===== */
        if (in_macro) {
            strcat(macros[current].body, original_line);
            continue;
        }

        /* ===== CHECK MACRO CALL ===== */
        sscanf(ptr, "%s", first_word);

        idx = find_macro(first_word);

        if (idx != -1) {
            fprintf(out, "%s", macros[idx].body);
            continue;
        }

        /* ===== NORMAL LINE ===== */
        fprintf(out, "%s", original_line);
    }

    fclose(in);
    fclose(out);
    return 0;
}