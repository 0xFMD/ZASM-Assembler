#include "../includes/parser.h"
#include "../includes/lexer.h"

#define MAX_REGISTERS 3

token_t parse_operand(token_t token) {

    if (token.type == NUMBER) {
        return token;
    }

    if (token.type == REGISTER) {
        if (token.value > MAX_REGISTERS) {
            printf("unknown register\n");
            exit(1);
        }
        return token;
    }

    if (token.type == SYMBOL && token.value == '[') {
        token = get_next_token();
        if (token.type != NUMBER) {
            printf("error: expected address inside []\n");
            exit(1);
        }
        int address = token.value;
        token       = get_next_token();
        if (token.value != ']') {
            printf("error: forgot to close the bracket\n");
            exit(1);
        }
        token_t res = {.type = NUMBER, .value = address};
        return res;
    }

    token_t res = {.type = ERROR, .value = -1};
    return res;
}

unsigned char* parse_instruction(token_t token) {
    if (token.type != MNEMONIC) {
        printf("Syntax error");
        exit(1);
    }

    const instruction_info_t instruction_metadata = INSTRUCTIONS[token.value];

    unsigned char*           instruction = malloc(3 * sizeof(int));
    instruction[0]                       = instruction_metadata.opcode;
    token_type_t operands_type[2]        = {NONE, NONE};
    int          count_operand           = 0;

    token = get_next_token();

    token_t operand_token = parse_operand(token);
    instruction[1]        = operand_token.value;
    operands_type[0]      = operand_token.type;
    count_operand++;

    token = get_next_token();

    if (instruction_metadata.num_operand > 1 && token.value == ',') {
        token            = get_next_token();
        operand_token    = parse_operand(token);
        operands_type[1] = operand_token.type;
        instruction[2]   = operand_token.value;
        count_operand++;

        token = get_next_token();
    }

    if (instruction_metadata.num_operand != count_operand) {
        printf("Error: expects %d operands, got %d\n", instruction_metadata.num_operand, count_operand);
        exit(1);
    }

    if (operands_type[0] != instruction_metadata.left_operand_type || operands_type[1] != instruction_metadata.right_operand_type) {
        printf("wrong operand type for %s", instruction_metadata.mnemonic);
    }

    printf("%d, %d, %d,\n", instruction[0], instruction[1], instruction[2]);

    return instruction;
}