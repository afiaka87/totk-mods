// Copyright (c) HanSoloBlaster, afiaka87
#include <cstdio>
#include <cstring>
#include <string>

#include "pure/Notice.hpp"
#include "pure/SwitchFile.hpp"

namespace {

int failures = 0;

void check(bool ok, const char* what) {
    if (!ok) {
        std::printf("FAIL %s\n", what);
        ++failures;
    }
}

constexpr const char* kIds[] = {"phantom-foothold", "zonai-hookshot", "fleet-sync", "bivouac"};
constexpr std::size_t kCount = sizeof(kIds) / sizeof(kIds[0]);

std::string narrow(const char16_t* text) {
    std::string out;
    for (; *text; ++text) out.push_back(static_cast<char>(*text));
    return out;
}

}  // namespace

int main() {
    using namespace fieldworks::pure;
    bool on[kCount];

    parseSwitches("", kIds, kCount, on);
    check(!on[0] && !on[1] && !on[2] && !on[3], "an empty file leaves every member off");

    parseSwitches("zonai-hookshot=1\r\nbivouac = 1\n fleet-sync=0\nphantom-foothold=yes\nunknown=1", kIds, kCount, on);
    check(!on[0], "a value other than 0 or 1 leaves the member off");
    check(on[1], "a CRLF line turns a member on");
    check(!on[2], "an explicit 0 keeps a member off");
    check(on[3], "spaces around the key and before the line are ignored");

    parseSwitches("bivouac=1\nbivouac=0\n", kIds, kCount, on);
    check(!on[3], "the last line for a member wins");

    const bool saved[kCount] = {true, false, true, false};
    char text[128];
    const std::size_t size = formatSwitches(kIds, saved, kCount, text, sizeof(text));
    check(std::string(text, size) == "phantom-foothold=1\nzonai-hookshot=0\nfleet-sync=1\nbivouac=0\n",
          "the file holds one line per member in member order");
    parseSwitches({text, size}, kIds, kCount, on);
    check(on[0] && !on[1] && on[2] && !on[3], "a written file reads back unchanged");
    check(formatSwitches(kIds, saved, kCount, text, 20) == 0, "text that does not fit writes nothing");

    const auto& en = fieldworks::text::kSwitches[totk::text::kUsEnglish];
    char16_t caption[64];
    switchCaption(u"Bivouac", true, Pending::None, false, en, caption, 64);
    check(narrow(caption) == "Bivouac: On", "a switch in effect shows its state");
    switchCaption(u"Bivouac", false, Pending::Now, false, en, caption, 64);
    check(narrow(caption) == "Bivouac: Off", "a change that applies at once needs no note");
    switchCaption(u"Fleet Sync", false, Pending::Busy, false, en, caption, 64);
    check(narrow(caption) == "Fleet Sync: Off when the current action ends",
          "a change that waits for the member to finish says so");
    switchCaption(u"Bivouac", true, Pending::Unavailable, false, en, caption, 64);
    check(narrow(caption) == "Bivouac: On (could not start)", "a member that cannot start says so");
    switchCaption(u"Phantom Foothold", true, Pending::None, true, en, caption, 64);
    check(narrow(caption) == "Phantom Foothold: On (newly loaded areas)", "a terrain switch names where it shows");
    switchCaption(u"Phantom Foothold", true, Pending::Unavailable, true, en, caption, 64);
    check(narrow(caption) == "Phantom Foothold: On (could not start)", "a member that cannot start has no area note");
    switchCaption(u"Material Columns", true, Pending::None, false, en, caption, 12);
    check(narrow(caption) == "Material Co", "a caption is cut to the buffer and terminated");

    // The longest member name with its longest notes fits the page's 63 units in every language. Only
    // Phantom Foothold has the area note, and it never waits on an action (no busy check).
    for (const auto& words : fieldworks::text::kSwitches)
        for (const bool saved : {true, false})
            for (const auto pending : {Pending::None, Pending::Busy, Pending::Unavailable})
                for (const bool newAreas : {pending != Pending::Busy, false}) {
                    char16_t roomy[128];
                    const std::size_t full = switchCaption(u"Phantom Foothold", saved, pending, newAreas, words, roomy, 128);
                    check(full < 64 && full == switchCaption(u"Phantom Foothold", saved, pending, newAreas, words, caption, 64),
                          "every language's caption fits the page");
                }

    // A grayed wedge says why the member is off, and fits the page in every language.
    fieldworks::pure::blockedCaption(u"Bivouac", true, en, caption, 64);
    check(narrow(caption) == "Bivouac: Off (a cheat or mod blocks it)", "a blocked member's caption");
    fieldworks::pure::blockedCaption(u"Bivouac", false, en, caption, 64);
    check(narrow(caption) == "Bivouac: Not on this game version", "a caption on an unsupported game version");
    for (const auto& words : fieldworks::text::kSwitches)
        for (const bool supported : {true, false}) {
            char16_t roomy[128];
            const std::size_t full = fieldworks::pure::blockedCaption(u"Phantom Foothold", supported, words, roomy, 128);
            check(full < 64, "every language's grayed caption fits the page");
        }

    // The start-up notice.
    using fieldworks::pure::notice;
    constexpr const char* kNames[] = {"Phantom Foothold", "Zonai Hookshot", "Fleet Sync", "Material Columns",
                                      "BotW Abilities",   "Bivouac",        "Self Recall", "Zonai Survey"};
    using fieldworks::pure::Conflict;
    constexpr std::ptrdiff_t kSpots[6] = {0x1D2E8B0, 0x15D65F8, 0x1D6E5BC, 0x1D6E5C0, 0x107EA8C, 0x1D56D9C};
    const auto input = [&](unsigned spots, unsigned refused, const Conflict* conflicts, std::size_t count) {
        fieldworks::pure::NoticeInput in;
        in.changedSpots = spots, in.spotOffsets = kSpots, in.refused = refused;
        in.conflicts = conflicts, in.conflictCount = count, in.memberNames = kNames, in.members = 8;
        return in;
    };
    const auto lines = [](const fieldworks::pure::Notice& n) { return std::string(n.lines[0]) + "|" + n.lines[1]; };
    check(!notice(input(0, 0, nullptr, 0)).shown, "nothing changed and nothing refused: no notice");
    auto unsupported = input(0x3F, 0xFF, nullptr, 0);
    unsupported.supportedVersion = false;
    check(!notice(unsupported).shown, "nothing is reported on a game version some members do not support");

    // The reproduction: the jump cheat, reported by Hookshot, which still starts.
    const Conflict jump[]{{1, "zonai-hookshot", "Hookshot's jump boost", 0x107EA8C, 0x1E209001}};
    auto n = notice(input(1u << 4, 0, jump, 1));
    check(n.shown && lines(n) == "Zonai Fieldworks: Jump Higher / Jump Boost cheat (likely) conflicts with Zonai Hookshot.|"
                                 "Turned off: Hookshot's jump boost. Everything else works.",
          "the jump cheat names its cause, the member and the part");
    auto other = input(1u << 4, 0, jump, 1);
    other.game121 = false;
    check(std::string(notice(other).lines[0]) == "Zonai Fieldworks: a cheat or mod conflicts with Zonai Hookshot.",
          "the cause is named only on the game version it was recorded for");

    // A place nobody has recorded, a part without a name, a named owner, and a member that refused.
    const Conflict mixed[]{{5, "bivouac", nullptr, 0x1D56DA0, 0x1F2003D5},
                           {4, "remote-bomb", nullptr, 0x23326FC, 0},
                           {4, "champions", "Urbosa's Fury damage", 0x1234, 0},
                           {4, "champions", "Urbosa's Fury damage", 0x1238, 0},
                           {6, "self-recall", nullptr, 0x2000, 0}};
    n = notice(input(0, 1u << 6, mixed, 5));
    check(lines(n) == "Zonai Fieldworks: a cheat or mod conflicts with BotW Abilities, Bivouac and Self Recall.|"
                      "Turned off: Self Recall, part of Bivouac, Remote Bomb and Urbosa's Fury damage.",
          "refused members, unnamed parts and named parts are listed once each");
    // A known and an unknown place together are not blamed on the known cheat.
    const Conflict two[]{jump[0], mixed[0]};
    check(std::string(notice(input(1u << 4, 0, two, 2)).lines[0]) ==
              "Zonai Fieldworks: a cheat or mod conflicts with Zonai Hookshot and Bivouac.",
          "two causes are not named as one");
    n = notice(input(0, 1u << 6, nullptr, 0));
    check(lines(n) == "Zonai Fieldworks: a cheat or mod conflicts with Self Recall.|"
                      "Turned off: Self Recall. Everything else works.",
          "a refusal with no reported place");
    n = notice(input(0b101100, 0, nullptr, 0));
    check(lines(n) == "Zonai Fieldworks: a cheat or mod changed the game's paraglider and climbing code.|"
                      "Nothing was turned off, but features that use that code may misbehave.",
          "changed identification words that no member reported");
    // After start-up no member is installing; those reports are logged only.
    const Conflict late[]{{fieldworks::pure::kNoMember, "bivouac", "Bivouac's camp warps", 0, 0}};
    check(!notice(input(0, 0, late, 1)).shown, "a report with no member does not raise the notice");

    // The longest notice: every member refused or reporting, with long part names.
    Conflict many[fieldworks::pure::kMaxConflicts];
    constexpr const char* kLong[] = {"Zonai Survey's interface labels", "Arrowbound's emblem menu entry",
                                     "Wolf Link's sensor target", "Fleet Sync's formation"};
    for (std::size_t i = 0; i < fieldworks::pure::kMaxConflicts; ++i) many[i] = {i % 8, "x", kLong[i % 4], 0x107EA8C, 0};
    for (const unsigned refusedMask : {0u, 0x0Fu, 0xFFu}) {
        n = notice(input(0x3F, refusedMask, many, fieldworks::pure::kMaxConflicts));
        check(std::strlen(n.lines[0]) < fieldworks::pure::kNoticeLine && std::strlen(n.lines[1]) < fieldworks::pure::kNoticeLine,
              "the longest notice stays inside its lines");
        check(n.lines[0][std::strlen(n.lines[0]) - 1] == '.' && n.lines[1][std::strlen(n.lines[1]) - 1] == '.',
              "a shortened notice still ends its sentences");
        for (const char* line : n.lines)
            for (const char* p = line; *p; ++p) check(*p >= 32 && *p < 127, "notice text is basic Latin");
    }

    if (failures) return 1;
    std::printf("switch file tests passed\n");
    return 0;
}
