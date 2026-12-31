// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionReference.hpp"

SLdrCreatureActionReference::SLdrCreatureActionReference()
: mAction(CDataEnumValue::Invalid()) {}

SLdrCreatureActionReference::~SLdrCreatureActionReference() {}

ETypedefInterfaceType SLdrCreatureActionReference::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe720399c); }

void SLdrCreatureActionReference::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionReference::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionReference > copy = rstl::make_ncrc_ptr< SLdrCreatureActionReference >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionReference::Load(SLdrCreatureActionReference& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd1bb20c3:
      to.mAction = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionReference::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureActionReference::DeepCopyTo(const SLdrCreatureActionReference& from, SLdrCreatureActionReference& to) {
  to.mAction = from.mAction;
}

SLdrCreatureActionReference SLdrCreatureActionReference::MakeCopy(const SLdrCreatureActionReference& from) {
  SLdrCreatureActionReference copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionReference);
