// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLiquidInhabitant.hpp"

SLdrLiquidInhabitant::SLdrLiquidInhabitant()
: x8_(CDataEnumValue::Invalid()) {}

SLdrLiquidInhabitant::~SLdrLiquidInhabitant() {}

void SLdrLiquidInhabitant::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLiquidInhabitant::Load(SLdrLiquidInhabitant& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe831914c:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLiquidInhabitant::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLiquidInhabitant::DeepCopyTo(const SLdrLiquidInhabitant& from, SLdrLiquidInhabitant& to) {
  to.x8_ = from.x8_;
}

SLdrLiquidInhabitant SLdrLiquidInhabitant::MakeCopy(const SLdrLiquidInhabitant& from) {
  SLdrLiquidInhabitant copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLiquidInhabitant);
