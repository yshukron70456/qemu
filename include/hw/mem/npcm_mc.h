/*
 * Nuvoton NPCM7xx/8xx Memory Controller stub
 *
 * Copyright 2020 Google LLC
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef NPCM_MC_H
#define NPCM_MC_H

#include "system/memory.h"
#include "hw/core/sysbus.h"
#include "qom/object.h"

/**
 * struct NPCMMCState - Device state for the memory controller.
 * @parent: System bus device.
 * @mmio: Memory region through which registers are accessed.
 */
struct NPCMMCState {
    SysBusDevice parent;

    MemoryRegion mmio;
};

struct NPCMMCClass {
    SysBusDeviceClass parent;

    size_t regs_size;
    uint32_t ctl0_val;
};

#define TYPE_NPCM_MC "npcm-mc"
OBJECT_DECLARE_TYPE(NPCMMCState, NPCMMCClass, NPCM_MC)

#define TYPE_NPCM7XX_MC "npcm7xx-mc"
#define TYPE_NPCM8XX_MC "npcm8xx-mc"

#endif /* NPCM_MC_H */
