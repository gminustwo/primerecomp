// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimationData_LoopGrid.hpp"

SLdrContextInteractionAnimationData_LoopGrid::SLdrContextInteractionAnimationData_LoopGrid() {}

SLdrContextInteractionAnimationData_LoopGrid::~SLdrContextInteractionAnimationData_LoopGrid() {}

void SLdrContextInteractionAnimationData_LoopGrid::Load(SLdrContextInteractionAnimationData_LoopGrid& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x20f533df:
      SLdrContextInteractionAnimation::Load(to.x0_, in, context);
      break;
    case 0xb1ee4e9f:
      SLdrContextInteractionAnimation::Load(to.x18_, in, context);
      break;
    case 0xa718bc07:
      SLdrContextInteractionAnimation::Load(to.x30_, in, context);
      break;
    case 0xf76c40ea:
      SLdrContextInteractionAnimation::Load(to.x48_, in, context);
      break;
    case 0x4cce57f2:
      SLdrContextInteractionAnimation::Load(to.x60_, in, context);
      break;
    case 0x261f4c34:
      SLdrContextInteractionAnimation::Load(to.x78_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContextInteractionAnimationData_LoopGrid::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x20f533df:
      size += SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(in);
      break;
    case 0xb1ee4e9f:
      size += SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(in);
      break;
    case 0xa718bc07:
      size += SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(in);
      break;
    case 0xf76c40ea:
      size += SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(in);
      break;
    case 0x4cce57f2:
      size += SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(in);
      break;
    case 0x261f4c34:
      size += SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrContextInteractionAnimationData_LoopGrid::DeepCopyTo(const SLdrContextInteractionAnimationData_LoopGrid& from, SLdrContextInteractionAnimationData_LoopGrid& to) {
  SLdrContextInteractionAnimation::DeepCopyTo(from.x0_, to.x0_);
  SLdrContextInteractionAnimation::DeepCopyTo(from.x18_, to.x18_);
  SLdrContextInteractionAnimation::DeepCopyTo(from.x30_, to.x30_);
  SLdrContextInteractionAnimation::DeepCopyTo(from.x48_, to.x48_);
  SLdrContextInteractionAnimation::DeepCopyTo(from.x60_, to.x60_);
  SLdrContextInteractionAnimation::DeepCopyTo(from.x78_, to.x78_);
}

SLdrContextInteractionAnimationData_LoopGrid SLdrContextInteractionAnimationData_LoopGrid::MakeCopy(const SLdrContextInteractionAnimationData_LoopGrid& from) {
  SLdrContextInteractionAnimationData_LoopGrid copy;
  DeepCopyTo(from, copy);
  return copy;
}
