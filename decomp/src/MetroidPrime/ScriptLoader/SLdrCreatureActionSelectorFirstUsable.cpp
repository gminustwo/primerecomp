// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorFirstUsable.hpp"

SLdrCreatureActionSelectorFirstUsable::SLdrCreatureActionSelectorFirstUsable()
: mCooldown(0.0f) {}

SLdrCreatureActionSelectorFirstUsable::~SLdrCreatureActionSelectorFirstUsable() {}

ETypedefInterfaceType SLdrCreatureActionSelectorFirstUsable::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfe6c35fc); }

void SLdrCreatureActionSelectorFirstUsable::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionSelectorFirstUsable::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionSelectorFirstUsable > copy = rstl::make_ncrc_ptr< SLdrCreatureActionSelectorFirstUsable >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionSelectorFirstUsable::Load(SLdrCreatureActionSelectorFirstUsable& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf622fa33:
      to.mCooldown = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionSelectorFirstUsable::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureActionSelectorFirstUsable::DeepCopyTo(const SLdrCreatureActionSelectorFirstUsable& from, SLdrCreatureActionSelectorFirstUsable& to) {
  to.mCooldown = from.mCooldown;
}

SLdrCreatureActionSelectorFirstUsable SLdrCreatureActionSelectorFirstUsable::MakeCopy(const SLdrCreatureActionSelectorFirstUsable& from) {
  SLdrCreatureActionSelectorFirstUsable copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionSelectorFirstUsable);
