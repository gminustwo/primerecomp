// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionWithinRange.hpp"

SLdrCreatureConditionWithinRange::SLdrCreatureConditionWithinRange()
: mMinRange(1.0f)
, mMaxRange(2.0f)
, mPredictionTime(0.25f)
, mPredictPlayer(false)
, mIgnoreHeight(true) {}

SLdrCreatureConditionWithinRange::~SLdrCreatureConditionWithinRange() {}

ETypedefInterfaceType SLdrCreatureConditionWithinRange::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x73745802); }

void SLdrCreatureConditionWithinRange::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionWithinRange::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionWithinRange > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionWithinRange >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionWithinRange::Load(SLdrCreatureConditionWithinRange& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0be75ccb:
      to.mMinRange = in.ReadReal32();
      break;
    case 0x076da89c:
      to.mMaxRange = in.ReadReal32();
      break;
    case 0x80cc50cf:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0x1406230f:
      to.mPredictPlayer = in.ReadBool();
      break;
    case 0x3194216c:
      to.mIgnoreHeight = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionWithinRange::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionWithinRange::DeepCopyTo(const SLdrCreatureConditionWithinRange& from, SLdrCreatureConditionWithinRange& to) {
  to.mMinRange = from.mMinRange;
  to.mMaxRange = from.mMaxRange;
  to.mPredictionTime = from.mPredictionTime;
  to.mPredictPlayer = from.mPredictPlayer;
  to.mIgnoreHeight = from.mIgnoreHeight;
}

SLdrCreatureConditionWithinRange SLdrCreatureConditionWithinRange::MakeCopy(const SLdrCreatureConditionWithinRange& from) {
  SLdrCreatureConditionWithinRange copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionWithinRange);
