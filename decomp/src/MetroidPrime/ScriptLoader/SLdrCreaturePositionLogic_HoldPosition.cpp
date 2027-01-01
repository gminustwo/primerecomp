// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_HoldPosition.hpp"

SLdrCreaturePositionLogic_HoldPosition::SLdrCreaturePositionLogic_HoldPosition() {}

SLdrCreaturePositionLogic_HoldPosition::~SLdrCreaturePositionLogic_HoldPosition() {}

ETypedefInterfaceType SLdrCreaturePositionLogic_HoldPosition::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x4053b041); }

void SLdrCreaturePositionLogic_HoldPosition::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreaturePositionLogic_HoldPosition::Clone() const {
  rstl::ncrc_ptr< SLdrCreaturePositionLogic_HoldPosition > copy = rstl::make_ncrc_ptr< SLdrCreaturePositionLogic_HoldPosition >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreaturePositionLogic_HoldPosition::Load(SLdrCreaturePositionLogic_HoldPosition& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe0e714ca:
      SLdrCommonPositioningData::Load(to.mCommonPositioningData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePositionLogic_HoldPosition::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe0e714ca:
      size += SLdrCommonPositioningData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreaturePositionLogic_HoldPosition::DeepCopyTo(const SLdrCreaturePositionLogic_HoldPosition& from, SLdrCreaturePositionLogic_HoldPosition& to) {
  SLdrCommonPositioningData::DeepCopyTo(from.mCommonPositioningData, to.mCommonPositioningData);
}

SLdrCreaturePositionLogic_HoldPosition SLdrCreaturePositionLogic_HoldPosition::MakeCopy(const SLdrCreaturePositionLogic_HoldPosition& from) {
  SLdrCreaturePositionLogic_HoldPosition copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreaturePositionLogic_HoldPosition);
