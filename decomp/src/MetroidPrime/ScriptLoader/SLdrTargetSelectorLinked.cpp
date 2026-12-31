// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorLinked.hpp"

SLdrTargetSelectorLinked::SLdrTargetSelectorLinked()
: mMaxDistance(12.0f)
, mAllowMatchingTypes(false) {}

SLdrTargetSelectorLinked::~SLdrTargetSelectorLinked() {}

ETypedefInterfaceType SLdrTargetSelectorLinked::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x755342c6); }

void SLdrTargetSelectorLinked::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorLinked::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorLinked > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorLinked >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorLinked::Load(SLdrTargetSelectorLinked& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd5510f90:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0x1edd9d10:
      to.mAllowMatchingTypes = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorLinked::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetSelectorLinked::DeepCopyTo(const SLdrTargetSelectorLinked& from, SLdrTargetSelectorLinked& to) {
  to.mMaxDistance = from.mMaxDistance;
  to.mAllowMatchingTypes = from.mAllowMatchingTypes;
}

SLdrTargetSelectorLinked SLdrTargetSelectorLinked::MakeCopy(const SLdrTargetSelectorLinked& from) {
  SLdrTargetSelectorLinked copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorLinked);
