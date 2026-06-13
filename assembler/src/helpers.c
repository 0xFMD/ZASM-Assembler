#include "../includes/symbols.h"

char* get_token_color(token_t token) {
    switch (token.type) {
        case MNEMONIC: return "#cba6f7";
        case NUMBER: return "#fab387";
        case REGISTER: return "#f38ba8";
        case SYMBOL: return "#89dceb";
        default: return "#cdd6f4";
    }
}

void write_html(FILE* fh, token_t token) {

    switch (token.type) {
        case MNEMONIC: fprintf(fh, "<p><span style=\"color:%s\">%s</span> ", get_token_color(token), INSTRUCTIONS[token.value].mnemonic); break;
        case NUMBER: fprintf(fh, "<span style=\"color:%s\">%d</span>", get_token_color(token), token.value); break;
        case REGISTER: fprintf(fh, "<span style=\"color:%s\">R%d</span>", get_token_color(token), token.value); break;
        case SYMBOL: fprintf(fh, "<span style=\"color:%s\">%c</span>", get_token_color(token), token.value); break;
    }
}