#include "NativeMemory.hpp"

#include "../Util/Logger.hpp"
#include <Windows.h>
#include <Psapi.h>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <string>

#include "inc/main.h"

namespace {
    // A pattern split into bytes + wildcard flags. Shared by both FindPattern flavours.
    struct ParsedPattern {
        std::vector<uint8_t> bytes;
        std::vector<uint8_t> wild;   // 1 = wildcard
        size_t anchor = 0;           // index of first non-wildcard byte (used to skip quickly)
        bool anchored = false;
        bool valid = false;
    };

    void finalize(ParsedPattern& p) {
        p.valid = !p.bytes.empty();
        p.anchored = false;
        for (size_t i = 0; i < p.bytes.size(); ++i) {
            if (!p.wild[i]) {
                p.anchor = i;
                p.anchored = true;
                break;
            }
        }
        // A pattern made only of wildcards would match everywhere, treat as malformed.
        if (!p.anchored) p.valid = false;
    }

    ParsedPattern parseMask(const char* pattern, const char* mask) {
        ParsedPattern p;
        if (!pattern || !mask) return p;
        const size_t len = strlen(mask);
        p.bytes.reserve(len);
        p.wild.reserve(len);
        for (size_t i = 0; i < len; ++i) {
            p.bytes.push_back(static_cast<uint8_t>(pattern[i]));
            p.wild.push_back(mask[i] == '?' ? 1 : 0);
        }
        finalize(p);
        return p;
    }

    ParsedPattern parseIda(const char* pattStr) {
        ParsedPattern p;
        if (!pattStr) return p;
        std::stringstream ss(pattStr);
        std::string token;
        while (ss >> token) {   // operator>> skips repeated whitespace, no empty tokens
            if (token == "?" || token == "??") {
                p.bytes.push_back(0);
                p.wild.push_back(1);
                continue;
            }
            if (token.size() > 2) return ParsedPattern{};
            char* end = nullptr;
            unsigned long v = std::strtoul(token.c_str(), &end, 16);
            if (end == token.c_str() || *end != '\0') return ParsedPattern{};
            p.bytes.push_back(static_cast<uint8_t>(v));
            p.wild.push_back(0);
        }
        finalize(p);
        return p;
    }

    bool isReadableProtect(DWORD protect) {
        if (protect & (PAGE_GUARD | PAGE_NOACCESS)) return false;
        const DWORD readable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
                               PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
        return (protect & readable) != 0;
    }

    // Plain forward search for one contiguous readable range.
    // Reports every match through onMatch; stops when onMatch returns false.
    template <typename F>
    bool scanRange(const uint8_t* begin, const uint8_t* end, const ParsedPattern& p, F&& onMatch) {
        const size_t n = p.bytes.size();
        if (static_cast<size_t>(end - begin) < n) return true;

        const uint8_t* last = end - n;
        const uint8_t anchorByte = p.bytes[p.anchor];

        for (const uint8_t* cur = begin; cur <= last; ++cur) {
            // Quick reject through the first fixed byte.
            if (cur[p.anchor] != anchorByte) continue;

            size_t i = 0;
            for (; i < n; ++i) {
                if (!p.wild[i] && cur[i] != p.bytes[i]) break;
            }
            if (i == n) {
                if (!onMatch(reinterpret_cast<uintptr_t>(cur))) return false;
            }
        }
        return true;
    }

    // Walks the main module with VirtualQuery. Adjacent readable regions are merged so that a
    // pattern spanning a region boundary can still be found. Unreadable pages are never touched.
    template <typename F>
    void scanModule(const ParsedPattern& p, F&& onMatch) {
        if (!p.valid) return;

        MODULEINFO modInfo{};
        if (!GetModuleInformation(GetCurrentProcess(), GetModuleHandle(nullptr), &modInfo, sizeof(MODULEINFO)))
            return;

        const uintptr_t modBase = reinterpret_cast<uintptr_t>(modInfo.lpBaseOfDll);
        const uintptr_t modEnd  = modBase + static_cast<uintptr_t>(modInfo.SizeOfImage);

        uintptr_t cursor = modBase;
        uintptr_t runStart = 0;
        uintptr_t runEnd = 0;

        auto flushRun = [&]() -> bool {
            if (runEnd > runStart) {
                bool cont = scanRange(reinterpret_cast<const uint8_t*>(runStart),
                                      reinterpret_cast<const uint8_t*>(runEnd), p, onMatch);
                runStart = runEnd = 0;
                return cont;
            }
            return true;
        };

        while (cursor < modEnd) {
            MEMORY_BASIC_INFORMATION mbi{};
            if (VirtualQuery(reinterpret_cast<LPCVOID>(cursor), &mbi, sizeof(mbi)) == 0)
                break;

            const uintptr_t regionStart = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
            uintptr_t regionEnd = regionStart + mbi.RegionSize;
            if (regionEnd <= cursor) break; // no progress, avoid endless loop
            if (regionEnd > modEnd) regionEnd = modEnd;

            const bool ok = mbi.State == MEM_COMMIT && isReadableProtect(mbi.Protect);
            if (ok) {
                const uintptr_t from = regionStart < cursor ? cursor : regionStart;
                if (runEnd == from && runEnd != 0) {
                    runEnd = regionEnd;
                }
                else {
                    if (!flushRun()) return;
                    runStart = from;
                    runEnd = regionEnd;
                }
            }
            else {
                if (!flushRun()) return;
            }
            cursor = regionEnd;
        }
        flushRun();
    }
}

