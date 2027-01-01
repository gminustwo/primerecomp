#pragma once

typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef unsigned long size_t;

#define CHECK_SIZEOF(T, n) static_assert(sizeof(T) == (n), #T " has the wrong size")
#define CHECK_OFFSETOF(T, m, n) static_assert(__builtin_offsetof(T, m) == (n), #T "::" #m " is misplaced")
