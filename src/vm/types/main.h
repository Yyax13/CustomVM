#pragma once

#include "src/types/main.h"
#include <stdint.h>

enum CustomVM_opcode_fmt {
    NONE,
    REG,
    REGREG,
    REGIMM,
    IMM,
    REGMEM,
    MEMREG
};

typedef struct {
    uchar_t opcode;
    char mnemonic[10];
    enum CustomVM_opcode_fmt fmt;
} CustomVM_opcode;

#define REG_READABLE (1 << 0)
#define REG_WRITEABLE (1 << 2)

typedef struct {
    uint64_t *ptr;
    char mnemonic[3];
    int caps;
} CustomVM_reg;

struct CustomVM_parameters {
    CustomVM_reg *regA;
    CustomVM_reg *regB;
    uint64_t *immediate;
    uint16_t *mem;
};

struct CustomVM_hostcall_parameters {
    uint64_t r1;
    uint64_t r2;
    uint64_t r3;
    uint64_t r4;
    uint64_t r5;
};

#ifndef STACK_SIZE
#define STACK_SIZE 8192
#endif

#ifndef CALLSTACK_SIZE
#define CALLSTACK_SIZE 4096
#endif

#ifndef MEMORY_SIZE
#define MEMORY_SIZE 65536
#endif

struct CustomVM {
    bool_t running;
    int exitcode;

    uint64_t _regs[8];
    uint64_t _rt;
    uint64_t _rc;
    uint64_t _rs;
    uint64_t _cp;

    CustomVM_reg regs[12];

    uint64_t stack[STACK_SIZE];
    uint64_t callstack[CALLSTACK_SIZE];

    uchar_t memory[MEMORY_SIZE];

    bytes_t code;
    uint64_t pc;
};

struct CustomVM_hostcall {
    uint64_t id;

    char label[12];
    uint64_t (*call)(struct CustomVM_hostcall_parameters, struct CustomVM *);
};
