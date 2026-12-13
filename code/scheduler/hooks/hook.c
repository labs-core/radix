/*
 * Copyright (C) 2025-2026 Manoel Augusto de Souza Serafim - Core Labs
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */

#include "scheduler/hooks/hook.h"
int value;
int value2 = 32;

void hook(void){
    value = 2;
    value2 = 2;
}