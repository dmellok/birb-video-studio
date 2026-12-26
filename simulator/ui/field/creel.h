// Copyright (c) 2026 Kayden D'Mello | SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
#pragma once
#include "pixeon/field.h"

/* Field save slot 5, version 1. */
typedef struct {
    uint32_t version;
    px_find_t best[PX_SPECIES + 1], latest, tiny, rare;
    uint16_t streak, longest, total;
    uint8_t favourite[PX_SPECIES+1], touch_only;
} px_creel_t;
