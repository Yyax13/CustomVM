#include "src/vm/registers/main.h"
#include "main.h"

#include <stdio.h>
#include <string.h>

struct CustomVM_parameters parseParams(struct CustomVM *vm, enum CustomVM_opcode_fmt fmt) {
    struct CustomVM_parameters out;
    switch (fmt) {
        case NONE:
            out.regA = NULL;
            out.regB = NULL;
            out.immediate = NULL;
            out.mem = NULL;
            break;

        case REG:
            *out.regA = vm->regs[(vm->code.b[vm->pc] >> 4) & 0xf];
            out.regB = NULL;
            out.immediate = NULL;
            out.mem = NULL;

            vm->pc += 1;

            break;

        case REGREG:
            *out.regA = vm->regs[(vm->code.b[vm->pc] >> 4) & 0xf];
            *out.regB = vm->regs[vm->code.b[vm->pc] & 0x0f];
            out.immediate = NULL;
            out.mem = NULL;

            vm->pc += 1;

            break;

        case REGIMM: {
            *out.regA = vm->regs[(vm->code.b[vm->pc++] >> 4) & 0xf];
            out.regB = NULL;

            uint64_t imm = 0;
            for (int i = 0; i < 8; i++) {
                imm |= ((uint64_t)vm->code.b[vm->pc++]) << (i * 8);
            }

            *out.immediate = imm;
            out.mem = NULL;
            break;
        }

        case IMM: {
            out.regA = NULL;
            out.regB = NULL;

            uint64_t imm = 0;
            for (int i = 0; i < 8; i++) {
                imm |= ((uint64_t)vm->code.b[vm->pc++]) << (i * 8);
            }

            *out.immediate = imm;
            out.mem = NULL;
            break;
        }

        case REGMEM: {
            *out.regA = vm->regs[(vm->code.b[vm->pc++] >> 4) & 0xf];
            out.regB = NULL;
            out.immediate = NULL;
            *out.mem = vm->code.b[vm->pc] | (vm->code.b[vm->pc + 1] << 8);

            vm->pc += 2;

            break;
        }

        case MEMREG: {
            out.regB = NULL;
            out.immediate = NULL;
            *out.mem = vm->code.b[vm->pc] | (vm->code.b[vm->pc + 1] << 8);

            vm->pc += 2;

            *out.regA = vm->regs[(vm->code.b[vm->pc++] >> 4) & 0xf];

            break;
        }
    }

    return out;
}

void CustomVM_init_regs(struct CustomVM *vm) {
    vm->_rs = 0x00;
    vm->_cp = 0x00;
    vm->_rc = 0x00;
    vm->_rt = 0x00;
    memset(vm->_regs, 0x00, sizeof(vm->_regs));

    vm->regs[0] = (CustomVM_reg){.ptr = &vm->_regs[0], .mnemonic = "r0", .caps = (REG_READABLE | REG_WRITEABLE)};
    vm->regs[1] = (CustomVM_reg){.ptr = &vm->_regs[1], .mnemonic = "r1", .caps = (REG_READABLE | REG_WRITEABLE)};
    vm->regs[2] = (CustomVM_reg){.ptr = &vm->_regs[2], .mnemonic = "r2", .caps = (REG_READABLE | REG_WRITEABLE)};
    vm->regs[3] = (CustomVM_reg){.ptr = &vm->_regs[3], .mnemonic = "r3", .caps = (REG_READABLE | REG_WRITEABLE)};
    vm->regs[4] = (CustomVM_reg){.ptr = &vm->_regs[4], .mnemonic = "r4", .caps = (REG_READABLE | REG_WRITEABLE)};
    vm->regs[5] = (CustomVM_reg){.ptr = &vm->_regs[5], .mnemonic = "r5", .caps = (REG_READABLE | REG_WRITEABLE)};
    vm->regs[6] = (CustomVM_reg){.ptr = &vm->_regs[6], .mnemonic = "r6", .caps = (REG_READABLE | REG_WRITEABLE)};
    vm->regs[7] = (CustomVM_reg){.ptr = &vm->_regs[7], .mnemonic = "r7", .caps = (REG_READABLE | REG_WRITEABLE)};
    vm->regs[8] = (CustomVM_reg){.ptr = &vm->_rt, .mnemonic = "rt", .caps = (REG_READABLE)};
    vm->regs[9] = (CustomVM_reg){.ptr = &vm->_rc, .mnemonic = "rc", .caps = (REG_READABLE)};
    vm->regs[10] = (CustomVM_reg){.ptr = &vm->_rs, .mnemonic = "rs", .caps = (REG_READABLE)};
    vm->regs[11] = (CustomVM_reg){.ptr = &vm->_cp, .mnemonic = "cp", .caps = 0x00};
}

void printRegError(CustomVM_opcode op, const char *operand, CustomVM_reg *reg, int err) {
    if (err == 0) {
        return;
    }

    fprintf(stderr, "[%s] Invalid access on %s (%s): ", op.mnemonic, operand, reg->mnemonic);

    if (err & ERR_REG_NO_READ) fprintf(stderr, "not readable ");
    if (err & ERR_REG_NO_WRITE) fprintf(stderr, "not writeable");

    fprintf(stderr, "\nAborting\n");
    return;
}

bool_t verifyRegister(CustomVM_reg *reg, int required, CustomVM_opcode op, const char *operand) {
    int err = 0;

    if ((required & REG_READABLE) && !(reg->caps & REG_READABLE)) {
        err |= ERR_REG_NO_READ;
    }

    if ((required & REG_WRITEABLE) && !(reg->caps & REG_WRITEABLE)) {
        err |= ERR_REG_NO_WRITE;
    }

    printRegError(op, operand, reg, err);
    return err == 0 ? TRUE : FALSE;
}

void CustomVM_init_stacks(struct CustomVM *vm) {
    memset(vm->stack, 0x00, STACK_SIZE);
    memset(vm->callstack, 0x00, CALLSTACK_SIZE);
}

void CustomVM_init_mem(struct CustomVM *vm) {
    memset(vm->memory, 0x00, MEMORY_SIZE);
}
