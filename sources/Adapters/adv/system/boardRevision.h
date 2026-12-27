/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (c) 2024 xiphonics, inc.
 *
 * This file is part of the picoTracker firmware
 */
#ifndef ADV_BOARD_REVISION_H
#define ADV_BOARD_REVISION_H

#include <stdint.h>

// Matches .board_info in the bootloader's STM32H743XX_FLASH.ld. This is
// metadata inside the bootloader at 0x081E0000, not its vector table.
#define ADV_BOARD_INFO_ADDRESS UINT32_C(0x081E02B4)
#define ADV_BOARD_INFO_MAGIC UINT32_C(0xDEADC0D3)

typedef struct {
  uint32_t magic;
  uint32_t version;
} AdvBoardInfo;

// The bootloader packs type, major, minor, patch into four bytes. Ignore the
// release/beta/debug type and minor/patch bytes: peripherals use the major
// board revision directly. Missing metadata on older bootloaders is represented
// by revision zero.
static inline uint8_t advDecodeBoardRevision(uint32_t magic, uint32_t version) {
  if (magic != ADV_BOARD_INFO_MAGIC) {
    return 0;
  }
  return (uint8_t)(version >> 16);
}

static inline uint8_t advReadBoardRevision(void) {
  const volatile AdvBoardInfo *info =
      (const volatile AdvBoardInfo *)(uintptr_t)ADV_BOARD_INFO_ADDRESS;
  const uint32_t magic = info->magic;
  if (magic != ADV_BOARD_INFO_MAGIC) {
    return 0;
  }
  return advDecodeBoardRevision(magic, info->version);
}

#endif
