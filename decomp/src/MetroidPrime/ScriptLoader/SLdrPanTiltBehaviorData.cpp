// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPanTiltBehaviorData.hpp"

SLdrPanTiltBehaviorData::SLdrPanTiltBehaviorData()
: mPanCommand(CDataEnumValue::Invalid())
, mTiltCommand(CDataEnumValue::Invalid())
, mNegativePan(0.0f)
, mPositivePan(0.0f)
, mNegativeTilt(0.0f)
, mPositiveTilt(0.0f)
, mPanRecenterDelay(0.0f)
, mTiltRecenterDelay(0.0f)
, mRotateLookAt(false)
, mRecenterPan(false)
, mRecenterPanWhenMoving(false)
, mRecenterTilt(false)
, mRecenterTiltWhenMoving(false)
, mUseInput(false) {}

SLdrPanTiltBehaviorData::~SLdrPanTiltBehaviorData() {}

ETypedefInterfaceType SLdrPanTiltBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x86385ca6); }

void SLdrPanTiltBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPanTiltBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrPanTiltBehaviorData > copy = rstl::make_ncrc_ptr< SLdrPanTiltBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPanTiltBehaviorData::Load(SLdrPanTiltBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x320da9a6:
      SLdrConvergence::Load(to.mPanConvergence, in, context);
      break;
    case 0x5e148d89:
      SLdrConvergence::Load(to.mTiltConvergence, in, context);
      break;
    case 0xd1a7157c:
      to.mPanCommand = CDataEnumValue(in);
      break;
    case 0xadd59565:
      to.mTiltCommand = CDataEnumValue(in);
      break;
    case 0x303afd10:
      to.mNegativePan = in.ReadReal32();
      break;
    case 0x2f1fa87c:
      to.mPositivePan = in.ReadReal32();
      break;
    case 0xe2dde249:
      to.mNegativeTilt = in.ReadReal32();
      break;
    case 0xe384d88b:
      to.mPositiveTilt = in.ReadReal32();
      break;
    case 0x69cbe189:
      to.mPanRecenterDelay = in.ReadReal32();
      break;
    case 0x3f3419b5:
      to.mTiltRecenterDelay = in.ReadReal32();
      break;
    case 0x910bd80f:
      to.mRotateLookAt = in.ReadBool();
      break;
    case 0x9d5b46cd:
      to.mRecenterPan = in.ReadBool();
      break;
    case 0x91945c87:
      to.mRecenterPanWhenMoving = in.ReadBool();
      break;
    case 0xde1804f2:
      to.mRecenterTilt = in.ReadBool();
      break;
    case 0xf14c7af3:
      to.mRecenterTiltWhenMoving = in.ReadBool();
      break;
    case 0x39c04167:
      to.mUseInput = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPanTiltBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x320da9a6:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x5e148d89:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPanTiltBehaviorData::DeepCopyTo(const SLdrPanTiltBehaviorData& from, SLdrPanTiltBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mPanConvergence, to.mPanConvergence);
  SLdrConvergence::DeepCopyTo(from.mTiltConvergence, to.mTiltConvergence);
  to.mPanCommand = from.mPanCommand;
  to.mTiltCommand = from.mTiltCommand;
  to.mNegativePan = from.mNegativePan;
  to.mPositivePan = from.mPositivePan;
  to.mNegativeTilt = from.mNegativeTilt;
  to.mPositiveTilt = from.mPositiveTilt;
  to.mPanRecenterDelay = from.mPanRecenterDelay;
  to.mTiltRecenterDelay = from.mTiltRecenterDelay;
  to.mRotateLookAt = from.mRotateLookAt;
  to.mRecenterPan = from.mRecenterPan;
  to.mRecenterPanWhenMoving = from.mRecenterPanWhenMoving;
  to.mRecenterTilt = from.mRecenterTilt;
  to.mRecenterTiltWhenMoving = from.mRecenterTiltWhenMoving;
  to.mUseInput = from.mUseInput;
}

SLdrPanTiltBehaviorData SLdrPanTiltBehaviorData::MakeCopy(const SLdrPanTiltBehaviorData& from) {
  SLdrPanTiltBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPanTiltBehaviorData);
