#include "Kyoto/CObjectTag.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

const CObjectId gkInvalidAssetId(CGuid::skInvalidGuidBase);
const CObjectTag gkInvalidCObjectTag;

extern "C" {
int isprint(int c);
int toupper(int c);
}

static char sTypeText[5];

CObjectTag::CObjectTag(CInputStream& in)
: mType(in.ReadUint32()), mId(in), mRequester(CObjectId::Invalid()), mAllocator(nullptr) {}

void CObjectTag::PutTo(COutputStream& out) const {
  out.WriteUint32(mType);
  mId.PutTo(out);
}

const CObjectTag& CObjectTag::Invalid() { return gkInvalidCObjectTag; }

// Until the next call.
const char* CObjectTag::Type2Text(uint type) {
  sTypeText[0] = char(toupper(uchar(type >> 24)));
  sTypeText[1] = char(toupper(uchar(type >> 16)));
  sTypeText[2] = char(toupper(uchar(type >> 8)));
  sTypeText[3] = char(toupper(uchar(type)));
  sTypeText[4] = '\0';
  for (int i = 0; i < 4; ++i) {
    if (!isprint(sTypeText[i])) {
      sTypeText[i] = '-';
    }
  }
  return sTypeText;
}

uint CObjectTag::Text2Type(const char* text) {
  if (text != nullptr && isprint(text[0]) && isprint(text[1]) && isprint(text[2]) && isprint(text[3])) {
    return uint(toupper(text[0])) << 24 | uint(toupper(text[1])) << 16 | uint(toupper(text[2])) << 8 |
           uint(toupper(text[3]));
  }
  return 0;
}

uint CObjectTag::NormType(uint type) { return Text2Type(Type2Text(type)); }

bool CObjectTag::ValidateType(uint type) { return Text2Type(Type2Text(type)) == type; }

const char* CObjectTag::Id2Text(void* buf, size_t len, const CObjectId& id) {
  struct SParts {
    uint mData1;
    ushort mData2;
    ushort mData3;
    uchar mData4[8];
  };
  const SParts& parts = reinterpret_cast< const SParts& >(id);
  CBasics::StringizeToBuffer(static_cast< char* >(buf), uint(len),
                             "%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x", parts.mData1, parts.mData2,
                             parts.mData3, parts.mData4[0], parts.mData4[1], parts.mData4[2], parts.mData4[3],
                             parts.mData4[4], parts.mData4[5], parts.mData4[6], parts.mData4[7]);
  return static_cast< const char* >(buf);
}

const uint& CObjectTag::GetType(const IAllocator::SDebugInfo& info) { return info.mObjectType; }
uint& CObjectTag::Type(IAllocator::SDebugInfo& info) { return info.mObjectType; }
const CObjectId& CObjectTag::GetId(const IAllocator::SDebugInfo& info) { return info.mObjectId; }
CObjectId& CObjectTag::Id(IAllocator::SDebugInfo& info) { return info.mObjectId; }
