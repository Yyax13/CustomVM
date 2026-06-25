#include "src/vm/instructions/main.h"

int parseOp(bytes_t code, uint64_t *PC, CustomVM_opcode *out) {
    for (int i = 0; i < CUSTOMVM_INTRUCTIONS_COUNT; i++) {
        if (CustomVM_instructions[i].opcode == code.b[*PC]) {
            *out = CustomVM_instructions[i];
            *PC += 1;
            return 0;
        }
    }

    return -1;
}
