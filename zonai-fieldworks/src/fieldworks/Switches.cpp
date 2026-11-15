// Copyright (c) HanSoloBlaster, afiaka87
#include "Switches.hpp"

#include <iterator>
#include <lib.hpp>
#include <nn/fs.h>

#include "fieldworks/Gates.hpp"
#include "fieldworks/StartupReport.hpp"
#include "pure/SwitchFile.hpp"
#include "totk/engine/SdCardMount.hpp"

namespace zonai_survey::suite {
void notice(const char* line1, const char* line2, unsigned frames);
unsigned noticeDrawn();
}  // namespace zonai_survey::suite

namespace fieldworks::switches {
namespace {

using gates::kMembers;

constexpr char kDirectory[] = "sdcard:/ZonaiFieldworks";
constexpr std::uint32_t kPathNotFound = 0x202, kPathAlreadyExists = 0x402;  // fs module 2
constexpr unsigned kRetryTicks = 30, kTries = 20;
// After a member is told it is off, its hooks run its code this many more updates (about a second) to clean up.
constexpr unsigned kStopTicks = 60;
constexpr std::size_t kPhantom = 0, kBotw = 4, kSurvey = 7;
// The start-up notice is drawn with Zonai Survey's label text, a few seconds after controller updates
// begin. It stays one minute from its first drawn frame and is given up after kNoticeGiveUpTicks updates.
constexpr unsigned kNoticeStartTicks = 120, kNoticeFrames = 1u << 30, kNoticeGiveUpTicks = 36000;
constexpr u64 kNoticeShowTicks = 60ull * 19200000ull;  // svcGetSystemTick counts 19.2 MHz

const totk::suite::Member* g_members{};
const char* const* g_icons{};
bool g_supported[kMembers]{};
const char* g_ids[kMembers]{};
std::size_t g_count = 0;

// Hooks routed to the member's code (On, Stopping) or to the game's own code (Off).
enum class Phase : unsigned char { Off, On, Stopping };

bool g_saved[kMembers]{};  // what the file says now, including the player's changes this run
Phase g_phase[kMembers]{};
unsigned g_stopTicks[kMembers]{};
bool g_waitLogged[kMembers]{};
bool g_read = false;
unsigned g_ticks = 0, g_readTries = 0, g_writeTries = 0;
bool g_dirty = false;
char16_t g_captions[kMembers][64];
bool g_supportedVersion = true;

enum class NoticeState : unsigned char { None, Waiting, Showing, Done };
NoticeState g_noticeState = NoticeState::None;
char g_noticeLines[2][96]{};
unsigned g_noticeDrawnAtStart = 0, g_noticeStartTick = 0;
u64 g_noticeFirstDrawn = 0;
// Survey's hooks run its code while the notice shows, whatever Survey's own switch says.
bool g_surveyHeld = false;

enum class Read { Present, Missing, Retry };

Read readFile() {
    if (totk::engine::ensureSdCardMounted() == totk::engine::SdCardMountResult::Failed) return Read::Retry;
    nn::fs::FileHandle file;
    auto result = nn::fs::OpenFile(&file, kFile, nn::fs::OpenMode_Read);
    if (result.IsFailure())
        return result.GetInnerValueForDebug() == kPathNotFound ? Read::Missing : Read::Retry;
    char text[512];
    s64 size = 0;
    result = nn::fs::GetFileSize(&size, file);
    if (!result.IsFailure()) {
        if (size < 0 || size > static_cast<s64>(sizeof(text))) size = 0;  // not a switch file: all off
        result = nn::fs::ReadFile(file, 0, text, static_cast<u64>(size));
    }
    nn::fs::CloseFile(file);
    if (result.IsFailure()) return Read::Retry;
    pure::parseSwitches({text, static_cast<std::size_t>(size)}, g_ids, g_count, g_saved);
    return Read::Present;
}

bool writeFile() {
    if (totk::engine::ensureSdCardMounted() == totk::engine::SdCardMountResult::Failed) return false;
    auto result = nn::fs::CreateDirectory(kDirectory);
    if (result.IsFailure() && result.GetInnerValueForDebug() != kPathAlreadyExists) return false;
    char text[512];
    const std::size_t size = pure::formatSwitches(g_ids, g_saved, g_count, text, sizeof(text));
    if (!size) return false;
    nn::fs::FileHandle file;
    result = nn::fs::OpenFile(&file, kFile, nn::fs::OpenMode_Write);
    if (result.IsFailure() && result.GetInnerValueForDebug() == kPathNotFound) {
        result = nn::fs::CreateFile(kFile, static_cast<s64>(size));
        if (!result.IsFailure()) result = nn::fs::OpenFile(&file, kFile, nn::fs::OpenMode_Write);
    }
    if (result.IsFailure()) return false;
    result = nn::fs::SetFileSize(file, static_cast<s64>(size));
    if (!result.IsFailure()) {
        const nn::fs::WriteOption flush{nn::fs::WriteOptionFlag_Flush};
        result = nn::fs::WriteFile(file, 0, text, static_cast<u64>(size), flush);
    }
    nn::fs::CloseFile(file);
    return !result.IsFailure();
}

bool wanted(std::size_t i) { return g_saved[i] && g_supported[i] && gates::fits(i); }
bool busy(std::size_t i) { return g_members[i].busy && g_members[i].busy(); }

pure::Pending pending(std::size_t i) {
    if (g_saved[i] && g_supported[i] && !gates::fits(i)) return pure::Pending::Unavailable;
    const bool want = wanted(i);
    if (want == (g_phase[i] == Phase::On)) return pure::Pending::None;
    if (g_phase[i] == Phase::Stopping) return pure::Pending::Now;  // switched back on while stopping
    if (!want && busy(i)) return pure::Pending::Busy;
    return pure::Pending::Now;
}

void routeHooks(std::size_t i, bool on) {
    if (i == kSurvey && g_surveyHeld) return;  // already on for the notice; released in tickNotice
    gates::apply(i, on);
    if (i == kPhantom) climb::apply(on);
}

void tickNotice(unsigned now) {
    if (g_noticeState == NoticeState::Waiting && now >= kNoticeStartTicks) {
        if (g_phase[kSurvey] == Phase::Off) {
            gates::apply(kSurvey, true);
            g_surveyHeld = true;
        }
        zonai_survey::suite::notice(g_noticeLines[0], g_noticeLines[1], kNoticeFrames);
        g_noticeDrawnAtStart = zonai_survey::suite::noticeDrawn();
        g_noticeStartTick = now;
        g_noticeState = NoticeState::Showing;
        Logging.Log("[fieldworks] NOTICE_POSTED survey_hooks_held=%u", g_surveyHeld);
    } else if (g_noticeState == NoticeState::Showing) {
        const unsigned drawn = zonai_survey::suite::noticeDrawn() - g_noticeDrawnAtStart;
        if (drawn == 0) {
            if (now - g_noticeStartTick < kNoticeGiveUpTicks) return;
        } else {
            if (g_noticeFirstDrawn == 0) g_noticeFirstDrawn = svcGetSystemTick();
            if (svcGetSystemTick() - g_noticeFirstDrawn < kNoticeShowTicks) return;
        }
        zonai_survey::suite::notice("", "", 0);
        if (g_surveyHeld) {
            g_surveyHeld = false;
            if (g_phase[kSurvey] == Phase::Off) gates::apply(kSurvey, false);
        }
        g_noticeState = NoticeState::Done;
        Logging.Log("[fieldworks] NOTICE_DONE drawn_frames=%u seconds=%u", drawn,
                    g_noticeFirstDrawn ? unsigned((svcGetSystemTick() - g_noticeFirstDrawn) / 19200000ull) : 0u);
    }
}

// The member is told first, while its hooks are still off; then they are routed to its code.
void turnOn(std::size_t i, const char* when) {
    if (g_members[i].enabled) g_members[i].enabled(true);
    if (g_phase[i] == Phase::Off) routeHooks(i, true);
    g_phase[i] = Phase::On;
    g_waitLogged[i] = false;
    if (when) Logging.Log("[fieldworks] SWITCH_APPLIED member=%s on=1 when=%s", g_ids[i], when);
}

void finishStop(std::size_t i) {
    routeHooks(i, false);
    g_phase[i] = Phase::Off;
    Logging.Log("[fieldworks] SWITCH_HOOKS_OFF member=%s", g_ids[i]);
}

// The member ends what it is doing and removes what it put in the world while its hooks still run its
// code; they go off kStopTicks later.
void beginStop(std::size_t i) {
    if (g_members[i].enabled) g_members[i].enabled(false);
    g_phase[i] = Phase::Stopping;
    g_stopTicks[i] = kStopTicks;
    g_waitLogged[i] = false;
    Logging.Log("[fieldworks] SWITCH_APPLIED member=%s on=0 when=now hooks_off_in=%u", g_ids[i], kStopTicks);
}

void start(bool fromFile) {
    g_read = true;
    for (std::size_t i = 0; i < g_count; ++i)
        if (wanted(i)) turnOn(i, nullptr);
    Logging.Log("[fieldworks] SWITCHES source=%s phantom=%u hookshot=%u fleet=%u columns=%u botw=%u bivouac=%u "
                "recall=%u survey=%u",
                fromFile ? "file" : "default-off", g_phase[0] == Phase::On, g_phase[1] == Phase::On,
                g_phase[2] == Phase::On, g_phase[3] == Phase::On, g_phase[4] == Phase::On, g_phase[5] == Phase::On,
                g_phase[6] == Phase::On, g_phase[7] == Phase::On);
}

void waitForMember(std::size_t i) {
    if (g_waitLogged[i]) return;
    g_waitLogged[i] = true;
    Logging.Log("[fieldworks] SWITCH_WAITING member=%s reason=busy", g_ids[i]);
}

// A changed switch applies on the next controller update (design 06, section 3a).
void applyPending() {
    for (std::size_t i = 0; i < g_count; ++i) {
        if (!g_supported[i]) continue;
        if (g_phase[i] == Phase::Stopping && !wanted(i)) {
            if (--g_stopTicks[i] == 0) finishStop(i);
            continue;
        }
        switch (pending(i)) {
        case pure::Pending::Now:
            if (wanted(i)) turnOn(i, "now");
            else beginStop(i);
            break;
        case pure::Pending::Busy:
            waitForMember(i);
            break;
        default:
            break;
        }
    }
}

// --- wheel page ---------------------------------------------------------------------------------
bool abilitiesShown() { return g_phase[kBotw] != Phase::Off; }
// A member that could not start keeps its icon, grayed, with a caption that says why.
const char* icon(std::size_t wedge) { return wedge < g_count ? g_icons[wedge] : nullptr; }
bool valid(std::size_t wedge) { return wedge < g_count && g_supported[wedge]; }
bool checked(std::size_t wedge) { return valid(wedge) && g_saved[wedge]; }
const char16_t* caption(std::size_t wedge) {
    if (wedge >= g_count) return u"";
    if (!valid(wedge)) {
        pure::blockedCaption(g_members[wedge].caption, g_supportedVersion, text::switches(), g_captions[wedge],
                             std::size(g_captions[wedge]));
        return g_captions[wedge];
    }
    pure::switchCaption(g_members[wedge].caption, g_saved[wedge], pending(wedge), wedge == kPhantom,
                        text::switches(), g_captions[wedge], std::size(g_captions[wedge]));
    return g_captions[wedge];
}
void choose(std::size_t wedge) {
    if (!valid(wedge)) return;
    g_saved[wedge] = !g_saved[wedge];
    g_writeTries = 0;
    __atomic_store_n(&g_dirty, true, __ATOMIC_RELEASE);
    Logging.Log("[fieldworks] SWITCH_CHOSEN member=%s on=%u", g_ids[wedge], g_saved[wedge]);
}

constexpr botw_abilities::wheel::ExtraPage kPage{abilitiesShown, icon, valid, checked, caption, choose};

}  // namespace

void configure(const totk::suite::Member* members, const char* const* icons, const bool* supported,
               std::size_t count, bool supportedVersion) {
    g_members = members;
    g_icons = icons;
    g_count = count < kMembers ? count : kMembers;
    g_supportedVersion = supportedVersion;
    for (std::size_t i = 0; i < g_count; ++i) {
        g_ids[i] = members[i].id;
        g_supported[i] = supported[i];
    }
}

bool setNotice(const char* line1, const char* line2) {
    if (g_count <= kSurvey || !g_supported[kSurvey] || !gates::fits(kSurvey)) return false;
    const char* lines[2]{line1, line2};
    for (std::size_t i = 0; i < 2; ++i) {
        std::size_t at = 0;
        for (const char* p = lines[i]; p && *p && at + 1 < sizeof(g_noticeLines[i]); ++p) g_noticeLines[i][at++] = *p;
        g_noticeLines[i][at] = '\0';
    }
    g_noticeState = NoticeState::Waiting;
    return true;
}

void tick() {
    const unsigned now = ++g_ticks;
    report::tick(now);
    if (!g_read) {
        if (now != 1 && now % kRetryTicks != 0) return;
        const Read read = readFile();
        ++g_readTries;
        if (read == Read::Present) {
            start(true);
        } else if (read == Read::Missing || g_readTries >= kTries) {
            if (read != Read::Missing)
                Logging.Log("[fieldworks] SWITCHES_UNREADABLE file=%s tries=%u", kFile, g_readTries);
            for (std::size_t i = 0; i < g_count; ++i) g_saved[i] = false;
            start(false);
        }
        return;
    }
    applyPending();
    tickNotice(now);
    if (__atomic_load_n(&g_dirty, __ATOMIC_ACQUIRE) && now % kRetryTicks == 0 && g_writeTries < kTries) {
        __atomic_store_n(&g_dirty, false, __ATOMIC_RELEASE);
        if (!writeFile()) {
            __atomic_store_n(&g_dirty, true, __ATOMIC_RELEASE);
            if (++g_writeTries == kTries) Logging.Log("[fieldworks] SWITCHES_WRITE_FAILED file=%s", kFile);
        }
    }
}

bool active(std::size_t member) { return member < g_count && g_phase[member] != Phase::Off; }

const botw_abilities::wheel::ExtraPage* wheelPage() { return &kPage; }

}  // namespace fieldworks::switches
