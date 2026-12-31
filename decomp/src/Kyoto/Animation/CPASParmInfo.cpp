#include "Kyoto/Animation/CPASParmInfo.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CPASParmInfo::CPASParmInfo()
: mId(uint(-1))
, mType(CPASAnimParm::kPT_None)
, mWeightFunction(kWF_Invalid)
, mWeight(0.f)
, mMin(CPASAnimParm::FromInt32(0).GetParameterValue())
, mMax(CPASAnimParm::FromInt32(0).GetParameterValue()) {}

CPASParmInfo::CPASParmInfo(uint id, CPASAnimParm::EParmType type, EWeightFunction weightFunction,
                           float weight, CPASAnimParm::UParmValue min, CPASAnimParm::UParmValue max)
: mId(id), mType(type), mWeightFunction(weightFunction), mWeight(weight), mMin(min), mMax(max) {}

CPASParmInfo::CPASParmInfo(NPASDatabase::EFileVersion version, CInputStream& in)
: mId(uint(-1))
, mType(CPASAnimParm::kPT_None)
, mWeightFunction(kWF_Invalid)
, mWeight(0.f)
, mMin(CPASAnimParm::FromInt32(0).GetParameterValue())
, mMax(CPASAnimParm::FromInt32(0).GetParameterValue()) {
  if (version == NPASDatabase::kFV_Pas6) {
    mId = in.Get< uint >();
  }
  const CPASAnimParm::EParmType type = CPASAnimParm::EParmType(in.Get< int >());
  mType = type;
  mWeightFunction = EWeightFunction(in.Get< int >());
  mWeight = in.Get< float >();

  switch (type) {
  case CPASAnimParm::kPT_Int32:
    mMin.mInt = in.Get< int >();
    mMax.mInt = in.Get< int >();
    break;
  case CPASAnimParm::kPT_UInt32:
  case CPASAnimParm::kPT_Hash:
    mMin.mUint = in.Get< uint >();
    mMax.mUint = in.Get< uint >();
    break;
  case CPASAnimParm::kPT_Float:
    mMin.mFloat = in.Get< float >();
    mMax.mFloat = in.Get< float >();
    break;
  case CPASAnimParm::kPT_Bool:
    mMin.mBool = in.Get< bool >();
    mMax.mBool = in.Get< bool >();
    break;
  case CPASAnimParm::kPT_Enum:
    mMin.mInt = in.Get< int >();
    mMax.mInt = in.Get< int >();
    break;
  default:
    break;
  }
}

void CPASParmInfo::SetParameterType(CPASAnimParm::EParmType type) { mType = type; }
void CPASParmInfo::SetWeightFunction(EWeightFunction weightFunction) { mWeightFunction = weightFunction; }
void CPASParmInfo::SetParameterWeight(float weight) { mWeight = weight; }
void CPASParmInfo::SetParameterMinValue(CPASAnimParm::UParmValue min) { mMin = min; }
void CPASParmInfo::SetParameterMaxValue(CPASAnimParm::UParmValue max) { mMax = max; }

void CPASParmInfo::PutTo(NPASDatabase::EFileVersion version, COutputStream& out) const {
  if (version == NPASDatabase::kFV_Pas6) {
    out.WriteUint32(mId);
  }
  out.WriteInt32(mType);
  out.WriteInt32(mWeightFunction);
  out.WriteReal32(mWeight);

  switch (mType) {
  case CPASAnimParm::kPT_Int32:
    out.WriteInt32(mMin.mInt);
    out.WriteInt32(mMax.mInt);
    break;
  case CPASAnimParm::kPT_UInt32:
  case CPASAnimParm::kPT_Hash:
    out.WriteUint32(mMin.mUint);
    out.WriteUint32(mMax.mUint);
    break;
  case CPASAnimParm::kPT_Float:
    out.WriteReal32(mMin.mFloat);
    out.WriteReal32(mMax.mFloat);
    break;
  case CPASAnimParm::kPT_Bool:
    out.WriteBool(mMin.mBool);
    out.WriteBool(mMax.mBool);
    break;
  case CPASAnimParm::kPT_Enum:
    out.WriteInt32(mMin.mInt);
    out.WriteInt32(mMax.mInt);
    break;
  default:
    break;
  }
}
