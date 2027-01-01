// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionFacingTarget.hpp"

SLdrCreatureConditionFacingTarget::SLdrCreatureConditionFacingTarget()
: mMaxAngle(2e+01f)
, mPredictionTime(0.25f)
, mCreatureCondition_Direction(ELdrCreatureCondition_Direction(0))
, mMinElevation(-1.8e+02f)
, mMaxElevation(1.8e+02f)
, mUseMaxAngle(true)
, mPredictPlayer(false)
, mCheckElevation(false) {}

SLdrCreatureConditionFacingTarget::~SLdrCreatureConditionFacingTarget() {}

ETypedefInterfaceType SLdrCreatureConditionFacingTarget::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x31eef58a); }

void SLdrCreatureConditionFacingTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionFacingTarget::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionFacingTarget > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionFacingTarget >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionFacingTarget::Load(SLdrCreatureConditionFacingTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1446e6b2:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0xe17e2c82:
      to.mMaxAngle = in.ReadReal32();
      break;
    case 0xe61ae22f:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0x5d93075c:
      to.mCreatureCondition_Direction = LdrToEnum_CreatureCondition_Direction(in);
      break;
    case 0x1e9f488c:
      to.mMinElevation = in.ReadReal32();
      break;
    case 0x57e0cf12:
      to.mMaxElevation = in.ReadReal32();
      break;
    case 0x64c7b1db:
      to.mUseMaxAngle = in.ReadBool();
      break;
    case 0xf7634162:
      to.mPredictPlayer = in.ReadBool();
      break;
    case 0xf8b01fab:
      to.mCheckElevation = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionFacingTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1446e6b2:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionFacingTarget::DeepCopyTo(const SLdrCreatureConditionFacingTarget& from, SLdrCreatureConditionFacingTarget& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  to.mMaxAngle = from.mMaxAngle;
  to.mPredictionTime = from.mPredictionTime;
  to.mCreatureCondition_Direction = from.mCreatureCondition_Direction;
  to.mMinElevation = from.mMinElevation;
  to.mMaxElevation = from.mMaxElevation;
  to.mUseMaxAngle = from.mUseMaxAngle;
  to.mPredictPlayer = from.mPredictPlayer;
  to.mCheckElevation = from.mCheckElevation;
}

SLdrCreatureConditionFacingTarget SLdrCreatureConditionFacingTarget::MakeCopy(const SLdrCreatureConditionFacingTarget& from) {
  SLdrCreatureConditionFacingTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionFacingTarget);
