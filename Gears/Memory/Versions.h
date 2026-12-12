#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include "../Util/FileVersion.h"

static std::vector<std::string> GameVersionString = {
    "VER_1_0_335_2_STEAM",      // 00
    "VER_1_0_335_2_NOSTEAM",    // 01

    "VER_1_0_350_1_STEAM",      // 02
    "VER_1_0_350_2_NOSTEAM",    // 03

    "VER_1_0_372_2_STEAM",      // 04
    "VER_1_0_372_2_NOSTEAM",    // 05

    "VER_1_0_393_2_STEAM",      // 06
    "VER_1_0_393_2_NOSTEAM",    // 07

    "VER_1_0_393_4_STEAM",      // 08
    "VER_1_0_393_4_NOSTEAM",    // 09

    "VER_1_0_463_1_STEAM",      // 10
    "VER_1_0_463_1_NOSTEAM",    // 11

    "VER_1_0_505_2_STEAM",      // 12
    "VER_1_0_505_2_NOSTEAM",    // 13

    "VER_1_0_573_1_STEAM",      // 14
    "VER_1_0_573_1_NOSTEAM",    // 15

    "VER_1_0_617_1_STEAM",      // 16
    "VER_1_0_617_1_NOSTEAM",    // 17

    "VER_1_0_678_1_STEAM",      // 18
    "VER_1_0_678_1_NOSTEAM",    // 19

    "VER_1_0_757_2_STEAM",      // 20
    "VER_1_0_757_2_NOSTEAM",    // 21

    "VER_1_0_757_4_STEAM",      // 22
    "VER_1_0_757_4_NOSTEAM",    // 23

    "VER_1_0_791_2_STEAM",      // 24
    "VER_1_0_791_2_NOSTEAM",    // 25

    "VER_1_0_877_1_STEAM",      // 26
    "VER_1_0_877_1_NOSTEAM",    // 27

    "VER_1_0_944_2_STEAM",      // 28
    "VER_1_0_944_2_NOSTEAM",    // 29

    "VER_1_0_1011_1_STEAM",     // 30
    "VER_1_0_1011_1_NOSTEAM",   // 31

    "VER_1_0_1032_1_STEAM",     // 32
    "VER_1_0_1032_1_NOSTEAM",   // 33

    "VER_1_0_1103_2_STEAM",     // 34
    "VER_1_0_1103_2_NOSTEAM",   // 35

    "VER_1_0_1180_2_STEAM",     // 36
    "VER_1_0_1180_2_NOSTEAM",   // 37

    "VER_1_0_1290_1_STEAM",     // 38
    "VER_1_0_1290_1_NOSTEAM",   // 39

    "VER_1_0_1365_1_STEAM",     // 40
    "VER_1_0_1365_1_NOSTEAM",   // 41

    "VER_1_0_1493_0_STEAM",     // 42
    "VER_1_0_1493_0_NOSTEAM",   // 43

    "VER_1_0_1493_1_STEAM",     // 44
    "VER_1_0_1493_1_NOSTEAM",   // 45
    
    "VER_1_0_1604_0_STEAM",     // 46
    "VER_1_0_1604_0_NOSTEAM",   // 47

    "VER_1_0_1604_1_STEAM",     // 48
    "VER_1_0_1604_1_NOSTEAM",   // 49

    //"VER_1_0_1734_0_STEAM",   // XX
    //"VER_1_0_1734_0_NOSTEAM", // XX

    "VER_1_0_1737_0_STEAM",     // 50
    "VER_1_0_1737_0_NOSTEAM",   // 51

    "VER_1_0_1737_6_STEAM",     // 52
    "VER_1_0_1737_6_NOSTEAM",   // 53

    "VER_1_0_1868_0_STEAM",     // 54
    "VER_1_0_1868_0_NOSTEAM",   // 55

    "VER_1_0_1868_1_STEAM",     // 56
    "VER_1_0_1868_1_NOSTEAM",   // 57

    "VER_1_0_1868_4_EGS",       // 58

    "VER_1_0_2060_0_STEAM",     // 59
    "VER_1_0_2060_0_NOSTEAM",   // 60
    
    "VER_1_0_2060_1_STEAM",     // 61
    "VER_1_0_2060_1_NOSTEAM",   // 62

    "VER_1_0_2189_0_STEAM",     // 63
    "VER_1_0_2189_0_NOSTEAM",   // 64

    "VER_1_0_2215_0_STEAM",     // 65
    "VER_1_0_2215_0_NOSTEAM",   // 66

    "VER_1_0_2245_0_STEAM",     // 67
    "VER_1_0_2245_0_NOSTEAM",   // 68

    "VER_1_0_2372_0_STEAM",     // 69
    "VER_1_0_2372_0_NOSTEAM",   // 70

    "VER_1_0_2545_0_STEAM",     // 71
    "VER_1_0_2545_0_NOSTEAM",   // 72

    "VER_1_0_2612_1_STEAM",     // 73
    "VER_1_0_2612_1_NOSTEAM",   // 74

    "VER_1_0_2628_2_STEAM",     // 75
    "VER_1_0_2628_2_NOSTEAM",   // 76

    "VER_1_0_2699_0_STEAM",     // 77
    "VER_1_0_2699_0_NOSTEAM",   // 78

    "VER_1_0_2699_16",          // 79
    "VER_1_0_2802_0",           // 80

    "VER_SIZE",                 // 81
    "VER_UNK"                   // -1
};

