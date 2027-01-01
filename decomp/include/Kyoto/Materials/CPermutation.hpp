#pragma once

#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

namespace NMaterialUtil {

// Which option of each feature a shader was built with: the options' numbers one after the other,
// each in as many bits as its feature needs.
class CPermutation {
public:
  inline CPermutation() : mWords() {}
  inline CPermutation(ulong low, ulong high) : mWords{low, high} {}
  CPermutation(CInputStream& in);

  void PutTo(COutputStream& out) const;

  uint GetMaskedValue(uchar bitCount, ushort offset) const;
  void SetMaskedValue(uint value, uchar bitCount, ushort offset);

  rstl::string AsString() const;
  static rstl::optional_object< CPermutation > FromString(const rstl::string& text);

  inline ulong GetWord(int i) const { return mWords[i]; }

private:
  static const int kWordCount = 2;

  ulong mWords[kWordCount];
};
CHECK_SIZEOF(CPermutation, 0x10);

inline bool operator==(const CPermutation& a, const CPermutation& b) {
  return a.GetWord(0) == b.GetWord(0) && a.GetWord(1) == b.GetWord(1);
}
inline bool operator<(const CPermutation& a, const CPermutation& b) {
  return a.GetWord(0) == b.GetWord(0) ? a.GetWord(1) < b.GetWord(1) : a.GetWord(0) < b.GetWord(0);
}

class CPermutationBuilder {
public:
  CPermutationBuilder();

  void AppendValue(uint value, uchar bitCount);
  const CPermutation& GetResult() const;

private:
  CPermutation mResult;
  ushort x10_;
  ushort mBitCount;
};
CHECK_SIZEOF(CPermutationBuilder, 0x18);

// The same for the features whose options are chosen while the game runs.
class CDynamicRuntimeId {
public:
  inline CDynamicRuntimeId() : mWords() {}
  CDynamicRuntimeId(CInputStream& in);

  void PutTo(COutputStream& out) const;

  uint GetMaskedValue(uchar bitCount, ushort offset) const;
  void SetMaskedValue(uint value, uchar bitCount, ushort offset);

  rstl::string AsString() const;
  static rstl::optional_object< CDynamicRuntimeId > FromString(const rstl::string& text);

  inline ulong GetWord(int i) const { return mWords[i]; }

private:
  static const int kWordCount = 1;

  ulong mWords[kWordCount];
};
CHECK_SIZEOF(CDynamicRuntimeId, 0x8);

inline bool operator==(const CDynamicRuntimeId& a, const CDynamicRuntimeId& b) {
  return a.GetWord(0) == b.GetWord(0);
}
inline bool operator<(const CDynamicRuntimeId& a, const CDynamicRuntimeId& b) {
  return a.GetWord(0) < b.GetWord(0);
}

class CDynamicRuntimeIdBuilder {
public:
  CDynamicRuntimeIdBuilder();

  void AppendValue(uint value, uchar bitCount);
  const CDynamicRuntimeId& GetResult() const;

private:
  CDynamicRuntimeId mResult;
  ushort x8_;
  ushort mBitCount;
};
CHECK_SIZEOF(CDynamicRuntimeIdBuilder, 0x10);

} // namespace NMaterialUtil
