#include "src/vm/main.h"
#include "hostcalls/main.h"
#include "main.h"
#include "src/utils/hash/main.h"
#include "src/vm/instructions/main.h"
#include "src/vm/registers/main.h"
#include "src/vm/types/main.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int CustomVM_run(struct CustomVM *vm) {
    if (vm->code.b == NULL || vm->code.len <= 0) {
        fprintf(stderr, "Invalid code\n");
        return -1;
    }

    vm->running = TRUE;

    vm->pc = 0;

    while (vm->running) {
        if (vm->pc > vm->code.len) break;
        CustomVM_opcode instruction;
        if (parseOp(vm->code, &vm->pc, &instruction) != 0) {
            fprintf(stderr, "Found invalid instruction\nAborting to avoid errors...\n");
            break;
        }

        switch (fnv1a((char *)instruction.mnemonic)) {
            case HASH_ADD: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr += *params.regB->ptr;
                break;
            }

            case HASH_SUB: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr -= *params.regB->ptr;
                break;
            }

            case HASH_SHL: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr <<= *params.immediate & 0x3f;
                break;
            }

            case HASH_SHR: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr >>= *params.immediate & 0x3f;
                break;
            }

            case HASH_XOR: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr ^= *params.regB->ptr;
                break;
            }

            case HASH_JMP: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (*params.immediate >= vm->code.len) {
                    fprintf(stderr, "Out of bounds: Invalid jump to 0x%016" PRIx64 "\nAborting...\n", *params.immediate);
                    return -1;
                }

                vm->pc = *params.immediate;
                break;
            }

            case HASH_MOV: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr = *params.regB->ptr;
                break;
            }

            case HASH_MOVI: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA"))
                    return -1;

                *params.regA->ptr = *params.immediate;
                break;
            }

            case HASH_MOVM: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 8) {
                    fprintf(stderr, "Out of bounds: Invalid access to memory at 0x%" PRIx16 "\nAborting...\n", *params.mem);
                    return -1;
                }

                *params.regA->ptr = vm->memory[*params.mem];
                break;
            }

            case HASH_PUSH: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_READABLE, instruction, "regA"))
                    return -1;

                if (vm->_rs >= STACK_SIZE) {
                    fprintf(stderr, "Out of bounds: Invalid stack insertion: index %" PRIu64 " out of range\nAborting...\n", vm->_rs + 1);
                    return -1;
                }

                vm->stack[vm->_rs++] = *params.regA->ptr;
                break;
            }

            case HASH_POP: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA"))
                    return -1;

                if (vm->_rs == 0) {
                    fprintf(stderr, "Out of bounds: Invalid stack outsertion: stack pointer is 0x00\nAborting...\n");
                    return -1;
                }

                *params.regA->ptr = vm->stack[--vm->_rs];
                break;
            }

            case HASH_HASH: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr = fnv1a_u64(*params.regB->ptr);
                break;
            }

            case HASH_CALL: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (vm->_cp >= CALLSTACK_SIZE) {
                    fprintf(stderr, "Out of bounds: Call stack overflow at 0x%04" PRIx64 " (cp=%" PRIu64 ")\nAborting...\n", vm->pc, vm->_cp);
                    return -1;
                }

                vm->callstack[vm->_cp++] = vm->pc;
                if (*params.immediate >= vm->code.len) {
                    fprintf(stderr, "Out of bounds: Invalid call to 0x%" PRIx64 ": Out of code range\nAborting...\n", *params.immediate);
                    return -1;
                }

                vm->pc = *params.immediate;
                break;
            }

            case HASH_RET: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA"))
                    return -1;

                if (vm->_cp == 0) {
                    fprintf(stderr, "Underflow: Call pointer is 0, can't go to addr 0 (corrupted binary?)\nAborting...\n");
                    return -1;
                }

                vm->_rt = *params.regA->ptr;
                vm->pc = vm->callstack[--vm->_cp];

                break;
            }

            case HASH_CMP_B: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_READABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                vm->_rc = *params.regB->ptr > *params.regA->ptr ? 0 : 1;
                break;
            }

            case HASH_CMP_L: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_READABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                vm->_rc = *params.regB->ptr < *params.regA->ptr ? 0 : 1;
                break;
            }

            case HASH_CMP_E: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_READABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                vm->_rc = *params.regB->ptr == *params.regA->ptr ? 0 : 1;
                break;
            }

            case HASH_JMPIF: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (*params.immediate >= vm->code.len) {
                    fprintf(stderr, "Out of bounds: Attempt to jump at 0x%016" PRIx64 " : out of code size", *params.immediate);
                    return -1;
                }

                if (vm->_rc == 0) {
                    vm->pc = *params.immediate;
                }

                break;
            }

            case HASH_JMPN: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (*params.immediate >= vm->code.len) {
                    fprintf(stderr, "Out of bounds: Attempt to jump at 0x%016" PRIx64 " : out of code size", *params.immediate);
                    return -1;
                }

                if (vm->_rc != 0) {
                    vm->pc = *params.immediate;
                }

                break;
            }

            case HASH_AND: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr &= *params.regB->ptr;
                break;
            }

            case HASH_OR: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr |= *params.regB->ptr;
                break;
            }

            case HASH_NOT: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA") ||
                    !verifyRegister(params.regB, REG_READABLE, instruction, "regB"))
                    return -1;

                *params.regA->ptr = ~(*params.regB->ptr);
                break;
            }

            case HASH_HOSTCALL: {
                if (
                    verifyRegister(&vm->regs[0], REG_READABLE, instruction, "id") ||
                    verifyRegister(&vm->regs[1], REG_READABLE, instruction, "r1") ||
                    verifyRegister(&vm->regs[2], REG_READABLE, instruction, "r2") ||
                    verifyRegister(&vm->regs[3], REG_READABLE, instruction, "r3") ||
                    verifyRegister(&vm->regs[4], REG_READABLE, instruction, "r4") ||
                    verifyRegister(&vm->regs[5], REG_READABLE, instruction, "r5"))
                    return -1;

                uint64_t id = *vm->regs[0].ptr;
                struct CustomVM_hostcall hcall;
                for (int i = 0; i < CUSTOMVM_HOSTCALLS_COUNT; i++) {
                    if (CustomVM_hostcalls[i].id == id) {
                        hcall = CustomVM_hostcalls[i];
                        break;
                    }
                }

                if (hcall.call == NULL || hcall.id < 0) {
                    fprintf(stderr, "Can't parse hostcall with id %" PRId64 "\nAborting...\n", id);
                    return -1;
                }

                struct CustomVM_hostcall_parameters r = {
                    .r1 = *vm->regs[1].ptr,
                    .r2 = *vm->regs[2].ptr,
                    .r3 = *vm->regs[3].ptr,
                    .r4 = *vm->regs[4].ptr,
                    .r5 = *vm->regs[5].ptr,

                };

                hcall.call(r, vm);
                break;
            }

            case HASH_LOAD: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 8) {
                    fprintf(stderr, "Out of bounds: Invalid write to 0x%" PRIx16 ": Out of memory size\nAborting...\n", *params.mem);
                    return -1;
                }

                uint64_t val = 0;
                for (int i = 0; i < 8; i++) {
                    uint64_t idx = *params.mem + i;
                    val |= ((uint64_t)vm->memory[idx]) << (i * 8);
                }

                *params.regA->ptr = val;
                break;
            }

            case HASH_STORE: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_READABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 8) {
                    fprintf(stderr, "Out of bounds: Invalid write to 0x%" PRIx16 ": Out of memory size\nAborting...\n", *params.mem);
                    return -1;
                }

                uchar_t buf[8];
                for (int i = 0; i < 8; i++) {
                    buf[i] = (*params.regA->ptr >> (i * 8)) & 0xff;
                }

                size_t addr = *params.mem;
                for (int i = 0; i < 8; i++) {
                    vm->memory[addr++] = buf[i];
                }

                break;
            }

            case HASH_LOAD8: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 1) {
                    fprintf(stderr, "Out of bounds: Invalid write to 0x%" PRIx16 ": Out of memory size\nAborting...\n", *params.mem);
                    return -1;
                }

                *params.regA->ptr = (uint64_t)vm->memory[*params.mem];
                break;
            }

            case HASH_LOAD16: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 2) {
                    fprintf(stderr, "Out of bounds: Invalid write to 0x%" PRIx16 ": Out of memory size\nAborting...\n", *params.mem);
                    return -1;
                }

                uint64_t val = 0;
                for (int i = 0; i < 2; i++) {
                    uint64_t idx = *params.mem + i;
                    val |= ((uint64_t)vm->memory[idx]) << (i * 8);
                }

                *params.regA->ptr = val;
                break;
            }

            case HASH_LOAD32: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_WRITEABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 4) {
                    fprintf(stderr, "Out of bounds: Invalid write to 0x%" PRIx16 ": Out of memory size\nAborting...\n", *params.mem);
                    return -1;
                }

                uint64_t val = 0;
                for (int i = 0; i < 4; i++) {
                    uint64_t idx = *params.mem + i;
                    val |= ((uint64_t)vm->memory[idx]) << (i * 8);
                }

                *params.regA->ptr = val;
                break;
            }

            case HASH_STORE8: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_READABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 1) {
                    fprintf(stderr, "Out of bounds: Invalid write to 0x%" PRIx16 ": Out of memory size\nAborting...\n", *params.mem);
                    return -1;
                }

                uchar_t buf = *params.regA->ptr & 0xff;
                vm->memory[*params.mem] = buf;

                break;
            }

            case HASH_STORE16: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_READABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 2) {
                    fprintf(stderr, "Out of bounds: Invalid write to 0x%" PRIx16 ": Out of memory size\nAborting...\n", *params.mem);
                    return -1;
                }

                uchar_t buf[2];
                for (int i = 0; i < 2; i++) {
                    buf[i] = (*params.regA->ptr >> (i * 8)) & 0xff;
                }

                size_t addr = *params.mem;
                for (int i = 0; i < 2; i++) {
                    vm->memory[addr++] = buf[i];
                }

                break;
            }

            case HASH_STORE32: {
                struct CustomVM_parameters params = parseParams(vm, instruction.fmt);
                if (!verifyRegister(params.regA, REG_READABLE, instruction, "regA"))
                    return -1;

                if (*params.mem > MEMORY_SIZE - 4) {
                    fprintf(stderr, "Out of bounds: Invalid write to 0x%" PRIx16 ": Out of memory size\nAborting...\n", *params.mem);
                    return -1;
                }

                uchar_t buf[4];
                for (int i = 0; i < 4; i++) {
                    buf[i] = (*params.regA->ptr >> (i * 8)) & 0xff;
                }

                size_t addr = *params.mem;
                for (int i = 0; i < 4; i++) {
                    vm->memory[addr++] = buf[i];
                }

                break;
            }
        }
    }

    return vm->exitcode;
}
