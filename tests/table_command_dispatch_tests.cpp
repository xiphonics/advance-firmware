/*
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Copyright (c) 2024 xiphonics, inc.
 *
 * This file is part of the picoTracker firmware
 */

#include "Application/Instruments/NoneInstrument.h"
#include "Application/Player/Player.h"
#include "Application/Player/TablePlayback.h"
#include "doctest/doctest.h"
#include "stubs/PlayerCommandTestState.h"

namespace {
class CommandInstrument : public NoneInstrument {
public:
  void ProcessCommand(int channel, TrackerCommand command,
                      ushort value) override {
    ++calls;
    lastChannel = channel;
    lastCommand = command;
    lastValue = value;
  }
  uint32_t calls = 0;
  int lastChannel = -1;
  TrackerCommand lastCommand = TrackerCommand::InstrumentCommandNone;
  ushort lastValue = 0;
};

void ResetDispatchState() {
  Player::GetInstance();
  auto &state = GetPlayerCommandTestState();
  state.receiver = nullptr;
  state.voiceCalls = 0;
  state.playerCalls = 0;
  state.voiceHandled = true;
  state.playerHandled = false;
}

void Dispatch(Table &table, CommandInstrument &instrument,
              TablePlayerChange &change, int channel = 3) {
  TablePlayback playback;
  playback.Init(channel);
  playback.Start(&instrument, table, false);
  PlayerLastActiveCommandState lastActive{};
  playback.ProcessStep(change, NOTE_C3, lastActive);
}
} // namespace

TEST_CASE(
    "Table voice commands use the active mixer without reconstructing it") {
  ResetDispatchState();
  auto &state = GetPlayerCommandTestState();
  REQUIRE(state.owner != nullptr);
  const uint32_t constructions = state.mixerConstructions;
  for (TrackerCommand command : {TrackerCommand::InstrumentCommandVolume,
                                 TrackerCommand::InstrumentCommandPan,
                                 TrackerCommand::InstrumentCommandFilterCut}) {
    Table table;
    table.cmd1_[0] = command;
    table.param1_[0] = 0x42;
    CommandInstrument instrument;
    TablePlayerChange change{};
    Dispatch(table, instrument, change);
    CHECK(state.receiver == state.owner);
    CHECK(state.mixerConstructions == constructions);
    CHECK(state.channel == 3);
    CHECK(state.command == command);
    CHECK(state.value == 0x42);
    CHECK(instrument.calls == 0);
  }
  CHECK(state.voiceCalls == 3);
}

TEST_CASE("Unhandled table voice commands fall back to the instrument once") {
  ResetDispatchState();
  auto &state = GetPlayerCommandTestState();
  state.voiceHandled = false;
  Table table;
  table.cmd1_[0] = TrackerCommand::InstrumentCommandPan;
  table.param1_[0] = 0x61;
  CommandInstrument instrument;
  TablePlayerChange change{};
  Dispatch(table, instrument, change, 2);
  CHECK(state.receiver == state.owner);
  CHECK(state.voiceCalls == 1);
  CHECK(instrument.calls == 1);
  CHECK(instrument.lastChannel == 2);
  CHECK(instrument.lastCommand == TrackerCommand::InstrumentCommandPan);
  CHECK(instrument.lastValue == 0x61);
}

TEST_CASE("Local and player table commands do not reach voice dispatch") {
  ResetDispatchState();
  auto &state = GetPlayerCommandTestState();
  Table table;
  CommandInstrument instrument;
  TablePlayerChange change{};
  SUBCASE("Local kill updates lifetime without calling the player") {
    table.cmd1_[0] = TrackerCommand::InstrumentCommandKill;
    table.param1_[0] = 4;
    Dispatch(table, instrument, change);
    CHECK(change.timeToLive_ == 5);
    CHECK(state.playerCalls == 0);
  }
  SUBCASE("Player-handled tempo stops before voice dispatch") {
    state.playerHandled = true;
    table.cmd1_[0] = TrackerCommand::InstrumentCommandTempo;
    table.param1_[0] = 120;
    Dispatch(table, instrument, change);
    CHECK(state.playerCalls == 1);
  }
  CHECK(state.voiceCalls == 0);
  CHECK(instrument.calls == 0);
}
