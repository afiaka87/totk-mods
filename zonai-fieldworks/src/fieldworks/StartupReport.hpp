// Copyright (c) HanSoloBlaster, afiaka87
// Switch build only: the module's first log lines, written to the SD card (a console shows no debug output).
#pragma once

namespace fieldworks::report {

inline constexpr char kFile[] = "sdcard:/ZonaiFieldworks/startup-log.txt";

#if FIELDWORKS_SD_REPORT
// Called on every controller update. Writes the kept text when there is more of it.
void tick(unsigned now);
// Called with the count of game file loads so far. A start that fails before the first controller update
// still leaves a file: at set counts it logs the count and docked/handheld, then writes the text.
void fileLoaded(unsigned count);
#else
inline void tick(unsigned) {}
inline void fileLoaded(unsigned) {}
#endif

}  // namespace fieldworks::report
