// SPDX-License-Identifier: MIT
// Copyright (c) HanSoloBlaster, afiaka87
// Recognises the running game build from a few instruction words. A cheat or mod may have rewritten
// some, so a few may differ as long as only one build fits. Each feature still checks the code it hooks.
#pragma once
#include <bit>
#include <cstddef>
#include <cstdint>

namespace totk::core {

// How many identity words may differ: 2 of 6 or more, 1 of 4 or 5, none of fewer.
constexpr unsigned spareWords(std::size_t count) { return count >= 6 ? 2 : count >= 4 ? 1 : 0; }

// One bit per identity word that is out of range or reads differently.
template <class Identity, class ReadWord>
constexpr unsigned changedWords(const Identity& identity, std::size_t textSize, ReadWord&& readWord) {
    unsigned changed = 0, bit = 1;
    for (const auto& site : identity) {
        if (site.offset < 0 || static_cast<std::size_t>(site.offset) + 4 > textSize ||
            readWord(site.offset) != site.word)
            changed |= bit;
        bit <<= 1;
    }
    return changed;
}

// The only build with at most spareWords() changed identity words; null when none or several qualify.
template <class Games, class ReadWord>
constexpr auto selectBuild(const Games& games, std::size_t textSize, ReadWord&& readWord)
    -> decltype(&*games.begin()) {
    decltype(&*games.begin()) match = nullptr;
    for (const auto& game : games) {
        const unsigned changed = changedWords(game.identity, textSize, readWord);
        if (static_cast<unsigned>(std::popcount(changed)) > spareWords(game.identity.size())) continue;
        if (match) return nullptr;
        match = &game;
    }
    return match;
}

}  // namespace totk::core
