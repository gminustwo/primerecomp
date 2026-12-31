#include "Kyoto/Animation/CPASAnimInfo.hpp"

CPASAnimInfo::CPASAnimInfo(int id) : mId(id) {}

CPASAnimInfo::CPASAnimInfo(int id, const Values& values) : mId(id), mValues(values) {}

CPASAnimParm CPASAnimInfo::GetAnimParmData(uint index, CPASAnimParm::EParmType type) const {
  const CPASAnimParm::UParmValue& value = mValues.data()[index];
  switch (type) {
  case CPASAnimParm::kPT_Int32:
    return CPASAnimParm::FromInt32(value.mInt);
  case CPASAnimParm::kPT_UInt32:
    return CPASAnimParm::FromUint32(value.mUint);
  case CPASAnimParm::kPT_Float:
    return CPASAnimParm::FromReal32(value.mFloat);
  case CPASAnimParm::kPT_Bool:
    return CPASAnimParm::FromBool(value.mBool);
  case CPASAnimParm::kPT_Enum:
    return CPASAnimParm::FromEnum(value.mInt);
  case CPASAnimParm::kPT_Hash:
    return CPASAnimParm::FromHash(value.mUint);
  default:
    return CPASAnimParm::NoParameter();
  }
}

const CPASAnimParm::UParmValue& CPASAnimInfo::GetAnimParmValue(uint index) const { return mValues.data()[index]; }
