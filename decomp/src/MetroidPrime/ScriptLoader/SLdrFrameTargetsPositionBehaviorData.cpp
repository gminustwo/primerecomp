// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFrameTargetsPositionBehaviorData.hpp"

SLdrFrameTargetsPositionBehaviorData::SLdrFrameTargetsPositionBehaviorData()
: mHorizontal(false)
, mVertical(false) {}

SLdrFrameTargetsPositionBehaviorData::~SLdrFrameTargetsPositionBehaviorData() {}

ETypedefInterfaceType SLdrFrameTargetsPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf380d4a8); }

void SLdrFrameTargetsPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFrameTargetsPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFrameTargetsPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFrameTargetsPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFrameTargetsPositionBehaviorData::Load(SLdrFrameTargetsPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe695f0e1:
      SLdrFrameTargetsData::Load(to.mFrameTargetsData, in, context);
      break;
    case 0x05d91b7a:
      to.mHorizontal = in.ReadBool();
      break;
    case 0xc4db6454:
      to.mVertical = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFrameTargetsPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe695f0e1:
      size += SLdrFrameTargetsData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFrameTargetsPositionBehaviorData::DeepCopyTo(const SLdrFrameTargetsPositionBehaviorData& from, SLdrFrameTargetsPositionBehaviorData& to) {
  SLdrFrameTargetsData::DeepCopyTo(from.mFrameTargetsData, to.mFrameTargetsData);
  to.mHorizontal = from.mHorizontal;
  to.mVertical = from.mVertical;
}

SLdrFrameTargetsPositionBehaviorData SLdrFrameTargetsPositionBehaviorData::MakeCopy(const SLdrFrameTargetsPositionBehaviorData& from) {
  SLdrFrameTargetsPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFrameTargetsPositionBehaviorData);
