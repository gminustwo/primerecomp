#pragma once

#include "types.h"

// There is no standard library here: the one placement new everything shares.
inline void* operator new(size_t, void* at) noexcept { return at; }

// The game's allocators take a file and a type name, "NA" and null in this build.
void* operator new(size_t size, const char* file, const char* type);
void* operator new[](size_t size, const char* file, const char* type);
#define NEW new ("NA", nullptr)
