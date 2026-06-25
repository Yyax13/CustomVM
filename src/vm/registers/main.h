#pragma once

#include "src/types/main.h"
#include "src/vm/types/main.h"
#include <stdint.h>

extern uint64_t CustomVM_registers_ptr[8];
extern uint64_t CustomVM_registers_rc;

#define STACK_SIZE 8192

extern uint64_t CustomVM_stack[STACK_SIZE];
extern uint64_t CustomVM_registers_rs;

#define CALLSTACK_SIZE 4096

extern uint64_t CustomVM_callstack[CALLSTACK_SIZE];
extern uint64_t CustomVM_registers_cp;
extern uint64_t CustomVM_registers_rt;

extern const CustomVM_reg CustomVM_registers[12];

#define MEMORY_SIZE 65536

extern uchar_t CustomVM_memory[MEMORY_SIZE];

#define ERR_REG_OK 0
#define ERR_REG_NO_READ (1 << 0)
#define ERR_REG_NO_WRITE (1 << 1)

void CustomVM_init_regs(struct CustomVM *vm);
void CustomVM_init_stacks(struct CustomVM *vm);
void CustomVM_init_mem(struct CustomVM *vm);
bool_t verifyRegister(CustomVM_reg *reg, int required, CustomVM_opcode op, const char *operand);
struct CustomVM_parameters parseParams(struct CustomVM *vm, enum CustomVM_opcode_fmt fmt);
