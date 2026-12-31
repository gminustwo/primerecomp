// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorStateFlags.hpp"

SLdrTargetSelectorStateFlags::SLdrTargetSelectorStateFlags() {}

SLdrTargetSelectorStateFlags::~SLdrTargetSelectorStateFlags() {}

ETypedefInterfaceType SLdrTargetSelectorStateFlags::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0d5337c6); }

void SLdrTargetSelectorStateFlags::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorStateFlags::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorStateFlags > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorStateFlags >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorStateFlags::Load(SLdrTargetSelectorStateFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrTargetSelectorStateFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetSelectorStateFlags::DeepCopyTo(const SLdrTargetSelectorStateFlags& from, SLdrTargetSelectorStateFlags& to) {
}

SLdrTargetSelectorStateFlags SLdrTargetSelectorStateFlags::MakeCopy(const SLdrTargetSelectorStateFlags& from) {
  SLdrTargetSelectorStateFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorStateFlags);
