#include "Kyoto/Animation/CPASAnimParm.hpp"

CPASAnimParm::CPASAnimParm(UParmValue value, EParmType type) : mValue(value), mType(type) {}

CPASAnimParm CPASAnimParm::NoParameter() {
  UParmValue value;
  value.mInt = -1;
  return CPASAnimParm(value, kPT_None);
}

CPASAnimParm CPASAnimParm::FromInt32(int value) {
  UParmValue parm;
  parm.mInt = value;
  return CPASAnimParm(parm, kPT_Int32);
}

CPASAnimParm CPASAnimParm::FromUint32(uint value) {
  UParmValue parm;
  parm.mUint = value;
  return CPASAnimParm(parm, kPT_UInt32);
}

CPASAnimParm CPASAnimParm::FromReal32(float value) {
  UParmValue parm;
  parm.mFloat = value;
  return CPASAnimParm(parm, kPT_Float);
}

CPASAnimParm CPASAnimParm::FromBool(bool value) {
  UParmValue parm;
  parm.mBool = value;
  return CPASAnimParm(parm, kPT_Bool);
}

CPASAnimParm CPASAnimParm::FromEnum(int value) {
  UParmValue parm;
  parm.mInt = value;
  return CPASAnimParm(parm, kPT_Enum);
}

CPASAnimParm CPASAnimParm::FromHash(uint value) {
  UParmValue parm;
  parm.mUint = value;
  return CPASAnimParm(parm, kPT_Hash);
}

int CPASAnimParm::GetInt32Value() const { return mValue.mInt; }
uint CPASAnimParm::GetUint32Value() const { return mValue.mUint; }
float CPASAnimParm::GetReal32Value() const { return mValue.mFloat; }
bool CPASAnimParm::GetBoolValue() const { return mValue.mBool; }
int CPASAnimParm::GetEnumValue() const { return mValue.mInt; }
uint CPASAnimParm::GetHashValue() const { return mValue.mUint; }
