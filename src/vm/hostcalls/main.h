#pragma once

#include "vm/types/main.h"
#include <stdint.h>

#define CUSTOMVM_HOSTCALLS_COUNT 3

uint64_t CustomVM_hostcalls_write(struct CustomVM_hostcall_parameters r, struct CustomVM *vm);
uint64_t CustomVM_hostcalls_read(struct CustomVM_hostcall_parameters r, struct CustomVM *vm);
uint64_t CustomVM_hostcalls_exit(struct CustomVM_hostcall_parameters r, struct CustomVM *vm);

extern struct CustomVM_hostcall CustomVM_hostcalls[CUSTOMVM_HOSTCALLS_COUNT];