enum G_GameVersion : int {
    G_VER_1_0_335_2_STEAM,      // 00
    G_VER_1_0_335_2_NOSTEAM,    // 01

    G_VER_1_0_350_1_STEAM,      // 02
    G_VER_1_0_350_2_NOSTEAM,    // 03

    G_VER_1_0_372_2_STEAM,      // 04
    G_VER_1_0_372_2_NOSTEAM,    // 05

    G_VER_1_0_393_2_STEAM,      // 06
    G_VER_1_0_393_2_NOSTEAM,    // 07

    G_VER_1_0_393_4_STEAM,      // 08
    G_VER_1_0_393_4_NOSTEAM,    // 09

    G_VER_1_0_463_1_STEAM,      // 10
    G_VER_1_0_463_1_NOSTEAM,    // 11

    G_VER_1_0_505_2_STEAM,      // 12
    G_VER_1_0_505_2_NOSTEAM,    // 13

    G_VER_1_0_573_1_STEAM,      // 14
    G_VER_1_0_573_1_NOSTEAM,    // 15

    G_VER_1_0_617_1_STEAM,      // 16
    G_VER_1_0_617_1_NOSTEAM,    // 17

    G_VER_1_0_678_1_STEAM,      // 18
    G_VER_1_0_678_1_NOSTEAM,    // 19

    G_VER_1_0_757_2_STEAM,      // 20
    G_VER_1_0_757_2_NOSTEAM,    // 21

    G_VER_1_0_757_4_STEAM,      // 22
    G_VER_1_0_757_4_NOSTEAM,    // 23

    G_VER_1_0_791_2_STEAM,      // 24
    G_VER_1_0_791_2_NOSTEAM,    // 25

    G_VER_1_0_877_1_STEAM,      // 26
    G_VER_1_0_877_1_NOSTEAM,    // 27

    G_VER_1_0_944_2_STEAM,      // 28
    G_VER_1_0_944_2_NOSTEAM,    // 29

    G_VER_1_0_1011_1_STEAM,     // 30
    G_VER_1_0_1011_1_NOSTEAM,   // 31

    G_VER_1_0_1032_1_STEAM,     // 32
    G_VER_1_0_1032_1_NOSTEAM,   // 33

    G_VER_1_0_1103_2_STEAM,     // 34
    G_VER_1_0_1103_2_NOSTEAM,   // 35

    G_VER_1_0_1180_2_STEAM,     // 36
    G_VER_1_0_1180_2_NOSTEAM,   // 37

    G_VER_1_0_1290_1_STEAM,     // 38
    G_VER_1_0_1290_1_NOSTEAM,   // 39

