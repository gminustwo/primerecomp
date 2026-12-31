// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFreelookYawBehaviorData.hpp"

SLdrFreelookYawBehaviorData::SLdrFreelookYawBehaviorData() {}

SLdrFreelookYawBehaviorData::~SLdrFreelookYawBehaviorData() {}

ETypedefInterfaceType SLdrFreelookYawBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd733ef08); }

void SLdrFreelookYawBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFreelookYawBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFreelookYawBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFreelookYawBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFreelookYawBehaviorData::Load(SLdrFreelookYawBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79597e48:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x677e154d:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFreelookYawBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x79597e48:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x677e154d:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFreelookYawBehaviorData::DeepCopyTo(const SLdrFreelookYawBehaviorData& from, SLdrFreelookYawBehaviorData& to) {
  to.mSpline = from.mSpline;
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
}

SLdrFreelookYawBehaviorData SLdrFreelookYawBehaviorData::MakeCopy(const SLdrFreelookYawBehaviorData& from) {
  SLdrFreelookYawBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFreelookYawBehaviorData);
