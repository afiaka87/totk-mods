// SPDX-License-Identifier: MIT
// Copyright (c) HanSoloBlaster, afiaka87
// The notice shown when a cheat or mod changed game code a member needs: line one names the likely cause
// and the members, line two what was turned off. Plain basic-Latin text, free of game code for host tests.
#pragma once

#include <cstddef>
#include <cstdint>

namespace fieldworks::pure {

inline constexpr std::size_t kNoticeLine = 96;  // 95 characters and the terminator
inline constexpr std::size_t kIdentitySpots = 6;
inline constexpr std::size_t kMaxConflicts = 24;
inline constexpr std::size_t kNoMember = ~std::size_t{0};

// What each game-identification word belongs to, in arrowbound::profiles::Game::identity order.
inline constexpr const char* kSpotNames[kIdentitySpots]{"bow", "bow", "paraglider", "paraglider", "jump", "climbing"};

// One failed code check, as a member reported it (totk::suite::reportDiffers).
struct Conflict {
    std::size_t member = kNoMember;  // the member that was installing; kNoMember after start-up
    const char* owner = nullptr;     // the member's log name
    const char* part = nullptr;      // what the player loses, or null
    std::uintptr_t offset = 0;       // place in the game's code; 0 when unknown
    std::uint32_t found = 0;
};

// Cheats and mods known to rewrite a place Fieldworks' members check. 1.2.1 offsets.
struct KnownCause {
    std::uintptr_t offset121;
    const char* name;
};
inline constexpr KnownCause kKnownCauses[]{
    {0x107EA8C, "Jump Higher / Jump Boost cheat"},
};

// Names for the parts of a member that log under their own name.
struct OwnerName {
    const char* owner;
    const char* name;
};
inline constexpr OwnerName kOwnerNames[]{
    {"champions", "Champion abilities"}, {"remote-bomb", "Remote Bomb"}, {"cryonis", "Cryonis"},
    {"stasis", "Stasis"},                {"wolf-link", "Wolf Link"},     {"arrowbound", "Arrowbound"},
};

struct NoticeInput {
    unsigned changedSpots = 0;                    // one bit per identification word that reads differently
    const std::ptrdiff_t* spotOffsets = nullptr;  // kIdentitySpots code offsets, or null
    unsigned refused = 0;                         // one bit per member that could not start
    const Conflict* conflicts = nullptr;
    std::size_t conflictCount = 0;
    const char* const* memberNames = nullptr;
    std::size_t members = 0;
    // False on a game version some members do not support, where refusals and failed checks are expected
    // and are not reported.
    bool supportedVersion = true;
    bool game121 = true;
};

struct Notice {
    char lines[2][kNoticeLine]{};
    bool shown = false;
};

namespace detail {
inline std::size_t length(const char* text) {
    std::size_t n = 0;
    while (text && text[n]) ++n;
    return n;
}
inline bool same(const char* a, const char* b) {
    if (!a || !b) return a == b;
    while (*a && *a == *b) ++a, ++b;
    return *a == *b;
}
struct Line {
    char* out;
    std::size_t at = 0;
    void add(const char* text) {
        for (; text && *text && at + 1 < kNoticeLine; ++text) out[at++] = *text;
        out[at] = '\0';
    }
    void reset() { out[at = 0] = '\0'; }
    std::size_t room() const { return kNoticeLine - 1 - at; }
};
// A list written "A", "A and B" or "A, B and C".
struct List {
    static constexpr std::size_t kMost = 12;
    const char* prefix[kMost]{};
    const char* items[kMost]{};
    std::size_t count = 0;
    void add(const char* item, const char* before = nullptr) {
        for (std::size_t i = 0; i < count; ++i)
            if (same(items[i], item) && same(prefix[i], before)) return;
        if (count < kMost) prefix[count] = before, items[count++] = item;
    }
    std::size_t size(std::size_t n) const {
        std::size_t total = 0;
        for (std::size_t i = 0; i < n; ++i) total += length(prefix[i]) + length(items[i]) + (i ? (i + 1 == n ? 5 : 2) : 0);
        return total;
    }
    // `more`: the list goes on after these, so no "and" before the last one written.
    void write(Line& line, std::size_t n, bool more = false) const {
        for (std::size_t i = 0; i < n; ++i) {
            if (i) line.add(i + 1 == n && !more ? " and " : ", ");
            line.add(prefix[i]);
            line.add(items[i]);
        }
    }
};
inline const char* causeAt(std::uintptr_t offset, bool game121) {
    if (!game121 || !offset) return nullptr;
    for (const auto& cause : kKnownCauses)
        if (cause.offset121 == offset) return cause.name;
    return nullptr;
}
inline const char* ownerName(const char* owner) {
    for (const auto& row : kOwnerNames)
        if (same(row.owner, owner)) return row.name;
    return nullptr;
}
}  // namespace detail

inline Notice notice(const NoticeInput& in) {
    Notice n;
    if (!in.supportedVersion) return n;
    const unsigned changedSpots = in.changedSpots & ((1u << kIdentitySpots) - 1);
    const unsigned allMembers = in.members >= 32 ? ~0u : (1u << in.members) - 1;
    const unsigned refused = in.refused & allMembers;
    unsigned conflicted = 0;
    for (std::size_t i = 0; i < in.conflictCount; ++i)
        if (in.conflicts[i].member < in.members) conflicted |= 1u << in.conflicts[i].member;
    const unsigned affected = refused | conflicted;
    if (!changedSpots && !affected) return n;
    n.shown = true;
    detail::Line first{n.lines[0]}, second{n.lines[1]};

    // The cause is named only when every changed place is one the same known cheat or mod rewrites.
    const char* cause = nullptr;
    bool unknown = false, any = false;
    const auto consider = [&](std::uintptr_t offset) {
        any = true;
        const char* name = detail::causeAt(offset, in.game121);
        if (!name || (cause && !detail::same(cause, name))) unknown = true;
        else cause = name;
    };
    for (std::size_t i = 0; i < in.conflictCount; ++i)
        if (in.conflicts[i].member < in.members) consider(in.conflicts[i].offset);
    for (std::size_t i = 0; i < kIdentitySpots; ++i)
        if (changedSpots >> i & 1) consider(in.spotOffsets ? static_cast<std::uintptr_t>(in.spotOffsets[i]) : 0);
    const bool named = any && !unknown && cause;
    const auto addCause = [&] {
        first.add("Zonai Fieldworks: ");
        first.add(named ? cause : "a cheat or mod");
        if (named) first.add(" (likely)");
    };

    if (!affected) {
        // An identification word changed and no member reported a failed check.
        addCause();
        first.add(" changed the game's ");
        detail::List spots;
        for (std::size_t i = 0; i < kIdentitySpots; ++i)
            if (changedSpots >> i & 1) spots.add(kSpotNames[i]);
        spots.write(first, spots.count);
        first.add(" code.");
        second.add("Nothing was turned off, but features that use that code may misbehave.");
        return n;
    }

    addCause();
    first.add(" conflicts with ");
    detail::List who;
    for (std::size_t i = 0; i < in.members; ++i)
        if (affected >> i & 1) who.add(in.memberNames[i]);
    if (who.size(who.count) + 1 <= first.room()) {
        who.write(first, who.count);
    } else {
        char digits[4]{};
        std::size_t d = 0;
        if (who.count >= 10) digits[d++] = static_cast<char>('0' + who.count / 10);
        digits[d] = static_cast<char>('0' + who.count % 10);
        first.add(digits);
        first.add(" Fieldworks mods");
    }
    first.add(".");

    // Whole members first, then the named parts of members that still started.
    detail::List off;
    for (std::size_t i = 0; i < in.members; ++i)
        if (refused >> i & 1) off.add(in.memberNames[i]);
    for (std::size_t i = 0; i < in.conflictCount; ++i) {
        const Conflict& c = in.conflicts[i];
        if (c.member >= in.members || (refused >> c.member & 1)) continue;
        if (c.part) off.add(c.part);
        else if (const char* name = detail::ownerName(c.owner)) off.add(name);
        else off.add(in.memberNames[c.member], "part of ");
    }
    static constexpr char kHead[] = "Turned off: ", kRest[] = ". Everything else works.", kMore[] = " and more.";
    second.add(kHead);
    std::size_t shown = off.count;
    while (shown > 1 && off.size(shown) + (shown == off.count ? 1 : sizeof(kMore) - 1) > second.room()) --shown;
    off.write(second, shown, shown < off.count);
    if (shown < off.count) second.add(kMore);
    else if (off.size(shown) + sizeof(kRest) - 1 <= second.room()) second.add(kRest);
    else second.add(".");
    return n;
}

}  // namespace fieldworks::pure
