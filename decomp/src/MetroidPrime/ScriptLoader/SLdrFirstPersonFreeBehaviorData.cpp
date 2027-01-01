// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFirstPersonFreeBehaviorData.hpp"

SLdrFirstPersonFreeBehaviorData::SLdrFirstPersonFreeBehaviorData()
: mForwardCommand(CDataEnumValue::Invalid())
, mSideCommand(CDataEnumValue::Invalid())
, mYawCommand(CDataEnumValue::Invalid())
, mPitchCommand(CDataEnumValue::Invalid())
, mUpModifierCommand(CDataEnumValue::Invalid())
, mFastCommand(CDataEnumValue::Invalid())
, mSpeed(15.0f)
, mFastSpeed(6e+01f)
, mYawSpeed(1.8e+02f)
, mPitchSpeed(1.8e+02f) {}

SLdrFirstPersonFreeBehaviorData::~SLdrFirstPersonFreeBehaviorData() {}

ETypedefInterfaceType SLdrFirstPersonFreeBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfc991ffc); }

void SLdrFirstPersonFreeBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFirstPersonFreeBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFirstPersonFreeBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFirstPersonFreeBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFirstPersonFreeBehaviorData::Load(SLdrFirstPersonFreeBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46cae223:
      to.mForwardCommand = CDataEnumValue(in);
      break;
    case 0xa6ee5465:
      to.mSideCommand = CDataEnumValue(in);
      break;
    case 0x1c41203d:
      to.mYawCommand = CDataEnumValue(in);
      break;
    case 0x5b97b5ed:
      to.mPitchCommand = CDataEnumValue(in);
      break;
    case 0x94a707a5:
      to.mUpModifierCommand = CDataEnumValue(in);
      break;
    case 0xae755859:
      to.mFastCommand = CDataEnumValue(in);
      break;
    case 0xf2a5323a:
      to.mSpeed = in.ReadReal32();
      break;
    case 0xe2524946:
      to.mFastSpeed = in.ReadReal32();
      break;
    case 0x8f38084e:
      to.mYawSpeed = in.ReadReal32();
      break;
    case 0x796c07f7:
      to.mPitchSpeed = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFirstPersonFreeBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFirstPersonFreeBehaviorData::DeepCopyTo(const SLdrFirstPersonFreeBehaviorData& from, SLdrFirstPersonFreeBehaviorData& to) {
  to.mForwardCommand = from.mForwardCommand;
  to.mSideCommand = from.mSideCommand;
  to.mYawCommand = from.mYawCommand;
  to.mPitchCommand = from.mPitchCommand;
  to.mUpModifierCommand = from.mUpModifierCommand;
  to.mFastCommand = from.mFastCommand;
  to.mSpeed = from.mSpeed;
  to.mFastSpeed = from.mFastSpeed;
  to.mYawSpeed = from.mYawSpeed;
  to.mPitchSpeed = from.mPitchSpeed;
}

SLdrFirstPersonFreeBehaviorData SLdrFirstPersonFreeBehaviorData::MakeCopy(const SLdrFirstPersonFreeBehaviorData& from) {
  SLdrFirstPersonFreeBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFirstPersonFreeBehaviorData);
