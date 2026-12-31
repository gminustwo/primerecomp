// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrThermalHeatFaderMP1.hpp"

SLdrThermalHeatFaderMP1::SLdrThermalHeatFaderMP1()
: x8_(0.0f)
, xc_(1.0f) {}

SLdrThermalHeatFaderMP1::~SLdrThermalHeatFaderMP1() {}

void SLdrThermalHeatFaderMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrThermalHeatFaderMP1::Load(SLdrThermalHeatFaderMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2de1ebaa:
      to.x8_ = in.ReadReal32();
      break;
    case 0x512f0f4f:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrThermalHeatFaderMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrThermalHeatFaderMP1::DeepCopyTo(const SLdrThermalHeatFaderMP1& from, SLdrThermalHeatFaderMP1& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrThermalHeatFaderMP1 SLdrThermalHeatFaderMP1::MakeCopy(const SLdrThermalHeatFaderMP1& from) {
  SLdrThermalHeatFaderMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrThermalHeatFaderMP1);
