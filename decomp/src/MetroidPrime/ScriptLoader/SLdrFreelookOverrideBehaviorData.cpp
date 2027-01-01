// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFreelookOverrideBehaviorData.hpp"

SLdrFreelookOverrideBehaviorData::SLdrFreelookOverrideBehaviorData()
: mRecenterDelay(3.0f) {}

SLdrFreelookOverrideBehaviorData::~SLdrFreelookOverrideBehaviorData() {}

ETypedefInterfaceType SLdrFreelookOverrideBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcc3837b1); }

void SLdrFreelookOverrideBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFreelookOverrideBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFreelookOverrideBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFreelookOverrideBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFreelookOverrideBehaviorData::Load(SLdrFreelookOverrideBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf2f60edb:
      NScriptLoader::LoadTypedefs(to.mBehaviors, in, context);
      break;
    case 0x125db925:
      NScriptLoader::LoadTypedefs(to.mFreelookBehaviors, in, context);
      break;
    case 0xa638514a:
      SLdrFreeLookDeactivateData::Load(to.mFreeLookDeactivateData, in, context);
      break;
    case 0x75e2bee1:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x0cfd871d:
      to.mRecenterDelay = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFreelookOverrideBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf2f60edb:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICameraBehaviorData > >(size, in);
      break;
    case 0x125db925:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrICameraBehaviorData > >(size, in);
      break;
    case 0xa638514a:
      size += SLdrFreeLookDeactivateData::CalculateAllocatedMemorySize(in);
      break;
    case 0x75e2bee1:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFreelookOverrideBehaviorData::DeepCopyTo(const SLdrFreelookOverrideBehaviorData& from, SLdrFreelookOverrideBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mBehaviors, to.mBehaviors);
  NScriptLoader::DeepCopy(from.mFreelookBehaviors, to.mFreelookBehaviors);
  SLdrFreeLookDeactivateData::DeepCopyTo(from.mFreeLookDeactivateData, to.mFreeLookDeactivateData);
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mRecenterDelay = from.mRecenterDelay;
}

SLdrFreelookOverrideBehaviorData SLdrFreelookOverrideBehaviorData::MakeCopy(const SLdrFreelookOverrideBehaviorData& from) {
  SLdrFreelookOverrideBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFreelookOverrideBehaviorData);
