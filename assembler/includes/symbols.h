#ifndef __SYMBOLS_H__
#define __SYMBOLS_H__
#include "lexer.h"

typedef enum opcode_t {
    OPCODE_ADD,
    OPCODE_SUB,
    OPCODE_MUL,
    OPCODE_DIV,
    OPCODE_MOD,
    OPCODE_STP,
    OPCODE_LDI,
    OPCODE_ADR,
    OPCODE_SUR,
    OPCODE_INC,
    OPCODE_DEC,
    OPCODE_JMP,
    OPCODE_CMP,
    OPCODE_JE,
    OPCODE_STI,
    OPCODE_LDM,
    OPCODE_PUSH,
    OPCODE_POP
} opcode_t;

typedef struct {
    char         mnemonic[1024];
    opcode_t     opcode;
    int          num_operand;
    token_type_t left_operand_type;
    token_type_t right_operand_type;
} instruction_info_t;

static const instruction_info_t INSTRUCTIONS[] = {
    {"ADD", OPCODE_ADD, 2, NUMBER, NUMBER},
    {"SUB", OPCODE_SUB, 2, NUMBER, NUMBER},
    {"MUL", OPCODE_MUL, 2, NUMBER, NUMBER},
    {"DIV", OPCODE_DIV, 2, NUMBER, NUMBER},
    {"MOD", OPCODE_MOD, 2, NUMBER, NUMBER},
    {"STP", OPCODE_STP, 1, NUMBER, NONE},
    {"LDI", OPCODE_LDI, 2, REGISTER, NUMBER},
    {"ADR", OPCODE_ADR, 2, REGISTER, NUMBER},
    {"SUR", OPCODE_SUR, 2, REGISTER, NUMBER},
    {"INC", OPCODE_INC, 1, REGISTER, NONE},
    {"DEC", OPCODE_DEC, 1, REGISTER, NONE},
    {"JMP", OPCODE_JMP, 1, NUMBER, NONE},
    {"CMP", OPCODE_CMP, 2, REGISTER, REGISTER},
    {"JE", OPCODE_JE, 1, NUMBER, NONE},
    {"JZ", OPCODE_JE, 1, NUMBER, NONE},
    {"STI", OPCODE_STI, 2, NUMBER, NUMBER},
    {"LDM", OPCODE_LDM, 2, REGISTER, NUMBER},
    {"PUSH", OPCODE_PUSH, 1, NUMBER, NONE},
    {"POP", OPCODE_POP, 1, REGISTER, NONE},
};

#endif