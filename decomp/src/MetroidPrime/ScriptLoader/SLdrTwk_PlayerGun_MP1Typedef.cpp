// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_PlayerGun_MP1Typedef.hpp"

SLdrTwk_PlayerGun_MP1Typedef::SLdrTwk_PlayerGun_MP1Typedef()
: x194_(CColor4f(1.0f, 1.0f, 1.0f, 0.49803922f))
, x1a4_(CObjectId::Invalid())
, mUpLookAngle(22.0f)
, mDownLookAngle(0.0f)
, mVerticalSpread(7.0f)
, mHorizontalSpread(7.0f)
, mHighVerticalSpread(7.0f)
, mHighHorizontalSpread(7.0f)
, mLowVerticalSpread(7.0f)
, mLowHorizontalSpread(7.0f)
, mAimVerticalSpeed(4.0f)
, mAimHorizontalSpeed(1e+01f)
, mBombFuseTime(1.0f)
, mBombDropDelayTime(3.0f)
, mHoloHoldTime(0.0625f)
, mGunTransformTime(0.25f)
, mGunHolsterTime(0.15f)
, mGunNotFiringTime(3e+01f)
, mFixedVerticalAim(4e+01f)
, mGunExtendDistance(0.3f)
, mGunPositionX(0.25f)
, mGunPositionZ(0.3f)
, mGunPositionY(-0.35f)
, mRicochetPower(0.1f)
, mRicochetIce(0.1f)
, mRicochetWave(0.1f)
, mRicochetPlasma(0.1f)
, mRicochetMissile(0.1f)
, x21c_(0.1f)
, x220_(1.5f) {}

SLdrTwk_PlayerGun_MP1Typedef::~SLdrTwk_PlayerGun_MP1Typedef() {}

