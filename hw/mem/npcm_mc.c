/*
 * Nuvoton NPCM7xx/8xx Memory Controller stub
 *
 * Copyright 2020 Google LLC
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "qemu/osdep.h"

#include "hw/mem/npcm_mc.h"
#include "qapi/error.h"
#include "qemu/log.h"
#include "qemu/module.h"
#include "qemu/units.h"

#define NPCM7XX_MC_REGS_SIZE (4 * KiB)
#define NPCM8XX_MC_REGS_SIZE (8 * KiB)

static uint64_t npcm_mc_read(void *opaque, hwaddr addr, unsigned int size)
{
    NPCMMCClass *mmc = NPCM_MC_GET_CLASS(opaque);

    /*
     * Return a non-zero initial status at offset 0 so the boot block sees
     * that DDR training has already completed and skips training.
     */
    if (addr == 0) {
        return mmc->ctl0_val;
    }

    qemu_log_mask(LOG_UNIMP, "%s: mostly unimplemented\n", __func__);

    return 0;
}

static void npcm_mc_write(void *opaque, hwaddr addr, uint64_t v,
                          unsigned int size)
{
    qemu_log_mask(LOG_UNIMP, "%s: mostly unimplemented\n", __func__);
}

static const MemoryRegionOps npcm_mc_ops = {
    .read = npcm_mc_read,
    .write = npcm_mc_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    .valid = {
        .min_access_size = 4,
        .max_access_size = 4,
        .unaligned = false,
    },
};

static void npcm_mc_realize(DeviceState *dev, Error **errp)
{
    NPCMMCState *s = NPCM_MC(dev);
    NPCMMCClass *mmc = NPCM_MC_GET_CLASS(dev);

    memory_region_init_io(&s->mmio, OBJECT(s), &npcm_mc_ops, s, "regs",
                          mmc->regs_size);
    sysbus_init_mmio(SYS_BUS_DEVICE(s), &s->mmio);
}

static void npcm_mc_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    dc->realize = npcm_mc_realize;
}

static void npcm7xx_mc_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);
    NPCMMCClass *mmc = NPCM_MC_CLASS(klass);

    dc->desc = "NPCM7xx Memory Controller stub";
    mmc->regs_size = NPCM7XX_MC_REGS_SIZE;
    mmc->ctl0_val = 0x100;
}

static void npcm8xx_mc_class_init(ObjectClass *klass, const void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);
    NPCMMCClass *mmc = NPCM_MC_CLASS(klass);

    dc->desc = "NPCM8xx Memory Controller stub";
    mmc->regs_size = NPCM8XX_MC_REGS_SIZE;
    mmc->ctl0_val = 0x101;
}

static const TypeInfo npcm_mc_types[] = {
    {
        .name = TYPE_NPCM_MC,
        .parent = TYPE_SYS_BUS_DEVICE,
        .instance_size = sizeof(NPCMMCState),
        .class_size = sizeof(NPCMMCClass),
        .class_init = npcm_mc_class_init,
        .abstract = true,
    },
    {
        .name = TYPE_NPCM7XX_MC,
        .parent = TYPE_NPCM_MC,
        .class_init = npcm7xx_mc_class_init,
    },
    {
        .name = TYPE_NPCM8XX_MC,
        .parent = TYPE_NPCM_MC,
        .class_init = npcm8xx_mc_class_init,
    },
};
DEFINE_TYPES(npcm_mc_types);
