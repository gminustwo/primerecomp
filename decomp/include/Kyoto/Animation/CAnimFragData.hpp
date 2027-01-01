#pragma once

#include "types.h"

// A fragment is one kind of data of a skeleton's nodes, say all rotations. The names of the fields are guesses, and so
// is what the kinds are.
#pragma pack(push, 2)
struct SAnimFragInfo {
  uint mKind : 4; // 5: states, one bit each
  uint mCount : 11;
  uint x1_7_ : 1;
  uint mSize : 15;
  uint x3_7_ : 1;
  ushort mMove; // 1: it moves the character
};
#pragma pack(pop)
CHECK_SIZEOF(SAnimFragInfo, 0x6);

class CAnimFragData {
public:
  static void AllocContextDataExt(int headerSize, int extCount, int count, const SAnimFragInfo* infos,
                                  CAnimFragData**& data);
  static void AllocStateContextData(int count, const SAnimFragInfo* infos, CAnimFragData**& data,
                                    CAnimFragData**& stateData);
  static CAnimFragData** AllocContextData(int count, const SAnimFragInfo* infos);

  // The game inlines these; the names are guesses.
  inline uint GetKind() const { return mKind; }
  inline uint GetCount() const { return mCount; }
  inline void SetInfo(const SAnimFragInfo& info) {
    mCount = info.mCount;
    mKind = info.mKind;
  }
  inline void SetMask(uint mask) { mMask = mask; }
  inline uint GetSize() const { return mSize; }
  inline uint GetMask() const { return mMask; }
  inline void* GetData() { return this + 1; }
  inline const void* GetData() const { return this + 1; }

  inline void Init(const SAnimFragInfo& info) {
    mKind = info.mKind;
    mCount = info.mCount;
    x1_7_ = info.x1_7_;
    mSize = info.mSize;
    mMask = 0;
  }

private:
  // Both the data and the list of where it is; returns where the data ends.
  static inline char* InitSet(char* at, int count, const SAnimFragInfo* infos, CAnimFragData** data);

  uint mKind : 4;
  uint mCount : 11;
  uint x1_7_ : 1;
  uint mSize : 15;
  uint x3_7_ : 1;
  uint mMask; // which of its values are there
};
CHECK_SIZEOF(CAnimFragData, 0x8);
