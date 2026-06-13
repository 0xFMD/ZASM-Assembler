#include "../includes/lexer.h"
#include "../includes/parser.h"
#include "../includes/symbols.h"

#include <sys/stat.h>

#define COMMAND_NO_HTML   3
#define VALUE_BUFFER_SIZE 1024

int   g_current_value;
char* g_input_buffer;
int   g_current_index_buffer = 0;

#define read_char() (g_current_value = g_input_buffer[g_current_index_buffer++]);

token_t read_keyword() {
    char value_buffer[VALUE_BUFFER_SIZE];
    int  i = 0;
    while (isalpha(g_current_value) || isdigit(g_current_value)) {
        value_buffer[i++] = g_current_value;
        read_char();
    }
    value_buffer[i] = '\0';

    // register, starts with r and second char is number
    if (tolower(value_buffer[0]) == 'r' && isdigit(value_buffer[1])) {
        token_t token = {.type = REGISTER, .value = atoi(&value_buffer[1])};
        return token;
    }

    int instructions_len = sizeof(INSTRUCTIONS) / sizeof(instruction_info_t);

    for (i = 0; i < instructions_len; i++) {
        if (strcmp(value_buffer, INSTRUCTIONS[i].mnemonic) == 0) {
            token_t token = {.type = MNEMONIC, .value = i};
            return token;
        };
    }

    token_t token = {.type = ERROR, .value = -1};
    return token;
}
token_t read_number() {
    int  i = 0;
    char value_buffer[VALUE_BUFFER_SIZE];
    while (isdigit(g_current_value)) {
        value_buffer[i++] = g_current_value;
        read_char();
    }
    value_buffer[i] = '\0';

    token_t token = {.type = NUMBER, .value = atoi(value_buffer)};
    return token;
}

token_t read_symbol() {
    token_t token = {.type = SYMBOL, .value = g_current_value};
    read_char();
    return token;
}

token_t get_next_token() {
    // skip white space
    while (g_current_value == ' ' || g_current_value == '\t')
        read_char();

    // skip comment
    if (g_current_value == ';') {
        while (g_current_value != '\n')
            read_char();
    }

    if (g_current_value == '\n') {
        token_t token = {.type = NEW_LINE, .value = g_current_value};
        read_char();
        return token;
    }

    if (isdigit(g_current_value)) {
        return read_number();
    }

    if (isalpha(g_current_value)) {
        return read_keyword();
    }

    if (g_current_value == ',' || g_current_value == '[' || g_current_value == ']') {
        return read_symbol();
    }

    token_t token = {.type = ERROR, .value = -1};
    return token;
}

int main(int argc, char** argv) {

    FILE*       fh = fopen("input.zasm", "r");
    struct stat st;
    fstat(fileno(fh), &st);
    size_t file_size = st.st_size;
    g_input_buffer   = malloc(file_size);
    fread(g_input_buffer, file_size, 1, fh);
    fclose(fh);

    read_char();

    char file_name_arg[1024];
    char file_name[1024];

    if (argv[1][1] == 'c' && argc == COMMAND_NO_HTML) {
        strncpy(file_name_arg, argv[2], strchr(argv[2], '.') - argv[2]);
        sprintf(file_name, "%s.zx.html", file_name_arg);
        FILE* out = fopen(file_name, "w");

        fprintf(out,
                "<html><head>"
                "<title>%s</title>"
                "<style>body{ height:100vh;"
                "background:#1e1e2e;"
                "font-family:'Fira Code';padding:2rem}</style>"
                "</head><body>",
                file_name_arg);

        while (g_current_index_buffer < file_size) {
            token_t token = get_next_token();
            write_html(out, token);

            if (token.type == NEW_LINE) {
                fprintf(out, "</p>");
                continue;
            }
        }

        fprintf(out, "</p> </body> </html>");
        fclose(out);

    } else {
        strncpy(file_name_arg, argv[1], strchr(argv[1], '.') - argv[1]);
        sprintf(file_name, "%s.zx", file_name_arg);
        FILE* out = fopen(file_name, "wb");

        while (g_current_index_buffer < file_size) {
            token_t token = get_next_token();

            if (token.type == NEW_LINE)
                continue;

            unsigned char* ins = parse_instruction(token);
            fwrite(ins, 3, 1, out);
        }

        fclose(out);
    }

    free(g_input_buffer);
    return 0;
}
