// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraFlags.hpp"

SLdrCameraFlags::SLdrCameraFlags()
: x0_(false)
, x1_(false)
, mIncludePlatformMotion(false)
, x3_(true) {}

SLdrCameraFlags::~SLdrCameraFlags() {}

void SLdrCameraFlags::Load(SLdrCameraFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd4610ace:
      to.x0_ = in.ReadBool();
      break;
    case 0xc02beccd:
      to.x1_ = in.ReadBool();
      break;
    case 0xfae852fa:
      to.mIncludePlatformMotion = in.ReadBool();
      break;
    case 0x51f2e575:
      to.x3_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraFlags::DeepCopyTo(const SLdrCameraFlags& from, SLdrCameraFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.mIncludePlatformMotion = from.mIncludePlatformMotion;
  to.x3_ = from.x3_;
}

SLdrCameraFlags SLdrCameraFlags::MakeCopy(const SLdrCameraFlags& from) {
  SLdrCameraFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
