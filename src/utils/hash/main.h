#pragma once

#include "src/types/main.h"
#include <stdint.h>

uint64_t fnv1a(const char *data);
uint64_t fnv1a_u64(const uint64_t data);
