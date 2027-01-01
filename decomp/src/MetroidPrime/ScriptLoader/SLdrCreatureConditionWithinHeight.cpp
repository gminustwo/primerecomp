// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionWithinHeight.hpp"

SLdrCreatureConditionWithinHeight::SLdrCreatureConditionWithinHeight()
: mMinAbove(0.0f)
, mMaxAbove(1.0f)
, mMinBelow(0.0f)
, mMaxBelow(1.0f)
, mCheckAbove(true)
, mCheckBelow(true) {}

SLdrCreatureConditionWithinHeight::~SLdrCreatureConditionWithinHeight() {}

ETypedefInterfaceType SLdrCreatureConditionWithinHeight::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf7107974); }

void SLdrCreatureConditionWithinHeight::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionWithinHeight::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionWithinHeight > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionWithinHeight >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionWithinHeight::Load(SLdrCreatureConditionWithinHeight& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x85ebe098:
      to.mMinAbove = in.ReadReal32();
      break;
    case 0xe292d16f:
      to.mMaxAbove = in.ReadReal32();
      break;
    case 0x5c6c682e:
      to.mMinBelow = in.ReadReal32();
      break;
    case 0x2c89d195:
      to.mMaxBelow = in.ReadReal32();
      break;
    case 0xb5d85182:
      to.mCheckAbove = in.ReadBool();
      break;
    case 0x8ce1c504:
      to.mCheckBelow = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionWithinHeight::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionWithinHeight::DeepCopyTo(const SLdrCreatureConditionWithinHeight& from, SLdrCreatureConditionWithinHeight& to) {
  to.mMinAbove = from.mMinAbove;
  to.mMaxAbove = from.mMaxAbove;
  to.mMinBelow = from.mMinBelow;
  to.mMaxBelow = from.mMaxBelow;
  to.mCheckAbove = from.mCheckAbove;
  to.mCheckBelow = from.mCheckBelow;
}

SLdrCreatureConditionWithinHeight SLdrCreatureConditionWithinHeight::MakeCopy(const SLdrCreatureConditionWithinHeight& from) {
  SLdrCreatureConditionWithinHeight copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionWithinHeight);
