#include "Kyoto/Alloc/CMemory.hpp"
#include "rstl/new.hpp"

void* operator new(size_t size, const char* file, const char* type) {
  return CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, file, type);
}

void operator delete(void* ptr, const char*, const char*) { CMemory::Free(ptr); }

void* operator new[](size_t size, const char* file, const char* type) {
  return CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, file, type);
}

void operator delete[](void* ptr, const char*, const char*) { CMemory::Free(ptr); }

void* operator new(size_t size, const char* file, const char* type, IAllocator::EHint hint) {
  return CMemory::Alloc(size, hint, IAllocator::kSC_Default, 8, file, type);
}

void operator delete(void* ptr, const char*, const char*, IAllocator::EHint) {
  CMemory::Free(ptr);
}

void* operator new[](size_t size, const char* file, const char* type, IAllocator::EHint hint) {
  return CMemory::Alloc(size, hint, IAllocator::kSC_Default, 8, file, type);
}

void operator delete[](void* ptr, const char*, const char*, IAllocator::EHint) {
  CMemory::Free(ptr);
}

// This build doesn't count by category.
void* operator new(size_t size, const char* file, const char* type, IAllocator::EHint hint,
                   IAllocator::ECategory) {
  return CMemory::Alloc(size, hint, IAllocator::kSC_Default, 8, file, type);
}

void operator delete(void* ptr, const char*, const char*, IAllocator::EHint,
                     IAllocator::ECategory) {
  CMemory::Free(ptr);
}

void* operator new[](size_t size, const char* file, const char* type, IAllocator::EHint hint,
                     IAllocator::ECategory) {
  return CMemory::Alloc(size, hint, IAllocator::kSC_Default, 8, file, type);
}

void operator delete[](void* ptr, const char*, const char*, IAllocator::EHint,
                       IAllocator::ECategory) {
  CMemory::Free(ptr);
}