void SLdrTwk_PlayerGun_MP1Typedef::Load(SLdrTwk_PlayerGun_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe56f5203:
      SLdrTwk_TVector3f_MP1Typedef::Load(to.x0_, in, context);
      break;
    case 0x2a829b51:
      SLdrTwk_TVector3f_MP1Typedef::Load(to.mGrapplingArmPosition, in, context);
      break;
    case 0x498703d5:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mBomb, in, context);
      break;
    case 0x1974e479:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mPowerBomb, in, context);
      break;
    case 0xec54f95e:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mMissile, in, context);
      break;
    case 0xf5df3f74:
      SLdrTwk_TBeamInfo_MP1Typedef::Load(to.mPowerBeam, in, context);
      break;
    case 0xf9ac35f7:
      SLdrTwk_TBeamInfo_MP1Typedef::Load(to.mIceBeam, in, context);
      break;
    case 0x3e3a8b04:
      SLdrTwk_TBeamInfo_MP1Typedef::Load(to.mWaveBeam, in, context);
      break;
    case 0xfb52377b:
      SLdrTwk_TBeamInfo_MP1Typedef::Load(to.mPlasmaBeam, in, context);
      break;
    case 0x01cf7668:
      SLdrTwk_TBeamInfo_MP1Typedef::Load(to.mPhazonBeam, in, context);
      break;
    case 0xff346682:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mCombos0, in, context);
      break;
    case 0x58d4b7b1:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mCombos1, in, context);
      break;
    case 0x24c2aae3:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mCombos2, in, context);
      break;
    case 0xe7384ad1:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mCombos3, in, context);
      break;
    case 0x65f869d2:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mCombos4, in, context);
      break;
    case 0x8bfec69e:
      to.x194_ = CColor4f(in);
      break;
    case 0x961cc644:
      to.x1a4_ = CObjectId(in);
      break;
    case 0x699050e3:
      to.mUpLookAngle = in.ReadReal32();
      break;
    case 0x9a46163e:
      to.mDownLookAngle = in.ReadReal32();
      break;
    case 0x86f69dd5:
      to.mVerticalSpread = in.ReadReal32();
      break;
    case 0xce8c1875:
      to.mHorizontalSpread = in.ReadReal32();
      break;
    case 0xd9d5b01d:
      to.mHighVerticalSpread = in.ReadReal32();
      break;
    case 0x8cc376a8:
      to.mHighHorizontalSpread = in.ReadReal32();
      break;
    case 0xe9a7b2fb:
      to.mLowVerticalSpread = in.ReadReal32();
      break;
    case 0x29631391:
      to.mLowHorizontalSpread = in.ReadReal32();
      break;
    case 0x929b4636:
      to.mAimVerticalSpeed = in.ReadReal32();
      break;
    case 0x88d63f80:
      to.mAimHorizontalSpeed = in.ReadReal32();
      break;
    case 0x7ab16df6:
      to.mBombFuseTime = in.ReadReal32();
      break;
    case 0x9ed00e4b:
      to.mBombDropDelayTime = in.ReadReal32();
      break;
    case 0xef870ae0:
      to.mHoloHoldTime = in.ReadReal32();
      break;
    case 0x5886a470:
      to.mGunTransformTime = in.ReadReal32();
      break;
    case 0x127f514b:
      to.mGunHolsterTime = in.ReadReal32();
      break;
    case 0xe45d9aaf:
      to.mGunNotFiringTime = in.ReadReal32();
      break;
    case 0x08aaed0c:
      to.mFixedVerticalAim = in.ReadReal32();
      break;
    case 0xa5a631db:
      to.mGunExtendDistance = in.ReadReal32();
      break;
    case 0xfd5b4653:
      to.mGunPositionX = in.ReadReal32();
      break;
    case 0x2825b8aa:
      to.mGunPositionZ = in.ReadReal32();
      break;
    case 0xfc12ada0:
      to.mGunPositionY = in.ReadReal32();
      break;
    case 0x80fde9a7:
      to.mRicochetPower = in.ReadReal32();
      break;
    case 0xed4202b5:
      to.mRicochetIce = in.ReadReal32();
      break;
    case 0xbfdf98a4:
      to.mRicochetWave = in.ReadReal32();
      break;
    case 0xc0a047aa:
      to.mRicochetPlasma = in.ReadReal32();
      break;
    case 0x902e189d:
      to.mRicochetMissile = in.ReadReal32();
      break;
    case 0xba5436aa:
      to.x21c_ = in.ReadReal32();
      break;
    case 0xbc941e4c:
      to.x220_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_PlayerGun_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe56f5203:
      size += SLdrTwk_TVector3f_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2a829b51:
      size += SLdrTwk_TVector3f_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x498703d5:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1974e479:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xec54f95e:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf5df3f74:
      size += SLdrTwk_TBeamInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf9ac35f7:
      size += SLdrTwk_TBeamInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3e3a8b04:
      size += SLdrTwk_TBeamInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfb52377b:
      size += SLdrTwk_TBeamInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x01cf7668:
      size += SLdrTwk_TBeamInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xff346682:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x58d4b7b1:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x24c2aae3:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe7384ad1:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x65f869d2:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_PlayerGun_MP1Typedef::DeepCopyTo(const SLdrTwk_PlayerGun_MP1Typedef& from, SLdrTwk_PlayerGun_MP1Typedef& to) {
  SLdrTwk_TVector3f_MP1Typedef::DeepCopyTo(from.x0_, to.x0_);
  SLdrTwk_TVector3f_MP1Typedef::DeepCopyTo(from.mGrapplingArmPosition, to.mGrapplingArmPosition);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mBomb, to.mBomb);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mPowerBomb, to.mPowerBomb);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mMissile, to.mMissile);
  SLdrTwk_TBeamInfo_MP1Typedef::DeepCopyTo(from.mPowerBeam, to.mPowerBeam);
  SLdrTwk_TBeamInfo_MP1Typedef::DeepCopyTo(from.mIceBeam, to.mIceBeam);
  SLdrTwk_TBeamInfo_MP1Typedef::DeepCopyTo(from.mWaveBeam, to.mWaveBeam);
  SLdrTwk_TBeamInfo_MP1Typedef::DeepCopyTo(from.mPlasmaBeam, to.mPlasmaBeam);
  SLdrTwk_TBeamInfo_MP1Typedef::DeepCopyTo(from.mPhazonBeam, to.mPhazonBeam);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mCombos0, to.mCombos0);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mCombos1, to.mCombos1);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mCombos2, to.mCombos2);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mCombos3, to.mCombos3);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mCombos4, to.mCombos4);
  to.x194_ = from.x194_;
  to.x1a4_ = from.x1a4_;
  to.mUpLookAngle = from.mUpLookAngle;
  to.mDownLookAngle = from.mDownLookAngle;
  to.mVerticalSpread = from.mVerticalSpread;
  to.mHorizontalSpread = from.mHorizontalSpread;
  to.mHighVerticalSpread = from.mHighVerticalSpread;
  to.mHighHorizontalSpread = from.mHighHorizontalSpread;
  to.mLowVerticalSpread = from.mLowVerticalSpread;
  to.mLowHorizontalSpread = from.mLowHorizontalSpread;
  to.mAimVerticalSpeed = from.mAimVerticalSpeed;
  to.mAimHorizontalSpeed = from.mAimHorizontalSpeed;
  to.mBombFuseTime = from.mBombFuseTime;
  to.mBombDropDelayTime = from.mBombDropDelayTime;
  to.mHoloHoldTime = from.mHoloHoldTime;
  to.mGunTransformTime = from.mGunTransformTime;
  to.mGunHolsterTime = from.mGunHolsterTime;
  to.mGunNotFiringTime = from.mGunNotFiringTime;
  to.mFixedVerticalAim = from.mFixedVerticalAim;
  to.mGunExtendDistance = from.mGunExtendDistance;
  to.mGunPositionX = from.mGunPositionX;
  to.mGunPositionZ = from.mGunPositionZ;
  to.mGunPositionY = from.mGunPositionY;
  to.mRicochetPower = from.mRicochetPower;
  to.mRicochetIce = from.mRicochetIce;
  to.mRicochetWave = from.mRicochetWave;
  to.mRicochetPlasma = from.mRicochetPlasma;
  to.mRicochetMissile = from.mRicochetMissile;
  to.x21c_ = from.x21c_;
  to.x220_ = from.x220_;
}

SLdrTwk_PlayerGun_MP1Typedef SLdrTwk_PlayerGun_MP1Typedef::MakeCopy(const SLdrTwk_PlayerGun_MP1Typedef& from) {
  SLdrTwk_PlayerGun_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
