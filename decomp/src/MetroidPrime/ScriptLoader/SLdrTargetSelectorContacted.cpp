// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorContacted.hpp"

SLdrTargetSelectorContacted::SLdrTargetSelectorContacted() {}

SLdrTargetSelectorContacted::~SLdrTargetSelectorContacted() {}

ETypedefInterfaceType SLdrTargetSelectorContacted::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x67539b1c); }

void SLdrTargetSelectorContacted::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorContacted::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorContacted > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorContacted >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorContacted::Load(SLdrTargetSelectorContacted& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrTargetSelectorContacted::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetSelectorContacted::DeepCopyTo(const SLdrTargetSelectorContacted& from, SLdrTargetSelectorContacted& to) {
}

SLdrTargetSelectorContacted SLdrTargetSelectorContacted::MakeCopy(const SLdrTargetSelectorContacted& from) {
  SLdrTargetSelectorContacted copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorContacted);
