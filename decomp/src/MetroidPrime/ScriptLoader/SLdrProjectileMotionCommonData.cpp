// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"

SLdrProjectileMotionCommonData::SLdrProjectileMotionCommonData()
: x0_(CDataEnumValue::Invalid())
, mIsBounceAllowed(true)
, mIsReflectAllowed(true) {}

SLdrProjectileMotionCommonData::~SLdrProjectileMotionCommonData() {}

void SLdrProjectileMotionCommonData::Load(SLdrProjectileMotionCommonData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa475d01f:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0x87c93856:
      to.mIsBounceAllowed = in.ReadBool();
      break;
    case 0xda8ed788:
      to.mIsReflectAllowed = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionCommonData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectileMotionCommonData::DeepCopyTo(const SLdrProjectileMotionCommonData& from, SLdrProjectileMotionCommonData& to) {
  to.x0_ = from.x0_;
  to.mIsBounceAllowed = from.mIsBounceAllowed;
  to.mIsReflectAllowed = from.mIsReflectAllowed;
}

SLdrProjectileMotionCommonData SLdrProjectileMotionCommonData::MakeCopy(const SLdrProjectileMotionCommonData& from) {
  SLdrProjectileMotionCommonData copy;
  DeepCopyTo(from, copy);
  return copy;
}
