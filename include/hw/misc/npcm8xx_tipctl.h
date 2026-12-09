/*
 * Nuvoton NPCM8xx TIP Controller
 *
 * Copyright 2025 Google LLC
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef NPCM8XX_TIPCTL_H
#define NPCM8XX_TIPCTL_H

#include "hw/core/sysbus.h"
#include "qom/object.h"

struct NPCM8xxTIPCTLState {
    SysBusDevice parent;

    MemoryRegion iomem;
};

#define TYPE_NPCM8XX_TIPCTL "npcm8xx-tipctl"
OBJECT_DECLARE_SIMPLE_TYPE(NPCM8xxTIPCTLState, NPCM8XX_TIPCTL)

#endif /* NPCM8XX_TIPCTL_H */
