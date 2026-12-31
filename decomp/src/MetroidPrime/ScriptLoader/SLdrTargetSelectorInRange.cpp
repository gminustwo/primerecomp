// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorInRange.hpp"

SLdrTargetSelectorInRange::SLdrTargetSelectorInRange()
: mDistance(0.0f)
, mExtraDistanceForTarget(0.0f) {}

SLdrTargetSelectorInRange::~SLdrTargetSelectorInRange() {}

ETypedefInterfaceType SLdrTargetSelectorInRange::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x02d8474c); }

void SLdrTargetSelectorInRange::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetSelectorInRange::Clone() const {
  rstl::ncrc_ptr< SLdrTargetSelectorInRange > copy = rstl::make_ncrc_ptr< SLdrTargetSelectorInRange >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetSelectorInRange::Load(SLdrTargetSelectorInRange& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5286bcc1:
      to.mDistance = in.ReadReal32();
      break;
    case 0x1d11ae5d:
      to.mExtraDistanceForTarget = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetSelectorInRange::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetSelectorInRange::DeepCopyTo(const SLdrTargetSelectorInRange& from, SLdrTargetSelectorInRange& to) {
  to.mDistance = from.mDistance;
  to.mExtraDistanceForTarget = from.mExtraDistanceForTarget;
}

SLdrTargetSelectorInRange SLdrTargetSelectorInRange::MakeCopy(const SLdrTargetSelectorInRange& from) {
  SLdrTargetSelectorInRange copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetSelectorInRange);