    G_VER_1_0_1365_1_STEAM,     // 40
    G_VER_1_0_1365_1_NOSTEAM,   // 41

    G_VER_1_0_1493_0_STEAM,     // 42
    G_VER_1_0_1493_0_NOSTEAM,   // 43

    G_VER_1_0_1493_1_STEAM,     // 44
    G_VER_1_0_1493_1_NOSTEAM,   // 45

    G_VER_1_0_1604_0_STEAM,     // 46
    G_VER_1_0_1604_0_NOSTEAM,   // 47

    G_VER_1_0_1604_1_STEAM,     // 48
    G_VER_1_0_1604_1_NOSTEAM,   // 49

    //G_VER_1_0_1734_0_STEAM,   // XX
    //G_VER_1_0_1734_0_NOSTEAM, // XX

    G_VER_1_0_1737_0_STEAM,     // 50
    G_VER_1_0_1737_0_NOSTEAM,   // 51

    G_VER_1_0_1737_6_STEAM,     // 52
    G_VER_1_0_1737_6_NOSTEAM,   // 53

    G_VER_1_0_1868_0_STEAM,     // 54
    G_VER_1_0_1868_0_NOSTEAM,   // 55

    G_VER_1_0_1868_1_STEAM,     // 56
    G_VER_1_0_1868_1_NOSTEAM,   // 57

    G_VER_1_0_1868_4_EGS,       // 58

    G_VER_1_0_2060_0_STEAM,     // 59
    G_VER_1_0_2060_0_NOSTEAM,   // 60

    G_VER_1_0_2060_1_STEAM,     // 61
    G_VER_1_0_2060_1_NOSTEAM,   // 62

    G_VER_1_0_2189_0_STEAM,     // 63
    G_VER_1_0_2189_0_NOSTEAM,   // 64

    G_VER_1_0_2215_0_STEAM,     // 65
    G_VER_1_0_2215_0_NOSTEAM,   // 66

    G_VER_1_0_2245_0_STEAM,     // 67
    G_VER_1_0_2245_0_NOSTEAM,   // 68

    G_VER_1_0_2372_0_STEAM,     // 69
    G_VER_1_0_2372_0_NOSTEAM,   // 70

    G_VER_1_0_2545_0_STEAM,     // 71
    G_VER_1_0_2545_0_NOSTEAM,   // 72
    
    G_VER_1_0_2612_1_STEAM,     // 73
    G_VER_1_0_2612_1_NOSTEAM,   // 74
    
    G_VER_1_0_2628_2_STEAM,     // 75
    G_VER_1_0_2628_2_NOSTEAM,   // 76
    
    G_VER_1_0_2699_0_STEAM,     // 77
    G_VER_1_0_2699_0_NOSTEAM,   // 78
    
    G_VER_1_0_2699_16,          // 79

    G_VER_1_0_2802_0,           // 80
    
    G_VER_SIZE,                 // 81
    G_VER_UNK = -1              // -1
};

