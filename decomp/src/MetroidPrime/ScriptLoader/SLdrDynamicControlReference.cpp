// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlReference.hpp"

SLdrDynamicControlReference::SLdrDynamicControlReference()
: mCommand(CDataEnumValue::Invalid()) {}

SLdrDynamicControlReference::~SLdrDynamicControlReference() {}

ETypedefInterfaceType SLdrDynamicControlReference::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x7d4c0d2a); }

void SLdrDynamicControlReference::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDynamicControlReference::Clone() const {
  rstl::ncrc_ptr< SLdrDynamicControlReference > copy = rstl::make_ncrc_ptr< SLdrDynamicControlReference >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDynamicControlReference::Load(SLdrDynamicControlReference& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x07c37d59:
      to.mCommand = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDynamicControlReference::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDynamicControlReference::DeepCopyTo(const SLdrDynamicControlReference& from, SLdrDynamicControlReference& to) {
  to.mCommand = from.mCommand;
}

SLdrDynamicControlReference SLdrDynamicControlReference::MakeCopy(const SLdrDynamicControlReference& from) {
  SLdrDynamicControlReference copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDynamicControlReference);
