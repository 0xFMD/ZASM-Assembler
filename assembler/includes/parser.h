#ifndef __parser_h__
#define __parser_h__

#include "../includes/symbols.h"

token_t        parse_operand(token_t token);

unsigned char* parse_instruction(token_t token);

#endif