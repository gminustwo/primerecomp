// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLooseData_CameraOverrides_MP1Typedef.hpp"

SLdrLooseData_CameraOverrides_MP1Typedef::SLdrLooseData_CameraOverrides_MP1Typedef()
: x0_(-1.0f)
, x4_(-1.0f) {}

SLdrLooseData_CameraOverrides_MP1Typedef::~SLdrLooseData_CameraOverrides_MP1Typedef() {}

void SLdrLooseData_CameraOverrides_MP1Typedef::Load(SLdrLooseData_CameraOverrides_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x596efb66:
      to.x0_ = in.ReadReal32();
      break;
    case 0x222c46e3:
      to.x4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLooseData_CameraOverrides_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLooseData_CameraOverrides_MP1Typedef::DeepCopyTo(const SLdrLooseData_CameraOverrides_MP1Typedef& from, SLdrLooseData_CameraOverrides_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrLooseData_CameraOverrides_MP1Typedef SLdrLooseData_CameraOverrides_MP1Typedef::MakeCopy(const SLdrLooseData_CameraOverrides_MP1Typedef& from) {
  SLdrLooseData_CameraOverrides_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
