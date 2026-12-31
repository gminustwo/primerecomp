// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlZero.hpp"

SLdrDynamicControlZero::SLdrDynamicControlZero() {}

SLdrDynamicControlZero::~SLdrDynamicControlZero() {}

ETypedefInterfaceType SLdrDynamicControlZero::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb54e6375); }

void SLdrDynamicControlZero::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlZero::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlZero > copy = rstl::make_ncrc_ptr< SLdrDynamicControlZero >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlZero::Load(SLdrDynamicControlZero& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDynamicControlZero::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicControlZero::DeepCopyTo(const SLdrDynamicControlZero& from, SLdrDynamicControlZero& to) {
}

SLdrDynamicControlZero SLdrDynamicControlZero::MakeCopy(const SLdrDynamicControlZero& from) {
  SLdrDynamicControlZero copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlZero);
