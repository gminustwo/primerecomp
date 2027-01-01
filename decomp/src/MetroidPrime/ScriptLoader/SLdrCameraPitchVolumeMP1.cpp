// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraPitchVolumeMP1.hpp"

SLdrCameraPitchVolumeMP1::SLdrCameraPitchVolumeMP1()
: mUpPitch(0.0f)
, mDownPitch(0.0f)
, mMaxInterpDistance(0.0f) {}

SLdrCameraPitchVolumeMP1::~SLdrCameraPitchVolumeMP1() {}

void SLdrCameraPitchVolumeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraPitchVolumeMP1::Load(SLdrCameraPitchVolumeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x028f5145:
      to.mUpPitch = in.ReadReal32();
      break;
    case 0x07004b5c:
      to.mDownPitch = in.ReadReal32();
      break;
    case 0x1d6bb905:
      to.mMaxInterpDistance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraPitchVolumeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraPitchVolumeMP1::DeepCopyTo(const SLdrCameraPitchVolumeMP1& from, SLdrCameraPitchVolumeMP1& to) {
  to.mUpPitch = from.mUpPitch;
  to.mDownPitch = from.mDownPitch;
  to.mMaxInterpDistance = from.mMaxInterpDistance;
}

SLdrCameraPitchVolumeMP1 SLdrCameraPitchVolumeMP1::MakeCopy(const SLdrCameraPitchVolumeMP1& from) {
  SLdrCameraPitchVolumeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraPitchVolumeMP1);
