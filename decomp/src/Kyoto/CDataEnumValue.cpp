#include "Kyoto/CDataEnumValue.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

namespace {

constexpr uint kInvalidId = 0x1344b4aa;

const CDataEnumValue skInvalid;

} // namespace

CDataEnumValue::CDataEnumValue() : mId(kInvalidId) {}

const CDataEnumValue& CDataEnumValue::Invalid() { return skInvalid; }

// Only the id is kept. After it come the enum's asset, the value's name and another asset.
CDataEnumValue::CDataEnumValue(CInputStream& in) : mId(in.ReadUint32()) {
  CObjectId type = CObjectId::Invalid();
  type = CObjectId(in);
  const int length = in.ReadInt32();
  in.SkipAhead(ulong(long(length)));
  CObjectId other = CObjectId::Invalid();
  other = CObjectId(in);
}

CDataEnumValue::CDataEnumValue(uint id, CObjectId) : mId(id) {}

CDataEnumValue::CDataEnumValue(uint id) : mId(id) {}

uint CDataEnumValue::GetId() const { return mId; }

bool CDataEnumValue::IsValid() const { return mId != kInvalidId; }
