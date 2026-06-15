#include "../include/token.h"

const char *token_type_name(TokenType type) {
    switch (type) {
        case TOKEN_EOF:    return "TOKEN_EOF";
        case TOKEN_SLING:  return "TOKEN_SLING";
        case TOKEN_STRING: return "TOKEN_STRING";
        case TOKEN_ERROR:  return "TOKEN_ERROR";
    }
    return "TOKEN_UNKNOWN";
}
