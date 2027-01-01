// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraShakerNewMP1.hpp"

SLdrCameraShakerNewMP1::SLdrCameraShakerNewMP1() {}

SLdrCameraShakerNewMP1::~SLdrCameraShakerNewMP1() {}

void SLdrCameraShakerNewMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraShakerNewMP1::Load(SLdrCameraShakerNewMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb1db982f:
      SLdrFlags2_MP1Typedef::Load(to.mFlags, in, context);
      break;
    case 0x1b0b9809:
      SLdrGeneralData_MP1Typedef::Load(to.mGeneralData, in, context);
      break;
    case 0x640f115a:
      SLdrHorizontalMotion2_MP1Typedef::Load(to.mShakerX, in, context);
      break;
    case 0x56c91c70:
      SLdrHorizontalMotion2_MP1Typedef::Load(to.mShakerY, in, context);
      break;
    case 0xf75e7bc2:
      SLdrHorizontalMotion2_MP1Typedef::Load(to.mShakerZ, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraShakerNewMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb1db982f:
      size += SLdrFlags2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1b0b9809:
      size += SLdrGeneralData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x640f115a:
      size += SLdrHorizontalMotion2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x56c91c70:
      size += SLdrHorizontalMotion2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf75e7bc2:
      size += SLdrHorizontalMotion2_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraShakerNewMP1::DeepCopyTo(const SLdrCameraShakerNewMP1& from, SLdrCameraShakerNewMP1& to) {
  SLdrFlags2_MP1Typedef::DeepCopyTo(from.mFlags, to.mFlags);
  SLdrGeneralData_MP1Typedef::DeepCopyTo(from.mGeneralData, to.mGeneralData);
  SLdrHorizontalMotion2_MP1Typedef::DeepCopyTo(from.mShakerX, to.mShakerX);
  SLdrHorizontalMotion2_MP1Typedef::DeepCopyTo(from.mShakerY, to.mShakerY);
  SLdrHorizontalMotion2_MP1Typedef::DeepCopyTo(from.mShakerZ, to.mShakerZ);
}

SLdrCameraShakerNewMP1 SLdrCameraShakerNewMP1::MakeCopy(const SLdrCameraShakerNewMP1& from) {
  SLdrCameraShakerNewMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraShakerNewMP1);
