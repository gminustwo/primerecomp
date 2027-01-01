// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTimestamp_PickRandomPercent.hpp"

SLdrScriptedMotionTimestamp_PickRandomPercent::SLdrScriptedMotionTimestamp_PickRandomPercent()
: mMinFraction(0.0f)
, mMaxFraction(1.0f) {}

SLdrScriptedMotionTimestamp_PickRandomPercent::~SLdrScriptedMotionTimestamp_PickRandomPercent() {}

ETypedefInterfaceType SLdrScriptedMotionTimestamp_PickRandomPercent::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc826eb23); }

void SLdrScriptedMotionTimestamp_PickRandomPercent::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptedMotionTimestamp_PickRandomPercent::Clone() const {
  rstl::ncrc_ptr< SLdrScriptedMotionTimestamp_PickRandomPercent > copy = rstl::make_ncrc_ptr< SLdrScriptedMotionTimestamp_PickRandomPercent >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptedMotionTimestamp_PickRandomPercent::Load(SLdrScriptedMotionTimestamp_PickRandomPercent& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb0a796bc:
      to.mMinFraction = in.ReadReal32();
      break;
    case 0x985b988d:
      to.mMaxFraction = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedMotionTimestamp_PickRandomPercent::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedMotionTimestamp_PickRandomPercent::DeepCopyTo(const SLdrScriptedMotionTimestamp_PickRandomPercent& from, SLdrScriptedMotionTimestamp_PickRandomPercent& to) {
  to.mMinFraction = from.mMinFraction;
  to.mMaxFraction = from.mMaxFraction;
}

SLdrScriptedMotionTimestamp_PickRandomPercent SLdrScriptedMotionTimestamp_PickRandomPercent::MakeCopy(const SLdrScriptedMotionTimestamp_PickRandomPercent& from) {
  SLdrScriptedMotionTimestamp_PickRandomPercent copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptedMotionTimestamp_PickRandomPercent);