extern eGameVersion g_gameVersion;

namespace mem {

    uintptr_t(*GetAddressOfEntity)(int entity) = nullptr;
    uintptr_t(*GetModelInfo)(unsigned int modelHash, int* index) = nullptr;

    bool IsInitialized() {
        return GetAddressOfEntity != nullptr;
    }

    bool IsReadable(uintptr_t ptr, size_t size) {
        return IsReadable(reinterpret_cast<const void*>(ptr), size);
    }

    bool IsReadable(const void* ptr, size_t size) {
        if (ptr == nullptr || size == 0) return false;

        // Reject the obviously bogus range quickly (null page / non-canonical user addresses).
        const uintptr_t start = reinterpret_cast<uintptr_t>(ptr);
        if (start < 0x10000 || start > 0x00007FFFFFFEFFFFull) return false;
        if (start + size < start) return false;

        uintptr_t cur = start;
        const uintptr_t end = start + size;
        while (cur < end) {
            MEMORY_BASIC_INFORMATION mbi{};
            if (VirtualQuery(reinterpret_cast<LPCVOID>(cur), &mbi, sizeof(mbi)) == 0) return false;
            if (mbi.State != MEM_COMMIT || !isReadableProtect(mbi.Protect)) return false;
            const uintptr_t regionEnd = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
            if (regionEnd <= cur) return false;
            cur = regionEnd;
        }
        return true;
    }

    void init() {
        GetAddressOfEntity = nullptr;
        GetModelInfo = nullptr;

        auto addr = FindPattern("\x83\xF9\xFF\x74\x31\x4C\x8B\x0D\x00\x00\x00\x00\x44\x8B\xC1\x49\x8B\x41\x08",
                                                            "xxxxxxxx????xxxxxxx");
        if (!addr) logger.Write(ERROR, "Couldn't find GetAddressOfEntity");
        GetAddressOfEntity = reinterpret_cast<uintptr_t(*)(int)>(addr);

        if (g_gameVersion < 58) {
            addr = FindPattern(
                "\x0F\xB7\x05\x00\x00\x00\x00"
                "\x45\x33\xC9\x4C\x8B\xDA\x66\x85\xC0"
                "\x0F\x84\x00\x00\x00\x00"
                "\x44\x0F\xB7\xC0\x33\xD2\x8B\xC1\x41\xF7\xF0\x48"
                "\x8B\x05\x00\x00\x00\x00"
                "\x4C\x8B\x14\xD0\xEB\x09\x41\x3B\x0A\x74\x54",
                "xxx????"
                "xxxxxxxxx"
                "xx????"
                "xxxxxxxxxxxx"
                "xx????"
                "xxxxxxxxxxx");

            if (!addr) {
                logger.Write(ERROR, "Couldn't find GetModelInfo");
            }
        }
        else {
            addr = FindPattern("\xEB\x09\x41\x3B\x0A\x74\x54", "xxxxxxx");
            if (!addr) {
                logger.Write(ERROR, "Couldn't find GetModelInfo (v58+)");
            }
            else {
                // Only adjust when found; subtracting from 0 would give a bogus, non-null function pointer.
                addr = addr - 0x2C;
            }
        }

        GetModelInfo = reinterpret_cast<uintptr_t(*)(unsigned int modelHash, int* index)>(addr);
    }

    uintptr_t FindPattern(const char* pattern, const char* mask) {
        const ParsedPattern p = parseMask(pattern, mask);
        uintptr_t result = 0;
        scanModule(p, [&](uintptr_t match) { result = match; return false; });
        return result;
    }

    std::vector<uintptr_t> FindPatterns(const char* pattern, const char* mask) {
        const ParsedPattern p = parseMask(pattern, mask);
        std::vector<uintptr_t> addresses;
        scanModule(p, [&](uintptr_t match) { addresses.push_back(match); return true; });
        return addresses;
    }

    uintptr_t FindPattern(const char* pattStr) {
        const ParsedPattern p = parseIda(pattStr);
        if (!p.valid) {
            logger.Write(ERROR, "Malformed pattern string: [%s]", pattStr ? pattStr : "(null)");
            return 0;
        }
        uintptr_t result = 0;
        scanModule(p, [&](uintptr_t match) { result = match; return false; });
        return result;
    }
}
