#include "Kyoto/Animation/CAnimFragData.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"

// All fragments' sizes with their headers.
static inline int GetTotalSize(int count, const SAnimFragInfo* infos) {
  int size = 0;
  for (int i = 0; i < count; ++i) {
    size += infos[i].mSize + int(sizeof(CAnimFragData));
  }
  return size;
}

static inline void* AllocZeroed(int size) {
  void* const block = CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8");
  CBasics::FastZeroMemory(block, size);
  return block;
}

inline char* CAnimFragData::InitSet(char* at, int count, const SAnimFragInfo* infos, CAnimFragData** data) {
  for (int i = 0; i < count; ++i) {
    CAnimFragData* const frag = reinterpret_cast< CAnimFragData* >(at);
    frag->Init(infos[i]);
    data[i] = frag;
    at += infos[i].mSize + int(sizeof(CAnimFragData));
  }
  return at;
}

void CAnimFragData::AllocContextDataExt(int headerSize, int extCount, int count, const SAnimFragInfo* infos,
                                        CAnimFragData**& data) {
  const int pointersSize = (extCount + count) * int(sizeof(CAnimFragData*));
  char* const block = static_cast< char* >(AllocZeroed(headerSize + pointersSize + GetTotalSize(count, infos)));
  CAnimFragData** const pointers = reinterpret_cast< CAnimFragData** >(block + headerSize) + extCount;
  InitSet(block + pointersSize + headerSize, count, infos, pointers);
  data = pointers;
}

void CAnimFragData::AllocStateContextData(int count, const SAnimFragInfo* infos, CAnimFragData**& data,
                                          CAnimFragData**& stateData) {
  const int pointersSize = count * int(sizeof(CAnimFragData*));
  char* const block = static_cast< char* >(AllocZeroed((pointersSize + GetTotalSize(count, infos)) * 2));
  CAnimFragData** const pointers = reinterpret_cast< CAnimFragData** >(block);
  char* const second = InitSet(block + pointersSize, count, infos, pointers);
  data = pointers;
  CAnimFragData** const statePointers = reinterpret_cast< CAnimFragData** >(second);
  InitSet(second + pointersSize, count, infos, statePointers);
  stateData = statePointers;
}

CAnimFragData** CAnimFragData::AllocContextData(int count, const SAnimFragInfo* infos) {
  CAnimFragData** data = nullptr;
  AllocContextDataExt(0, 0, count, infos, data);
  return data;
}
