/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (c) 2024 xiphonics, inc.
 *
 * This file is part of the picoTracker firmware
 */
#include "Adapters/adv/system/boardRevision.h"
#include "doctest/doctest.h"

TEST_CASE("Board revision decoding ignores the build type") {
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC, 0x72020200) == 2);
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC, 0x62020200) == 2);
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC, 0x64020103) == 2);
}

TEST_CASE("Missing board metadata decodes to the legacy revision") {
  CHECK(advDecodeBoardRevision(0xFFFFFFFF, 0xFFFFFFFF) == 0);
  CHECK(advDecodeBoardRevision(0, 0) == 0);
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC ^ 1, 0x72020200) == 0);
}

TEST_CASE("Board revision decoding returns only the major version") {
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC, 0x72010000) == 1);
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC, 0x7201FFFF) == 1);
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC, 0x72020000) == 2);
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC, 0x7202FFFF) == 2);
  CHECK(advDecodeBoardRevision(ADV_BOARD_INFO_MAGIC, 0x72030000) == 3);
}
