#include "Kyoto/Materials/CPermutation.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/Materials/CShaderIdentifier.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NMaterialUtil {

// Everything below bit count.
static inline ulong low_mask(uint count) { return ~(~0ul << (count % 64)); }

static inline uint get_masked_value(const ulong* words, uchar bitCount, ushort offset) {
  const ushort end = ushort(offset + bitCount);
  const uint first = offset / 64;
  const uint last = ushort((end - 1) / 64);
  const uint shift = offset % 64;
  if (first == last) {
    return uint((words[first] & low_mask(bitCount) << shift) >> shift);
  }
  const uint lowCount = 64 - shift;
  const ulong low = (words[first] & low_mask(lowCount) << shift) >> shift;
  return uint((words[last] & low_mask(end)) << (lowCount % 64) | low);
}

static inline void set_masked_value(ulong* words, uint value, uchar bitCount, ushort offset) {
  const ushort end = ushort(offset + bitCount);
  const uint first = offset / 64;
  const uint last = ushort((end - 1) / 64);
  const uint shift = offset % 64;
  if (first == last) {
    const ulong mask = low_mask(bitCount) << shift;
    words[first] = (words[first] & ~mask) | (ulong(value) << shift & mask);
  } else {
    const ulong mask = low_mask(64 - shift);
    words[first] = (words[first] & ~(mask << shift)) | (value & mask) << shift;
    // The rest of the value should go here, but the game forgets it.
    words[last] &= low_mask(end);
  }
}

CPermutation::CPermutation(CInputStream& in) : mWords() {
  for (ulong& word : mWords) {
    word = in.ReadUint64();
  }
}

void CPermutation::PutTo(COutputStream& out) const {
  for (const ulong word : mWords) {
    out.WriteUint64(word);
  }
}

uint CPermutation::GetMaskedValue(uchar bitCount, ushort offset) const {
  return get_masked_value(mWords, bitCount, offset);
}

void CPermutation::SetMaskedValue(uint value, uchar bitCount, ushort offset) {
  set_masked_value(mWords, value, bitCount, offset);
}

rstl::string CPermutation::AsString() const {
  return CStringExtras::CreateHexFromUInt64Array(mWords, kWordCount, false);
}

rstl::optional_object< CPermutation > CPermutation::FromString(const rstl::string& text) {
  CPermutation result;
  if (!CStringExtras::ConvertToHexUint64Array(result.mWords, kWordCount, text)) {
    return rstl::optional_object< CPermutation >();
  }
  return result;
}

CPermutationBuilder::CPermutationBuilder() : x10_(0), mBitCount(0) {}

void CPermutationBuilder::AppendValue(uint value, uchar bitCount) {
  mResult.SetMaskedValue(value, bitCount, mBitCount);
  mBitCount += bitCount;
}

const CPermutation& CPermutationBuilder::GetResult() const { return mResult; }

CDynamicRuntimeId::CDynamicRuntimeId(CInputStream& in) : mWords() {
  for (ulong& word : mWords) {
    word = in.ReadUint64();
  }
}

void CDynamicRuntimeId::PutTo(COutputStream& out) const {
  for (const ulong word : mWords) {
    out.WriteUint64(word);
  }
}

uint CDynamicRuntimeId::GetMaskedValue(uchar bitCount, ushort offset) const {
  return get_masked_value(mWords, bitCount, offset);
}

void CDynamicRuntimeId::SetMaskedValue(uint value, uchar bitCount, ushort offset) {
  set_masked_value(mWords, value, bitCount, offset);
}

rstl::string CDynamicRuntimeId::AsString() const {
  return CStringExtras::CreateHexFromUInt64Array(mWords, kWordCount, false);
}

rstl::optional_object< CDynamicRuntimeId > CDynamicRuntimeId::FromString(const rstl::string& text) {
  CDynamicRuntimeId result;
  if (!CStringExtras::ConvertToHexUint64Array(result.mWords, kWordCount, text)) {
    return rstl::optional_object< CDynamicRuntimeId >();
  }
  return result;
}

CDynamicRuntimeIdBuilder::CDynamicRuntimeIdBuilder() : x8_(0), mBitCount(0) {}

void CDynamicRuntimeIdBuilder::AppendValue(uint value, uchar bitCount) {
  mResult.SetMaskedValue(value, bitCount, mBitCount);
  mBitCount += bitCount;
}

const CDynamicRuntimeId& CDynamicRuntimeIdBuilder::GetResult() const { return mResult; }

} // namespace NMaterialUtil

