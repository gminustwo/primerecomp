// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_WaypointScripting.hpp"

SLdrCreaturePositionLogic_WaypointScripting::SLdrCreaturePositionLogic_WaypointScripting()
: x8_(CDataEnumValue::Invalid()) {}

SLdrCreaturePositionLogic_WaypointScripting::~SLdrCreaturePositionLogic_WaypointScripting() {}

void SLdrCreaturePositionLogic_WaypointScripting::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreaturePositionLogic_WaypointScripting::Load(SLdrCreaturePositionLogic_WaypointScripting& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0316844c:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePositionLogic_WaypointScripting::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreaturePositionLogic_WaypointScripting::DeepCopyTo(const SLdrCreaturePositionLogic_WaypointScripting& from, SLdrCreaturePositionLogic_WaypointScripting& to) {
  to.x8_ = from.x8_;
}

SLdrCreaturePositionLogic_WaypointScripting SLdrCreaturePositionLogic_WaypointScripting::MakeCopy(const SLdrCreaturePositionLogic_WaypointScripting& from) {
  SLdrCreaturePositionLogic_WaypointScripting copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreaturePositionLogic_WaypointScripting);