static std::vector<std::pair<SVersion, std::vector<int>>> ExeVersionMap = {
    { {   0, 0 },   { -1} },
    { { 335, 2 },   { G_VER_1_0_335_2_STEAM, G_VER_1_0_335_2_NOSTEAM } },
    { { 350, 1 },   { G_VER_1_0_350_1_STEAM, G_VER_1_0_350_2_NOSTEAM } },
    { { 372, 2 },   { G_VER_1_0_372_2_STEAM, G_VER_1_0_372_2_NOSTEAM } },
    { { 393, 2 },   { G_VER_1_0_393_2_STEAM, G_VER_1_0_393_2_NOSTEAM } },
    { { 393, 4 },   { G_VER_1_0_393_4_STEAM, G_VER_1_0_393_4_NOSTEAM } },
    { { 463, 1 },   { G_VER_1_0_463_1_STEAM, G_VER_1_0_463_1_NOSTEAM } },
    { { 505, 2 },   { G_VER_1_0_505_2_STEAM, G_VER_1_0_505_2_NOSTEAM } },
    { { 573, 1 },   { G_VER_1_0_573_1_STEAM, G_VER_1_0_573_1_NOSTEAM } },
    { { 617, 1 },   { G_VER_1_0_617_1_STEAM, G_VER_1_0_617_1_NOSTEAM } },
    { { 678, 1 },   { G_VER_1_0_678_1_STEAM, G_VER_1_0_678_1_NOSTEAM } },
    { { 757, 2 },   { G_VER_1_0_757_2_STEAM, G_VER_1_0_757_2_NOSTEAM } },
    { { 757, 4 },   { G_VER_1_0_757_4_STEAM, G_VER_1_0_757_4_NOSTEAM } },
    { { 791, 2 },   { G_VER_1_0_791_2_STEAM, G_VER_1_0_791_2_NOSTEAM } },
    { { 877, 1 },   { G_VER_1_0_877_1_STEAM, G_VER_1_0_877_1_NOSTEAM } },
    { { 944, 2 },   { G_VER_1_0_944_2_STEAM, G_VER_1_0_944_2_NOSTEAM } },
    { { 1011, 1 },  { G_VER_1_0_1011_1_STEAM, G_VER_1_0_1011_1_NOSTEAM } },
    { { 1032, 1 },  { G_VER_1_0_1032_1_STEAM, G_VER_1_0_1032_1_NOSTEAM } },
    { { 1103, 2 },  { G_VER_1_0_1103_2_STEAM, G_VER_1_0_1103_2_NOSTEAM } },
    { { 1180, 2 },  { G_VER_1_0_1180_2_STEAM, G_VER_1_0_1180_2_NOSTEAM } },
    { { 1290, 1 },  { G_VER_1_0_1290_1_STEAM, G_VER_1_0_1290_1_NOSTEAM } },
    { { 1365, 1 },  { G_VER_1_0_1365_1_STEAM, G_VER_1_0_1365_1_NOSTEAM } },
    { { 1493, 0 },  { G_VER_1_0_1493_0_STEAM, G_VER_1_0_1493_0_NOSTEAM } },
    { { 1493, 1 },  { G_VER_1_0_1493_1_STEAM, G_VER_1_0_1493_1_NOSTEAM } },
    { { 1604, 0 },  { G_VER_1_0_1604_0_STEAM, G_VER_1_0_1604_0_NOSTEAM } },
    { { 1604, 1 },  { G_VER_1_0_1604_1_STEAM, G_VER_1_0_1604_1_NOSTEAM } },
  //{ { 1734, 0 },  { G_VER_1_0_1734_0_STEAM, G_VER_1_0_1734_0_NOSTEAM } },
    { { 1737, 0 },  { G_VER_1_0_1737_0_STEAM, G_VER_1_0_1737_0_NOSTEAM } },
    { { 1737, 6 },  { G_VER_1_0_1737_6_STEAM, G_VER_1_0_1737_6_NOSTEAM } },
    { { 1868, 0 },  { G_VER_1_0_1868_0_STEAM, G_VER_1_0_1868_0_NOSTEAM } },
    { { 1868, 1 },  { G_VER_1_0_1868_1_STEAM, G_VER_1_0_1868_1_NOSTEAM } },
    { { 1868, 4 },  { G_VER_1_0_1868_4_EGS} },
    { { 2060, 0 },  { G_VER_1_0_2060_0_STEAM, G_VER_1_0_2060_0_NOSTEAM} },
    { { 2060, 1 },  { G_VER_1_0_2060_1_STEAM, G_VER_1_0_2060_1_NOSTEAM} },
    { { 2189, 0 },  { G_VER_1_0_2189_0_STEAM, G_VER_1_0_2189_0_NOSTEAM} },
    { { 2215, 0 },  { G_VER_1_0_2215_0_STEAM, G_VER_1_0_2215_0_NOSTEAM} },
    { { 2245, 0 },  { G_VER_1_0_2245_0_STEAM, G_VER_1_0_2245_0_NOSTEAM} },
    { { 2372, 0 },  { G_VER_1_0_2372_0_STEAM, G_VER_1_0_2372_0_NOSTEAM} },
    { { 2545, 0 },  { G_VER_1_0_2545_0_STEAM, G_VER_1_0_2545_0_NOSTEAM} },
    { { 2612, 1 },  { G_VER_1_0_2612_1_STEAM, G_VER_1_0_2612_1_NOSTEAM} },
    { { 2628, 2 },  { G_VER_1_0_2628_2_STEAM, G_VER_1_0_2628_2_NOSTEAM} },
    { { 2699, 0 },  { G_VER_1_0_2699_0_STEAM, G_VER_1_0_2699_0_NOSTEAM} },
    { { 2699, 16 }, { G_VER_1_0_2699_16} },
    { { 2802, 0 },  { G_VER_1_0_2802_0} },
};