// Hexadecimal digits, a line and the technique's letter.
static rstl::string join_text(const rstl::string& technique, const rstl::string& digits) {
  return CStringExtras::ConcatenateStrings({digits, rstl::string_l("_"), technique});
}

// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] static bool split_text(rstl::string& technique, rstl::string& digits, const rstl::string& text) {
  const ulong line = text.find('_');
  if (line == rstl::string::npos) {
    return false;
  }
  digits.assign(text.substr_shared(0, line));
  technique.assign(text.substr_shared(line + 1, rstl::string::npos));
  return true;
}

CShaderIdentifier::CShaderIdentifier(CInputStream& in)
: mTechnique(in.Get< EMaterialTechnique >()), mPermutation(in) {}

void CShaderIdentifier::PutTo(COutputStream& out) const {
  coutput_stream_helper(mTechnique, out);
  mPermutation.PutTo(out);
}

rstl::string CShaderIdentifier::AsString() const {
  return join_text(NMaterialTechnique::get_technique_id_string(mTechnique),
                   mPermutation.AsString());
}

rstl::optional_object< CShaderIdentifier > CShaderIdentifier::FromString(const rstl::string& text) {
  rstl::string techniqueText;
  rstl::string digits;
  if (split_text(techniqueText, digits, text)) {
    const EMaterialTechnique technique =
        NMaterialTechnique::find_technique_from_id_string(techniqueText);
    if (technique != kMT_Invalid) {
      const rstl::optional_object< NMaterialUtil::CPermutation > found =
          NMaterialUtil::CPermutation::FromString(digits);
      if (found.valid()) {
        const NMaterialUtil::CPermutation permutation = *found;
        return CShaderIdentifier(technique, permutation);
      }
    }
  }
  return rstl::optional_object< CShaderIdentifier >();
}

bool operator==(const CShaderIdentifier& a, const CShaderIdentifier& b) {
  return a.GetTechnique() == b.GetTechnique() && a.GetPermutation() == b.GetPermutation();
}

bool operator!=(const CShaderIdentifier& a, const CShaderIdentifier& b) { return !(a == b); }

bool operator<(const CShaderIdentifier& a, const CShaderIdentifier& b) {
  if (a.GetTechnique() < b.GetTechnique()) {
    return true;
  }
  return a.GetTechnique() == b.GetTechnique() && a.GetPermutation() < b.GetPermutation();
}

bool operator>(const CShaderIdentifier& a, const CShaderIdentifier& b) { return b < a; }

bool operator<=(const CShaderIdentifier& a, const CShaderIdentifier& b) { return !(b < a); }

bool operator>=(const CShaderIdentifier& a, const CShaderIdentifier& b) { return !(a < b); }

CShaderRuntimePermId::CShaderRuntimePermId() : mTechnique(kMT_Invalid) {}

CShaderRuntimePermId::CShaderRuntimePermId(EMaterialTechnique technique,
                                           const NMaterialUtil::CDynamicRuntimeId& runtimeId)
: mTechnique(technique), mRuntimeId(runtimeId) {}

CShaderRuntimePermId::CShaderRuntimePermId(CInputStream& in)
: mTechnique(in.Get< EMaterialTechnique >()), mRuntimeId(in) {}

void CShaderRuntimePermId::PutTo(COutputStream& out) const {
  coutput_stream_helper(mTechnique, out);
  mRuntimeId.PutTo(out);
}

EMaterialTechnique CShaderRuntimePermId::GetTechnique() const { return mTechnique; }

const NMaterialUtil::CDynamicRuntimeId& CShaderRuntimePermId::GetRuntimeId() const {
  return mRuntimeId;
}

rstl::string CShaderRuntimePermId::AsString() const {
  return join_text(NMaterialTechnique::get_technique_id_string(mTechnique), mRuntimeId.AsString());
}

rstl::optional_object< CShaderRuntimePermId >
CShaderRuntimePermId::FromString(const rstl::string& text) {
  rstl::string techniqueText;
  rstl::string digits;
  if (split_text(techniqueText, digits, text)) {
    const EMaterialTechnique technique =
        NMaterialTechnique::find_technique_from_id_string(techniqueText);
    if (technique != kMT_Invalid) {
      const rstl::optional_object< NMaterialUtil::CDynamicRuntimeId > runtimeId =
          NMaterialUtil::CDynamicRuntimeId::FromString(digits);
      if (runtimeId.valid()) {
        return CShaderRuntimePermId(technique, *runtimeId);
      }
    }
  }
  return rstl::optional_object< CShaderRuntimePermId >();
}
