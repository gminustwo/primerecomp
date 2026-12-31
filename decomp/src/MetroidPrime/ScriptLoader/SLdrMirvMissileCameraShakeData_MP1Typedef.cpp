// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMirvMissileCameraShakeData_MP1Typedef.hpp"

SLdrMirvMissileCameraShakeData_MP1Typedef::SLdrMirvMissileCameraShakeData_MP1Typedef()
: x18_(1.0f)
, x1c_(true)
, x1d_(false) {}

SLdrMirvMissileCameraShakeData_MP1Typedef::~SLdrMirvMissileCameraShakeData_MP1Typedef() {}

void SLdrMirvMissileCameraShakeData_MP1Typedef::Load(SLdrMirvMissileCameraShakeData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9028bb8f:
      SLdrVector_MP1Typedef::Load(to.x0_, in, context);
      break;
    case 0x4119b72b:
      SLdrVector_MP1Typedef::Load(to.xc_, in, context);
      break;
    case 0x3ec07125:
      to.x18_ = in.ReadReal32();
      break;
    case 0xcb9fae9b:
      to.x1c_ = in.ReadBool();
      break;
    case 0x5100f6a1:
      to.x1d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMirvMissileCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9028bb8f:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4119b72b:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMirvMissileCameraShakeData_MP1Typedef::DeepCopyTo(const SLdrMirvMissileCameraShakeData_MP1Typedef& from, SLdrMirvMissileCameraShakeData_MP1Typedef& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.x0_, to.x0_);
  SLdrVector_MP1Typedef::DeepCopyTo(from.xc_, to.xc_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x1d_ = from.x1d_;
}

SLdrMirvMissileCameraShakeData_MP1Typedef SLdrMirvMissileCameraShakeData_MP1Typedef::MakeCopy(const SLdrMirvMissileCameraShakeData_MP1Typedef& from) {
  SLdrMirvMissileCameraShakeData_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
