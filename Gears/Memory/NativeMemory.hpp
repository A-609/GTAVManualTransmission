#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>

namespace mem {
void init();

// Finds the first match in the main module image.
// pattern/mask: classic style. mask 'x' = must match, '?' = wildcard. strlen(mask) is the pattern length.
// Returns the address of the first byte of the match, or 0 when not found.
uintptr_t FindPattern(const char* pattern, const char* mask);

// IDA style: "48 8B ? ? ? ? 74 ??". Returns 0 when not found or when the string is malformed.
uintptr_t FindPattern(const char* pattStr);

std::vector<uintptr_t> FindPatterns(const char* pattern, const char* mask);

// True when [ptr, ptr + size) is committed, readable memory. Use before following
// pointers that came out of game structures (wheels, handling, model info).
bool IsReadable(const void* ptr, size_t size);
bool IsReadable(uintptr_t ptr, size_t size);

// True when mem::init() resolved the functions required to translate entity handles.
bool IsInitialized();

extern uintptr_t(*GetAddressOfEntity)(int entity);
extern uintptr_t(*GetModelInfo)(unsigned int modelHash, int* index);
}
