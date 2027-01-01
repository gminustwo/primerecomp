// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderGroup.hpp"

SLdrRenderGroup::SLdrRenderGroup()
: mRenderGroupType(ELdrRenderGroupType(0)) {}

SLdrRenderGroup::~SLdrRenderGroup() {}

void SLdrRenderGroup::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRenderGroup::Load(SLdrRenderGroup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xca976dc7:
      to.mRenderGroupType = LdrToEnum_RenderGroupType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderGroup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderGroup::DeepCopyTo(const SLdrRenderGroup& from, SLdrRenderGroup& to) {
  to.mRenderGroupType = from.mRenderGroupType;
}

SLdrRenderGroup SLdrRenderGroup::MakeCopy(const SLdrRenderGroup& from) {
  SLdrRenderGroup copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRenderGroup);
