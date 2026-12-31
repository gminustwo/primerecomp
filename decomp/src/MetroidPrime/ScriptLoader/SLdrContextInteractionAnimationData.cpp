// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimationData.hpp"

SLdrContextInteractionAnimationData::SLdrContextInteractionAnimationData()
: x0_(CObjectId::Invalid())
, mContextInteractionType(ELdrContextInteractionType(0)) {}

SLdrContextInteractionAnimationData::~SLdrContextInteractionAnimationData() {}

void SLdrContextInteractionAnimationData::Load(SLdrContextInteractionAnimationData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46d5da72:
      to.x0_ = CObjectId(in);
      break;
    case 0x8391002a:
      SLdrContextInteractionAnimationData_Simple::Load(to.mContextInteractionAnimationData_Simple, in, context);
      break;
    case 0xc41e1a9a:
      SLdrContextInteractionAnimationData_LoopGrid::Load(to.mContextInteractionAnimationData_LoopGrid, in, context);
      break;
    case 0xa6d4ea3f:
      to.mContextInteractionType = LdrToEnum_ContextInteractionType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContextInteractionAnimationData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8391002a:
      size += SLdrContextInteractionAnimationData_Simple::CalculateAllocatedMemorySize(in);
      break;
    case 0xc41e1a9a:
      size += SLdrContextInteractionAnimationData_LoopGrid::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrContextInteractionAnimationData::DeepCopyTo(const SLdrContextInteractionAnimationData& from, SLdrContextInteractionAnimationData& to) {
  to.x0_ = from.x0_;
  SLdrContextInteractionAnimationData_Simple::DeepCopyTo(from.mContextInteractionAnimationData_Simple, to.mContextInteractionAnimationData_Simple);
  SLdrContextInteractionAnimationData_LoopGrid::DeepCopyTo(from.mContextInteractionAnimationData_LoopGrid, to.mContextInteractionAnimationData_LoopGrid);
  to.mContextInteractionType = from.mContextInteractionType;
}

SLdrContextInteractionAnimationData SLdrContextInteractionAnimationData::MakeCopy(const SLdrContextInteractionAnimationData& from) {
  SLdrContextInteractionAnimationData copy;
  DeepCopyTo(from, copy);
  return copy;
}
