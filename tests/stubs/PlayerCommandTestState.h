/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (c) 2024 xiphonics, inc.
 *
 * This file is part of the picoTracker firmware
 */

#ifndef PLAYER_COMMAND_TEST_STATE_H_
#define PLAYER_COMMAND_TEST_STATE_H_

#include "Foundation/Types/Types.h"

class PlayerMixer;

// Observe real table dispatch at the boundary with the stubbed audio engine.
struct PlayerCommandTestState {
  PlayerMixer *owner = nullptr;
  PlayerMixer *receiver = nullptr;
  uint32_t mixerConstructions = 0;
  uint32_t voiceCalls = 0;
  uint32_t playerCalls = 0;
  int channel = -1;
  TrackerCommand command = TrackerCommand::InstrumentCommandNone;
  ushort value = 0;
  bool voiceHandled = true;
  bool playerHandled = false;
};

PlayerCommandTestState &GetPlayerCommandTestState();

#endif
