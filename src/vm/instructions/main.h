#pragma once

#include "main.h"
#include "src/vm/types/main.h"

#define CUSTOMVM_INTRUCTIONS_COUNT 31

#define HASH_ADD (uint64_t)16240523763164386054
#define HASH_SUB (uint64_t)6402817197602594727
#define HASH_SHL (uint64_t)6421060294534276364
#define HASH_SHR (uint64_t)6421084483790097006
#define HASH_XOR (uint64_t)13413981735910891464
#define HASH_JMP (uint64_t)1978233972775077542
#define HASH_MOV (uint64_t)5098912955117165643
#define HASH_MOVI (uint64_t)11721596709904289222
#define HASH_MOVM (uint64_t)11721601107950802066
#define HASH_PUSH (uint64_t)10745594503832104503
#define HASH_POP (uint64_t)8221799756808322982
#define HASH_HASH (uint64_t)1327287568638592803
#define HASH_CALL (uint64_t)7791294049635081843
#define HASH_RET (uint64_t)7162805132388683282
#define HASH_CMP_B (uint64_t)10278592770136977444
#define HASH_CMP_L (uint64_t)10278581775020695334
#define HASH_CMP_E (uint64_t)10278591670625349233
#define HASH_JMPIF (uint64_t)17244561600598316833
#define HASH_JMPN (uint64_t)9551515719925122520
#define HASH_AND (uint64_t)16246201641211332308
#define HASH_OR (uint64_t)11227010979969148546
#define HASH_NOT (uint64_t)4603186043049595572
#define HASH_HOSTCALL (uint64_t)3053340149847219377
#define HASH_LOAD (uint64_t)10361290870769342531
#define HASH_STORE (uint64_t)2478239207231927580
#define HASH_LOAD8 (uint64_t)704502690531662081
#define HASH_LOAD16 (uint64_t)1094970671298176128
#define HASH_LOAD32 (uint64_t)1093136685902698630
#define HASH_STORE8 (uint64_t)17433286257811475500
#define HASH_STORE16 (uint64_t)12057818891874865011
#define HASH_STORE32 (uint64_t)12059811206944804893

/*
 * cmp_b -> compare A bigger than B -> cmp_b A, B
 * cmp_l -> compare A lower than B -> cmp_l A, B
 * cmp_e -> compare A equal B -> cmp_3 A, B
 *
 * jmpif -> jump if rc != 0x00
 * jmpn -> jump if rc == 0x00
 *
 * hostcall format:
 *  r0 = hostcall id
 *  r1 = arg 1
 *  r2 = arg 2
 *  r3 = arg 3
 */
static const CustomVM_opcode CustomVM_instructions[CUSTOMVM_INTRUCTIONS_COUNT] = {
    {.opcode = 0x61, .mnemonic = "add", .fmt = REGREG},
    {.opcode = 0x62, .mnemonic = "sub", .fmt = REGREG},
    {.opcode = 0x63, .mnemonic = "shl", .fmt = REGIMM},
    {.opcode = 0x64, .mnemonic = "shr", .fmt = REGIMM},
    {.opcode = 0x65, .mnemonic = "xor", .fmt = REGREG},
    {.opcode = 0x66, .mnemonic = "jmp", .fmt = IMM},
    {.opcode = 0x31, .mnemonic = "mov", .fmt = REGREG},
    {.opcode = 0x0d, .mnemonic = "movi", .fmt = REGIMM},
    {.opcode = 0x43, .mnemonic = "movm", .fmt = REGMEM},
    {.opcode = 0x32, .mnemonic = "push", .fmt = REG},
    {.opcode = 0x33, .mnemonic = "pop", .fmt = REG},
    {.opcode = 0x34, .mnemonic = "hash", .fmt = REGREG},
    {.opcode = 0x35, .mnemonic = "call", .fmt = IMM},
    {.opcode = 0x36, .mnemonic = "ret", .fmt = REG},
    {.opcode = 0x37, .mnemonic = "cmp_b", .fmt = REGREG},
    {.opcode = 0x38, .mnemonic = "cmp_l", .fmt = REGREG},
    {.opcode = 0x39, .mnemonic = "cmp_e", .fmt = REGREG},
    {.opcode = 0x1a, .mnemonic = "jmpif", .fmt = IMM},
    {.opcode = 0xff, .mnemonic = "jmpn", .fmt = IMM},
    {.opcode = 0x0a, .mnemonic = "and", .fmt = REGREG},
    {.opcode = 0x20, .mnemonic = "or", .fmt = REGREG},
    {.opcode = 0x24, .mnemonic = "not", .fmt = REGREG},
    {.opcode = 0x41, .mnemonic = "hostcall", .fmt = NONE},
    {.opcode = 0x42, .mnemonic = "load", .fmt = REGMEM},
    {.opcode = 0x43, .mnemonic = "store", .fmt = MEMREG},
    {.opcode = 0x44, .mnemonic = "load8", .fmt = REGMEM},
    {.opcode = 0x45, .mnemonic = "load16", .fmt = REGMEM},
    {.opcode = 0x46, .mnemonic = "load32", .fmt = REGMEM},
    {.opcode = 0x7f, .mnemonic = "store8", .fmt = MEMREG},
    {.opcode = 0x1b, .mnemonic = "store16", .fmt = MEMREG},
    {.opcode = 0x08, .mnemonic = "store32", .fmt = MEMREG},

};

int parseOp(bytes_t code, uint64_t *PC, CustomVM_opcode *out);
