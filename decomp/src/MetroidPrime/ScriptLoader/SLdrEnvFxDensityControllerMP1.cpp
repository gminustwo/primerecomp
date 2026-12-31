// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvFxDensityControllerMP1.hpp"

SLdrEnvFxDensityControllerMP1::SLdrEnvFxDensityControllerMP1()
: mDensity(0.5f)
, mMaxDensityDeltaSpeed(500)
, x10_(1.0f) {}

SLdrEnvFxDensityControllerMP1::~SLdrEnvFxDensityControllerMP1() {}

void SLdrEnvFxDensityControllerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEnvFxDensityControllerMP1::Load(SLdrEnvFxDensityControllerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa202f77e:
      to.mDensity = in.ReadReal32();
      break;
    case 0x404f9e1c:
      to.mMaxDensityDeltaSpeed = in.ReadInt32();
      break;
    case 0x19da7ec9:
      to.x10_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvFxDensityControllerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnvFxDensityControllerMP1::DeepCopyTo(const SLdrEnvFxDensityControllerMP1& from, SLdrEnvFxDensityControllerMP1& to) {
  to.mDensity = from.mDensity;
  to.mMaxDensityDeltaSpeed = from.mMaxDensityDeltaSpeed;
  to.x10_ = from.x10_;
}

SLdrEnvFxDensityControllerMP1 SLdrEnvFxDensityControllerMP1::MakeCopy(const SLdrEnvFxDensityControllerMP1& from) {
  SLdrEnvFxDensityControllerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEnvFxDensityControllerMP1);
