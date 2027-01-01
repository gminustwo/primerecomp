/* What zlib needs of the C library. Not part of zlib. */
#ifndef ZLIB_LIBC_H
#define ZLIB_LIBC_H

#include <stddef.h>

#define NO_ERRNO_H /* zlib declares errno itself then */

void* memcpy(void* to, const void* from, size_t size);
void* memset(void* to, int value, size_t size);
int memcmp(const void* a, const void* b, size_t size);
size_t strlen(const char* text);
void* malloc(size_t size);
void* calloc(size_t count, size_t size);
void free(void* block);

#endif
