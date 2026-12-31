#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_TBeamInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_TDamageInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_TVector3f_MP1Typedef.hpp"

struct SLdrTwk_PlayerGun_MP1Typedef final {
  SLdrTwk_TVector3f_MP1Typedef x0_;
  SLdrTwk_TVector3f_MP1Typedef mGrapplingArmPosition;
  SLdrTwk_TDamageInfo_MP1Typedef mBomb;
  SLdrTwk_TDamageInfo_MP1Typedef mPowerBomb;
  SLdrTwk_TDamageInfo_MP1Typedef mMissile;
  SLdrTwk_TBeamInfo_MP1Typedef mPowerBeam;
  SLdrTwk_TBeamInfo_MP1Typedef mIceBeam;
  SLdrTwk_TBeamInfo_MP1Typedef mWaveBeam;
  SLdrTwk_TBeamInfo_MP1Typedef mPlasmaBeam;
  SLdrTwk_TBeamInfo_MP1Typedef mPhazonBeam;
  SLdrTwk_TDamageInfo_MP1Typedef mCombos0;
  SLdrTwk_TDamageInfo_MP1Typedef mCombos1;
  SLdrTwk_TDamageInfo_MP1Typedef mCombos2;
  SLdrTwk_TDamageInfo_MP1Typedef mCombos3;
  SLdrTwk_TDamageInfo_MP1Typedef mCombos4;
  CColor4f x194_;
  CObjectId x1a4_;
  float mUpLookAngle;
  float mDownLookAngle;
  float mVerticalSpread;
  float mHorizontalSpread;
  float mHighVerticalSpread;
  float mHighHorizontalSpread;
  float mLowVerticalSpread;
  float mLowHorizontalSpread;
  float mAimVerticalSpeed;
  float mAimHorizontalSpeed;
  float mBombFuseTime;
  float mBombDropDelayTime;
  float mHoloHoldTime;
  float mGunTransformTime;
  float mGunHolsterTime;
  float mGunNotFiringTime;
  float mFixedVerticalAim;
  float mGunExtendDistance;
  float mGunPositionX;
  float mGunPositionZ;
  float mGunPositionY;
  float mRicochetPower;
  float mRicochetIce;
  float mRicochetWave;
  float mRicochetPlasma;
  float mRicochetMissile;
  float x21c_;
  float x220_;

  SLdrTwk_PlayerGun_MP1Typedef();
  SLdrTwk_PlayerGun_MP1Typedef(SLdrTwk_PlayerGun_MP1Typedef&& other) = default;
  ~SLdrTwk_PlayerGun_MP1Typedef();
  SLdrTwk_PlayerGun_MP1Typedef& operator=(SLdrTwk_PlayerGun_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_PlayerGun_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_PlayerGun_MP1Typedef& from, SLdrTwk_PlayerGun_MP1Typedef& to);
  static SLdrTwk_PlayerGun_MP1Typedef MakeCopy(const SLdrTwk_PlayerGun_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_PlayerGun_MP1Typedef, 0x224);
