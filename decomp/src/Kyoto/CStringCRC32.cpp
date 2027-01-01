#include "Kyoto/CStringCRC32.hpp"

#include "Kyoto/CCRC32.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CStringCRC32::CStringCRC32(CInputStream& in) { FromStream(in); }

void CStringCRC32::FromStream(CInputStream& in) {
  mValue = in.ReadUint32();
  const int length = in.ReadInt32(); // the text itself, for debugging
  in.SkipAhead(ulong(long(length)));
}

CStringCRC32::CStringCRC32(uint value) : mValue(value) {}

CStringCRC32::CStringCRC32(uint value, const char*) : mValue(value) {}

const CStringCRC32& CStringCRC32::Empty() {
  static const CStringCRC32 empty = CreateFromString_l("");
  return empty;
}

CStringCRC32 CStringCRC32::CreateFromString(const char* text) {
  return CStringCRC32(CCRC32::CalculateOnString(text, 0xffffffff));
}

CStringCRC32 CStringCRC32::CreateFromString_l(const char* text) {
  return CStringCRC32(CCRC32::CalculateOnString(text, 0xffffffff));
}
