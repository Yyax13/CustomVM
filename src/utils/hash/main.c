#include "src/utils/hash/main.h"
#include <stdint.h>

uint64_t fnv1a(const char *s) {
    uint64_t hash = 1469598103934665603ULL; // offset basis

    while (*s) {
        hash ^= (unsigned char)*s++;
        hash *= 1099511628211ULL; // FNV prime
    }

    return hash;
}

uint64_t fnv1a_u64(const uint64_t data) {
    uint64_t hash = 1469598103934665603ULL; // offset basis

    char buf[8] = {0x00};
    for (int i = 0; i < 8; i++) {
        buf[i] = (data >> (i * 8)) & 0xFF;
    }

    char *s = buf;

    while (*s) {
        hash ^= (unsigned char)*s++;
        hash *= 1099511628211ULL; // FNV prime
    }

    return hash;
}
