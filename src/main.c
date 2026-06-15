/*
 * Spider Script — bootstrap host in C.
 * Task 5: lexer prints tokens.
 */

#include <stdio.h>

#include "lexer.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: ./spiderscript <file.web>\n");
        return 1;
    }

    return lexer_print_tokens(argv[1]);
}
