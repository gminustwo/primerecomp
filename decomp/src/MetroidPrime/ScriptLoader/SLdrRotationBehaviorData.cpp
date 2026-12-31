// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRotationBehaviorData.hpp"

SLdrRotationBehaviorData::SLdrRotationBehaviorData() {}

SLdrRotationBehaviorData::~SLdrRotationBehaviorData() {}

ETypedefInterfaceType SLdrRotationBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x99a5de2a); }

void SLdrRotationBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRotationBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrRotationBehaviorData > copy = rstl::make_ncrc_ptr< SLdrRotationBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRotationBehaviorData::Load(SLdrRotationBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83c90ac7:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRotationBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x83c90ac7:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRotationBehaviorData::DeepCopyTo(const SLdrRotationBehaviorData& from, SLdrRotationBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
}

SLdrRotationBehaviorData SLdrRotationBehaviorData::MakeCopy(const SLdrRotationBehaviorData& from) {
  SLdrRotationBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRotationBehaviorData);
