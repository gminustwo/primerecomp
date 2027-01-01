// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFreelookPitchBehaviorData.hpp"

SLdrFreelookPitchBehaviorData::SLdrFreelookPitchBehaviorData()
: mMinPitch(-4e+01f)
, mMaxPitch(4e+01f)
, mInitialPitch(8.0f) {}

SLdrFreelookPitchBehaviorData::~SLdrFreelookPitchBehaviorData() {}

ETypedefInterfaceType SLdrFreelookPitchBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xdb36b1cf); }

void SLdrFreelookPitchBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFreelookPitchBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFreelookPitchBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFreelookPitchBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFreelookPitchBehaviorData::Load(SLdrFreelookPitchBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6e3ab6dc:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0xb1659f65:
      to.mMinPitch = in.ReadReal32();
      break;
    case 0x9279d5e4:
      to.mMaxPitch = in.ReadReal32();
      break;
    case 0x3533d6f1:
      to.mInitialPitch = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFreelookPitchBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6e3ab6dc:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFreelookPitchBehaviorData::DeepCopyTo(const SLdrFreelookPitchBehaviorData& from, SLdrFreelookPitchBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mMinPitch = from.mMinPitch;
  to.mMaxPitch = from.mMaxPitch;
  to.mInitialPitch = from.mInitialPitch;
}

SLdrFreelookPitchBehaviorData SLdrFreelookPitchBehaviorData::MakeCopy(const SLdrFreelookPitchBehaviorData& from) {
  SLdrFreelookPitchBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFreelookPitchBehaviorData);
