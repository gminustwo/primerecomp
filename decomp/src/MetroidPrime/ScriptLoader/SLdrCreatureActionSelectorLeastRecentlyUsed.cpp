// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorLeastRecentlyUsed.hpp"

SLdrCreatureActionSelectorLeastRecentlyUsed::SLdrCreatureActionSelectorLeastRecentlyUsed()
: mCooldown(0.0f)
, mByPriority(true) {}

SLdrCreatureActionSelectorLeastRecentlyUsed::~SLdrCreatureActionSelectorLeastRecentlyUsed() {}

ETypedefInterfaceType SLdrCreatureActionSelectorLeastRecentlyUsed::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0b4564bb); }

void SLdrCreatureActionSelectorLeastRecentlyUsed::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureActionSelectorLeastRecentlyUsed::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureActionSelectorLeastRecentlyUsed > copy = rstl::make_ncrc_ptr< SLdrCreatureActionSelectorLeastRecentlyUsed >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureActionSelectorLeastRecentlyUsed::Load(SLdrCreatureActionSelectorLeastRecentlyUsed& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1031d308:
      to.mCooldown = in.ReadReal32();
      break;
    case 0x36e973b4:
      to.mByPriority = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionSelectorLeastRecentlyUsed::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureActionSelectorLeastRecentlyUsed::DeepCopyTo(const SLdrCreatureActionSelectorLeastRecentlyUsed& from, SLdrCreatureActionSelectorLeastRecentlyUsed& to) {
  to.mCooldown = from.mCooldown;
  to.mByPriority = from.mByPriority;
}

SLdrCreatureActionSelectorLeastRecentlyUsed SLdrCreatureActionSelectorLeastRecentlyUsed::MakeCopy(const SLdrCreatureActionSelectorLeastRecentlyUsed& from) {
  SLdrCreatureActionSelectorLeastRecentlyUsed copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureActionSelectorLeastRecentlyUsed);
