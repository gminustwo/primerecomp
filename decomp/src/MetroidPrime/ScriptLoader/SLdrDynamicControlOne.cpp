// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlOne.hpp"

SLdrDynamicControlOne::SLdrDynamicControlOne() {}

SLdrDynamicControlOne::~SLdrDynamicControlOne() {}

ETypedefInterfaceType SLdrDynamicControlOne::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x26e891cb); }

void SLdrDynamicControlOne::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlOne::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlOne > copy = rstl::make_ncrc_ptr< SLdrDynamicControlOne >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlOne::Load(SLdrDynamicControlOne& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDynamicControlOne::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicControlOne::DeepCopyTo(const SLdrDynamicControlOne& from, SLdrDynamicControlOne& to) {
}

SLdrDynamicControlOne SLdrDynamicControlOne::MakeCopy(const SLdrDynamicControlOne& from) {
  SLdrDynamicControlOne copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlOne);
