// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionWithinRangeOfPlayer.hpp"

SLdrCreatureConditionWithinRangeOfPlayer::SLdrCreatureConditionWithinRangeOfPlayer()
: mMinRange(1.0f)
, mMaxRange(2.0f)
, mPredictionTime(0.25f)
, mPredictPlayer(false)
, mIgnoreHeight(true) {}

SLdrCreatureConditionWithinRangeOfPlayer::~SLdrCreatureConditionWithinRangeOfPlayer() {}

ETypedefInterfaceType SLdrCreatureConditionWithinRangeOfPlayer::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9f17d292); }

void SLdrCreatureConditionWithinRangeOfPlayer::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionWithinRangeOfPlayer::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionWithinRangeOfPlayer > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionWithinRangeOfPlayer >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionWithinRangeOfPlayer::Load(SLdrCreatureConditionWithinRangeOfPlayer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeae25f07:
      to.mMinRange = in.ReadReal32();
      break;
    case 0x054fd886:
      to.mMaxRange = in.ReadReal32();
      break;
    case 0x6a1b9bef:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0x86951ecb:
      to.mPredictPlayer = in.ReadBool();
      break;
    case 0x4ac212c6:
      to.mIgnoreHeight = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionWithinRangeOfPlayer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureConditionWithinRangeOfPlayer::DeepCopyTo(const SLdrCreatureConditionWithinRangeOfPlayer& from, SLdrCreatureConditionWithinRangeOfPlayer& to) {
  to.mMinRange = from.mMinRange;
  to.mMaxRange = from.mMaxRange;
  to.mPredictionTime = from.mPredictionTime;
  to.mPredictPlayer = from.mPredictPlayer;
  to.mIgnoreHeight = from.mIgnoreHeight;
}

SLdrCreatureConditionWithinRangeOfPlayer SLdrCreatureConditionWithinRangeOfPlayer::MakeCopy(const SLdrCreatureConditionWithinRangeOfPlayer& from) {
  SLdrCreatureConditionWithinRangeOfPlayer copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionWithinRangeOfPlayer);
