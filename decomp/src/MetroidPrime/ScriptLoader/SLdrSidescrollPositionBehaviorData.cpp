// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSidescrollPositionBehaviorData.hpp"

SLdrSidescrollPositionBehaviorData::SLdrSidescrollPositionBehaviorData() {}

SLdrSidescrollPositionBehaviorData::~SLdrSidescrollPositionBehaviorData() {}

ETypedefInterfaceType SLdrSidescrollPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x775ea30a); }

void SLdrSidescrollPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSidescrollPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrSidescrollPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrSidescrollPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSidescrollPositionBehaviorData::Load(SLdrSidescrollPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc728e92f:
      to.mHorizontalBehavior = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x53883eaa:
      to.mVerticalBehavior = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSidescrollPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc728e92f:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x53883eaa:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSidescrollPositionBehaviorData::DeepCopyTo(const SLdrSidescrollPositionBehaviorData& from, SLdrSidescrollPositionBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mHorizontalBehavior, to.mHorizontalBehavior);
  NScriptLoader::DeepCopy(from.mVerticalBehavior, to.mVerticalBehavior);
}

SLdrSidescrollPositionBehaviorData SLdrSidescrollPositionBehaviorData::MakeCopy(const SLdrSidescrollPositionBehaviorData& from) {
  SLdrSidescrollPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSidescrollPositionBehaviorData);
