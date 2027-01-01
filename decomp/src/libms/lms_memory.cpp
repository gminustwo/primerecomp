#include "libms/libms.h"

static LMS_MallocFunc sMalloc;
static LMS_FreeFunc sFree;

void LMS_SetMemFuncs(LMS_MallocFunc malloc, LMS_FreeFunc free) {
  sMalloc = malloc;
  sFree = free;
}

void* LMSi_Malloc(size_t size) { return sMalloc(size); }

void LMSi_Free(void* memory) { sFree(memory); }

int LMSi_MemCmp(const char* a, const char* b, int size) {
  for (int i = 0; i < size; ++i) {
    if (a[i] != b[i]) {
      return 0;
    }
  }
  return 1;
}

void LMSi_MemCopy(char* to, const char* from, int size) {
  for (int i = 0; i < size; ++i) {
    to[i] = from[i];
  }
}