static std::string eGameVersionToString(int version) {
    if (version > GameVersionString.size() - 1 || version < 0) {
        return std::to_string(version);
    }
    return GameVersionString[version];
}

template < typename K, typename V >
V findNextLowest(const std::vector<std::pair<K, V>>& map, const K& key) {
    for (auto it = map.rbegin(); it != map.rend(); ++it) {
        if (it->first <= key)
            return it->second;
    }
    return map.begin()->second;
}

// The newest layout this source has explicit pattern/offset knowledge of (b2802.0).
// Everything newer (b2824 ... b3725 and beyond) is resolved to this layout and then validated at
// runtime by the pattern self-test, since the version checks in the code are all ">= threshold".
constexpr int kNewestKnownVersion = G_VER_1_0_2802_0;

// The newest executable build number explicitly present in ExeVersionMap.
constexpr int kNewestKnownExeBuild = 2802;

// Decides which G_GameVersion value the pattern/offset code should be keyed on.
//
// shvVersion: what ScriptHookV's getGameVersion() reported (can be VER_UNK = -1, or a number
//             larger than anything in this enum for builds newer than this source).
// exe:        file version of the running executable ({0, 0} if detection failed).
// reason:     human readable explanation for the log.
inline int ResolveEffectiveVersion(int shvVersion, const SVersion& exe, std::string& reason) {
    const bool exeKnown = exe.Minor != 0;

    // 1. Executable newer than any build this source knows about (this includes b3725).
    if (exeKnown && exe.Minor > kNewestKnownExeBuild) {
        const int eff = std::max(shvVersion, kNewestKnownVersion);
        reason = "EXE build " + std::to_string(exe.Minor) + "." + std::to_string(exe.Build) +
                 " is newer than the last explicitly supported build (" +
                 std::to_string(kNewestKnownExeBuild) + "); using the newest known layout";
        return eff;
    }

    // 2. Executable version unknown (detection failed): trust SHV, but never fall back to the
    //    ancient patterns just because SHV answered VER_UNK.
    if (!exeKnown) {
        if (shvVersion < 0) {
            reason = "Neither SHV nor the EXE reported a usable version; using the newest known layout";
            return kNewestKnownVersion;
        }
        reason = "EXE version unavailable; using SHV API version";
        return shvVersion;
    }

    // 3. Executable inside the known range.
    std::vector<int> supp = findNextLowest(ExeVersionMap, exe);
    supp.erase(std::remove_if(supp.begin(), supp.end(), [](int v) { return v < 0; }), supp.end());
    if (supp.empty()) {
        reason = "No EXE match in the version table; using SHV API version";
        return shvVersion < 0 ? kNewestKnownVersion : shvVersion;
    }

    const int highest = *std::max_element(supp.begin(), supp.end());
    const int lowest  = *std::min_element(supp.begin(), supp.end());

    if (shvVersion < 0) {
        reason = "SHV reported an unknown version; using the version matching the EXE";
        return lowest;
    }
    if (shvVersion > highest) {
        reason = "SHV API version is newer than the EXE table entry; using SHV API version";
        return shvVersion;
    }
    if (shvVersion < lowest) {
        reason = "SHV API reported a lower version than the actual EXE; using the EXE version";
        return lowest;
    }
    reason = "SHV API version matches the EXE";
    return shvVersion;
}
