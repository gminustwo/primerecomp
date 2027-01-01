// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpinCameraBehaviorData.hpp"

SLdrSpinCameraBehaviorData::SLdrSpinCameraBehaviorData()
: mRotationSpeed(0.0f) {}

SLdrSpinCameraBehaviorData::~SLdrSpinCameraBehaviorData() {}

ETypedefInterfaceType SLdrSpinCameraBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x29219f57); }

void SLdrSpinCameraBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSpinCameraBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrSpinCameraBehaviorData > copy = rstl::make_ncrc_ptr< SLdrSpinCameraBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSpinCameraBehaviorData::Load(SLdrSpinCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc0ad22e0:
      to.mRotationSpeed = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpinCameraBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSpinCameraBehaviorData::DeepCopyTo(const SLdrSpinCameraBehaviorData& from, SLdrSpinCameraBehaviorData& to) {
  to.mRotationSpeed = from.mRotationSpeed;
}

SLdrSpinCameraBehaviorData SLdrSpinCameraBehaviorData::MakeCopy(const SLdrSpinCameraBehaviorData& from) {
  SLdrSpinCameraBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSpinCameraBehaviorData);
