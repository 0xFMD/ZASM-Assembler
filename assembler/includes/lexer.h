#ifndef __lexer_h__
#define __lexer_h__

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum token_type_t {
    MNEMONIC,
    NUMBER,
    REGISTER,
    SYMBOL,
    NEW_LINE,
    ERROR,
    NONE
} token_type_t;

typedef struct token_t {
    token_type_t type;
    int          value;
} token_t;

token_t get_next_token();
token_t read_keyword();
token_t read_number();
token_t read_symbol();

void    write_html(FILE* fh, token_t token);
char*   get_token_color(token_t token);

#endif