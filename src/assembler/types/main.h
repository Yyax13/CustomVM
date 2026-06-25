#pragma once

#include "src/types/main.h"
#include <stddef.h>
#include <stdint.h>

enum LabelType {
    LAB_CONST,
    LAB_DATA,
    LAB_CODE
};

struct Label {
    char *name;
    enum LabelType type;
    uint64_t value;
    bool_t defined;
};

enum TokenType {
    TOK_INSTR,
    TOK_REG,
    TOK_LABEL,
    TOK_COMMA,
    TOK_COLON,
    TOK_NEWLINE,
    TOK_IDENTIFIER,
    TOK_EOF
};

struct Token {
    enum TokenType type;
    char *lexeme;
    int value;
};

struct Lexer {
    const char *src;
    size_t pos;
    char current;
};
