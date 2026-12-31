// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNegativeOne.hpp"

SLdrDynamicControlNegativeOne::SLdrDynamicControlNegativeOne() {}

SLdrDynamicControlNegativeOne::~SLdrDynamicControlNegativeOne() {}

ETypedefInterfaceType SLdrDynamicControlNegativeOne::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb112749b); }

void SLdrDynamicControlNegativeOne::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlNegativeOne::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlNegativeOne > copy = rstl::make_ncrc_ptr< SLdrDynamicControlNegativeOne >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlNegativeOne::Load(SLdrDynamicControlNegativeOne& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDynamicControlNegativeOne::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicControlNegativeOne::DeepCopyTo(const SLdrDynamicControlNegativeOne& from, SLdrDynamicControlNegativeOne& to) {
}

SLdrDynamicControlNegativeOne SLdrDynamicControlNegativeOne::MakeCopy(const SLdrDynamicControlNegativeOne& from) {
  SLdrDynamicControlNegativeOne copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlNegativeOne);
