#include "lexer.h"

#include "../include/token.h"
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    const char *source;
    int length;
    int start;
    int current;
    int line;
} Lexer;

static int is_at_end(Lexer *lexer) {
    return lexer->current >= lexer->length;
}

static char advance(Lexer *lexer) {
    return lexer->source[lexer->current++];
}

static char peek(Lexer *lexer) {
    if (is_at_end(lexer)) {
        return '\0';
    }
    return lexer->source[lexer->current];
}

static void skip_whitespace(Lexer *lexer) {
    while (!is_at_end(lexer)) {
        char c = peek(lexer);
        if (c == ' ' || c == '\r' || c == '\t' || c == '\n') {
            if (c == '\n') {
                lexer->line++;
            }
            advance(lexer);
        } else if (c == '/' && lexer->source[lexer->current + 1] == '/') {
            while (!is_at_end(lexer) && peek(lexer) != '\n') {
                advance(lexer);
            }
        } else {
            break;
        }
    }
}

static Token make_token(Lexer *lexer, TokenType type) {
    Token token;
    token.type = type;
    token.start = lexer->source + lexer->start;
    token.length = (int)(lexer->current - lexer->start);
    token.line = lexer->line;
    return token;
}

static Token error_token(Lexer *lexer, const char *message) {
    Token token;
    token.type = TOKEN_ERROR;
    token.start = message;
    token.length = (int)strlen(message);
    token.line = lexer->line;
    return token;
}

static Token string_token(Lexer *lexer) {
    while (!is_at_end(lexer) && peek(lexer) != '"') {
        if (peek(lexer) == '\n') {
            lexer->line++;
        }
        advance(lexer);
    }

    if (is_at_end(lexer)) {
        return error_token(lexer, "Unterminated string.");
    }

    advance(lexer);
    return make_token(lexer, TOKEN_STRING);
}

static Token identifier_token(Lexer *lexer) {
    while (!is_at_end(lexer) && (isalnum((unsigned char)peek(lexer)) || peek(lexer) == '_')) {
        advance(lexer);
    }

    int length = (int)(lexer->current - lexer->start);
    const char *start = lexer->source + lexer->start;

    if (length == 5 && strncmp(start, "sling", 5) == 0) {
        return make_token(lexer, TOKEN_SLING);
    }

    return error_token(lexer, "Unexpected identifier.");
}

static Token next_token(Lexer *lexer) {
    skip_whitespace(lexer);
    lexer->start = lexer->current;

    if (is_at_end(lexer)) {
        return make_token(lexer, TOKEN_EOF);
    }

    char c = advance(lexer);

    if (c == '"') {
        return string_token(lexer);
    }

    if (isalpha((unsigned char)c) || c == '_') {
        return identifier_token(lexer);
    }

    return error_token(lexer, "Unexpected character.");
}

static void print_token(Token token) {
    if (token.type == TOKEN_ERROR) {
        printf("TOKEN_ERROR %.*s\n", token.length, token.start);
        return;
    }

    if (token.type == TOKEN_EOF) {
        printf("TOKEN_EOF\n");
        return;
    }

    printf("%s %.*s\n", token_type_name(token.type), token.length, token.start);
}

int lexer_print_tokens(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", path);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    if (file_size < 0) {
        fprintf(stderr, "Error: could not read file '%s'\n", path);
        fclose(file);
        return 1;
    }

    char *source = (char *)malloc((size_t)file_size + 1);
    if (source == NULL) {
        fprintf(stderr, "Error: out of memory\n");
        fclose(file);
        return 1;
    }

    size_t read_count = fread(source, 1, (size_t)file_size, file);
    source[read_count] = '\0';
    fclose(file);

    Lexer lexer;
    lexer.source = source;
    lexer.length = (int)read_count;
    lexer.start = 0;
    lexer.current = 0;
    lexer.line = 1;

    for (;;) {
        Token token = next_token(&lexer);
        print_token(token);
        if (token.type == TOKEN_EOF || token.type == TOKEN_ERROR) {
            break;
        }
    }

    free(source);
    return 0;
}
