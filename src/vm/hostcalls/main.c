#include "src/vm/hostcalls/main.h"
#include "src/vm/registers/main.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

uint64_t CustomVM_hostcalls_write(struct CustomVM_hostcall_parameters r, struct CustomVM *vm) {
    int fd = (int)r.r1;            // FD
    size_t len = r.r2;             // Buf Len
    void *ptr = vm->memory + r.r3; // Buf ptr

    ssize_t w = write(fd, ptr, len);
    if (w <= 0) {
        // TODO: Create errint system (errno-like) and set errint to -EEOF or -EBADFD or -EFAULT
        return 0x00;
    }

    return w;
}

uint64_t CustomVM_hostcalls_read(struct CustomVM_hostcall_parameters r, struct CustomVM *vm) {
    int fd = (int)r.r1;            // FD
    size_t len = r.r2;             // Read len
    void *ptr = vm->memory + r.r3; // Ptr to write

    ssize_t re = read(fd, ptr, len);
    if (re <= 0) {
        // TODO: Create errint system (errno-like) and set errint to -EEOF or -EBADFD or -EFAULT
        return 0x00;
    }

    return re;
}

uint64_t CustomVM_hostcalls_exit(struct CustomVM_hostcall_parameters r, struct CustomVM *vm) {
    int exitVal = (int)r.r1;
    vm->running = FALSE;
    vm->exitcode = exitVal;

    return 0;
}

struct CustomVM_hostcall CustomVM_hostcalls[CUSTOMVM_HOSTCALLS_COUNT] = {
    {.id = 0, .label = "exit", .call = CustomVM_hostcalls_exit},
    {.id = 1, .label = "write", .call = CustomVM_hostcalls_write},
    {.id = 2, .label = "read", .call = CustomVM_hostcalls_read}

};
