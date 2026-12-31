// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptConditionFacingOther.hpp"

SLdrScriptConditionFacingOther::SLdrScriptConditionFacingOther()
: mFacingOtherDirection(ELdrFacingOtherDirection(0))
, mAngle(2e+01f)
, mMinPitch(-1.8e+02f)
, mMaxPitch(1.8e+02f)
, mPredictionTime(0.25f)
, mUseSingleAngle(true)
, mCheckPitch(false)
, mPredictPosition(false) {}

SLdrScriptConditionFacingOther::~SLdrScriptConditionFacingOther() {}

ETypedefInterfaceType SLdrScriptConditionFacingOther::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xba3dc77c); }

void SLdrScriptConditionFacingOther::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrScriptConditionFacingOther::Clone() const {
  rstl::ncrc_ptr< SLdrScriptConditionFacingOther > copy = rstl::make_ncrc_ptr< SLdrScriptConditionFacingOther >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrScriptConditionFacingOther::Load(SLdrScriptConditionFacingOther& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc11ca47d:
      SLdrMinMaxDouble::Load(to.mMinMaxDouble, in, context);
      break;
    case 0x3f82b94e:
      to.mFacingOtherDirection = LdrToEnum_FacingOtherDirection(in);
      break;
    case 0x25c3cc7d:
      to.mAngle = in.ReadReal32();
      break;
    case 0x9b35af70:
      to.mMinPitch = in.ReadReal32();
      break;
    case 0x09b382e1:
      to.mMaxPitch = in.ReadReal32();
      break;
    case 0x7ca2dfd2:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0x9175890a:
      to.mUseSingleAngle = in.ReadBool();
      break;
    case 0x5aef174e:
      to.mCheckPitch = in.ReadBool();
      break;
    case 0xe990a29c:
      to.mPredictPosition = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptConditionFacingOther::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc11ca47d:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrScriptConditionFacingOther::DeepCopyTo(const SLdrScriptConditionFacingOther& from, SLdrScriptConditionFacingOther& to) {
  SLdrMinMaxDouble::DeepCopyTo(from.mMinMaxDouble, to.mMinMaxDouble);
  to.mFacingOtherDirection = from.mFacingOtherDirection;
  to.mAngle = from.mAngle;
  to.mMinPitch = from.mMinPitch;
  to.mMaxPitch = from.mMaxPitch;
  to.mPredictionTime = from.mPredictionTime;
  to.mUseSingleAngle = from.mUseSingleAngle;
  to.mCheckPitch = from.mCheckPitch;
  to.mPredictPosition = from.mPredictPosition;
}

SLdrScriptConditionFacingOther SLdrScriptConditionFacingOther::MakeCopy(const SLdrScriptConditionFacingOther& from) {
  SLdrScriptConditionFacingOther copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrScriptConditionFacingOther);
