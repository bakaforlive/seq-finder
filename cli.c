#include "cli.h"
#include <string.h>

enum sequence_type parse_arg(const char *arg) {
    if (strcmp(arg, "numbers") == 0) {
        return NUM;
    }
    if (strcmp(arg, "letters") == 0) {
        return LETTER;
    }
    if (strcmp(arg, "capital-letters") == 0) {
        return CAPITAL;
    }
    if (strcmp(arg, "lowercase-letters") == 0) {
        return LOWER;
    }
    if (strcmp(arg, "--help") == 0) {
        return HELP;
    }

    return UNDEFINED; 
}

void print_docs() {
    fputs("seq_finder - the longest sequences finder.\n"
            "Usage:\n"
            "\tseq_finder [arg1] < [text file]\n"
            "ARGUMENTS:\n"
            "\tnumber\n"
            "\tletters\n"
            "\tcapital-letters"
            "\tlowercase-letters\n", stderr);
}
