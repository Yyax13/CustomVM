#pragma once

#include "src/vm/main.h"
#include "src/vm/types/main.h"

void CustomVM_init(struct CustomVM *vm);
int CustomVM_run(struct CustomVM *vm);
