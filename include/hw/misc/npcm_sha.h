/*
 * Nuvoton NPCM SHA Hardware Accelerator
 *
 * Copyright (c) Nuvoton Technology Corporation.
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef NPCM_SHA_H
#define NPCM_SHA_H

#include "hw/core/sysbus.h"
#include "qom/object.h"

typedef struct NPCM8xxSHACtx NPCM8xxSHACtx;

struct NPCM8xxSHAState {
    SysBusDevice parent_obj;
    MemoryRegion iomem;
    uint8_t sha_ctr_sts;
    uint8_t sha_cfg;
    uint8_t sha512_ctr_sts;
    uint8_t sha512_cmd;
    /* for SHA-512 module */
    uint32_t sha512_bytes_index; /* used for load sha512 state, and read data */
    NPCM8xxSHACtx *ctx;
};

#define TYPE_NPCM8XX_SHA "npcm8xx-sha"
OBJECT_DECLARE_SIMPLE_TYPE(NPCM8xxSHAState, NPCM8XX_SHA)

#endif  /* NPCM_SHA_H */
