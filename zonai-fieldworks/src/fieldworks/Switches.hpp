// Copyright (c) HanSoloBlaster, afiaka87
// Per-member on/off switches, stored on the SD card for all saves and off until the player turns a member on.
#pragma once

#include <cstddef>
#include <cstdint>

#include "totk/suite/Member.hpp"
#include "wheel/WheelPage.hpp"

namespace fieldworks::switches {

inline constexpr char kFile[] = "sdcard:/ZonaiFieldworks/settings.txt";

// `supportedVersion`: every member supports this game version, so one that could not start was blocked by
// a cheat or another mod.
void configure(const totk::suite::Member* members, const char* const* icons, const bool* supported,
               std::size_t count, bool supportedVersion);

// Two lines of plain text shown once at the top of the screen, a few seconds after the switches are read.
// It is drawn with Zonai Survey's label text; false when Survey could not start, so nothing can be drawn.
bool setNotice(const char* line1, const char* line2);

// Called on every controller update, before the members' own controller hooks.
void tick();

// True while the member's hooks run its code, including its stop time (false until the file is read).
bool active(std::size_t member);

const botw_abilities::wheel::ExtraPage* wheelPage();

}  // namespace fieldworks::switches
