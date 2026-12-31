#include "Kyoto/CFourCC.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static inline uint InReadingOrder(uint value, CInputStream::EFileEndianMode endian) {
  return endian == CInputStream::kFEM_Big ? __builtin_bswap32(value) : value;
}

static inline uint Character(const rstl::string& text, size_t index) {
  return index < text.size() ? uint(uchar(text[index])) << (index * 8) : uint(' ') << (index * 8);
}

static inline uint Read(CInputStream& in, CInputStream::EReadAdvance advance) {
  const CInputStream::EFileEndianMode endian = in.GetEndian();
  return InReadingOrder(in.ReadUint32(advance), endian);
}

CFourCC CFourCC::PeekFourCC(CInputStream& in) { return CFourCC(in, kPC_Peek); }

bool CFourCC::TryParse(const rstl::string& text, CFourCC& out) {
  if (text.size() > 4) {
    return false;
  }
  out = CFourCC(text);
  return true;
}

CFourCC::CFourCC(const rstl::string& text)
: mValue(Character(text, 0) | Character(text, 1) | Character(text, 2) | Character(text, 3)) {}

CFourCC::CFourCC(CInputStream& in) : mValue(Read(in, CInputStream::kRA_Advance)) {}

void CFourCC::PutTo(COutputStream& out) const { out.WriteUint32(mValue); }

size_t CFourCC::GetPutToSize() const { return sizeof(mValue); }

CFourCC::CFourCC(CInputStream& in, EPeekConstructor) : mValue(Read(in, CInputStream::kRA_Peek)) {}
