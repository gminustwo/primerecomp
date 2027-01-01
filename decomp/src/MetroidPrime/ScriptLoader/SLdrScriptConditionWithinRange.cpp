// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionWithinRange.hpp"

SLdrScriptConditionWithinRange::SLdrScriptConditionWithinRange()
: mMinDistance(0.0f)
, mMaxDistance(1e+01f)
, mPredictionTime(0.25f)
, mIgnoreHeight(false)
, mPredictPosition(false) {}

SLdrScriptConditionWithinRange::~SLdrScriptConditionWithinRange() {}

ETypedefInterfaceType SLdrScriptConditionWithinRange::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x174fcbb6); }

void SLdrScriptConditionWithinRange::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptConditionWithinRange::Clone() const {
  rstl::ncrc_ptr< SLdrScriptConditionWithinRange > copy = rstl::make_ncrc_ptr< SLdrScriptConditionWithinRange >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptConditionWithinRange::Load(SLdrScriptConditionWithinRange& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x02f42754:
      to.mMinDistance = in.ReadReal32();
      break;
    case 0x7059ca2c:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0x1c83b383:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0x463c041e:
      to.mIgnoreHeight = in.ReadBool();
      break;
    case 0x870654b8:
      to.mPredictPosition = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptConditionWithinRange::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptConditionWithinRange::DeepCopyTo(const SLdrScriptConditionWithinRange& from, SLdrScriptConditionWithinRange& to) {
  to.mMinDistance = from.mMinDistance;
  to.mMaxDistance = from.mMaxDistance;
  to.mPredictionTime = from.mPredictionTime;
  to.mIgnoreHeight = from.mIgnoreHeight;
  to.mPredictPosition = from.mPredictPosition;
}

SLdrScriptConditionWithinRange SLdrScriptConditionWithinRange::MakeCopy(const SLdrScriptConditionWithinRange& from) {
  SLdrScriptConditionWithinRange copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptConditionWithinRange);
