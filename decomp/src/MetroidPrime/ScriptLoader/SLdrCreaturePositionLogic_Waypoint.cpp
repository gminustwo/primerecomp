// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_Waypoint.hpp"

SLdrCreaturePositionLogic_Waypoint::SLdrCreaturePositionLogic_Waypoint()
: mArrivalDistance(1.0f)
, mIgnoreHeight(false) {}

SLdrCreaturePositionLogic_Waypoint::~SLdrCreaturePositionLogic_Waypoint() {}

ETypedefInterfaceType SLdrCreaturePositionLogic_Waypoint::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xedaaa59f); }

void SLdrCreaturePositionLogic_Waypoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreaturePositionLogic_Waypoint::Clone() const {
  rstl::ncrc_ptr< SLdrCreaturePositionLogic_Waypoint > copy = rstl::make_ncrc_ptr< SLdrCreaturePositionLogic_Waypoint >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreaturePositionLogic_Waypoint::Load(SLdrCreaturePositionLogic_Waypoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd411e3a6:
      SLdrCommonPositioningData::Load(to.mCommonPositioningData, in, context);
      break;
    case 0x2628e219:
      to.mArrivalDistance = in.ReadReal32();
      break;
    case 0x525cfe41:
      to.mIgnoreHeight = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePositionLogic_Waypoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd411e3a6:
      size += SLdrCommonPositioningData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreaturePositionLogic_Waypoint::DeepCopyTo(const SLdrCreaturePositionLogic_Waypoint& from, SLdrCreaturePositionLogic_Waypoint& to) {
  SLdrCommonPositioningData::DeepCopyTo(from.mCommonPositioningData, to.mCommonPositioningData);
  to.mArrivalDistance = from.mArrivalDistance;
  to.mIgnoreHeight = from.mIgnoreHeight;
}

SLdrCreaturePositionLogic_Waypoint SLdrCreaturePositionLogic_Waypoint::MakeCopy(const SLdrCreaturePositionLogic_Waypoint& from) {
  SLdrCreaturePositionLogic_Waypoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreaturePositionLogic_Waypoint);
