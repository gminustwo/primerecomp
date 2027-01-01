// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAiTarget.hpp"

SLdrAiTarget::SLdrAiTarget() {}

SLdrAiTarget::~SLdrAiTarget() {}

void SLdrAiTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAiTarget::Load(SLdrAiTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x41560f1d:
      SLdrAiTargetType::Load(to.mAiTargetType, in, context);
      break;
    case 0x50b083e7:
      SLdrTeamSizeTargetPriorityModifiers::Load(to.mTeamSizeTargetPriorityModifiers, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAiTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x41560f1d:
      size += SLdrAiTargetType::CalculateAllocatedMemorySize(in);
      break;
    case 0x50b083e7:
      size += SLdrTeamSizeTargetPriorityModifiers::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAiTarget::DeepCopyTo(const SLdrAiTarget& from, SLdrAiTarget& to) {
  SLdrAiTargetType::DeepCopyTo(from.mAiTargetType, to.mAiTargetType);
  SLdrTeamSizeTargetPriorityModifiers::DeepCopyTo(from.mTeamSizeTargetPriorityModifiers, to.mTeamSizeTargetPriorityModifiers);
}

SLdrAiTarget SLdrAiTarget::MakeCopy(const SLdrAiTarget& from) {
  SLdrAiTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAiTarget);
