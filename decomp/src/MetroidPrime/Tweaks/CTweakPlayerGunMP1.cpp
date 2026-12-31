#include "MetroidPrime/Tweaks/CTweakPlayerGunMP1.hpp"

#include "MetroidPrime/ScriptLoader/SLdrTwk_PlayerGun_MP1Typedef.hpp"

static inline CDamageInfoMP1 ToDamageInfo(const SLdrTwk_TDamageInfo_MP1Typedef& from, bool charged,
                                          bool combo) {
  CDamageInfoMP1 info(CWeaponModeMP1(EWeaponType(from.mWeaponType), charged, combo), from.mDamage, from.mRadius,
                      from.mKnockback, CObjectId::Invalid(), 1.0f, CDataEnumValue::Invalid(), false);
  info.SetRadiusDamage(from.mRadiusDamage);
  return info;
}

// In the file, y is up.
static inline CVector3f ToPosition(const SLdrTwk_TVector3f_MP1Typedef& from) {
  return CVector3f(-from.mX, from.mZ, from.mY);
}

inline SWeaponInfoMP1::SWeaponInfoMP1()
: mCoolDown(0.0f) {}

CTweakPlayerGunMP1::CTweakPlayerGunMP1(const SLdrTwk_PlayerGun_MP1Typedef& from)
: mUpLookAngle(from.mUpLookAngle)
, mDownLookAngle(from.mDownLookAngle)
, mVerticalSpread(from.mVerticalSpread)
, mHorizontalSpread(from.mHorizontalSpread)
, mHighVerticalSpread(from.mHighVerticalSpread)
, mHighHorizontalSpread(from.mHighHorizontalSpread)
, mLowVerticalSpread(from.mLowVerticalSpread)
, mLowHorizontalSpread(from.mLowHorizontalSpread)
, mAimVerticalSpeed(from.mAimVerticalSpeed)
, mAimHorizontalSpeed(from.mAimHorizontalSpeed)
, mBombFuseTime(from.mBombFuseTime)
, mBombDropDelayTime(from.mBombDropDelayTime)
, mHoloHoldTime(from.mHoloHoldTime)
, mGunTransformTime(from.mGunTransformTime)
, mGunHolsterTime(from.mGunHolsterTime)
, mGunNotFiringTime(from.mGunNotFiringTime)
, mFixedVerticalAim(from.mFixedVerticalAim * (3.1415927f / 180.0f))
, mGunExtendDistance(from.mGunExtendDistance)
, mGunPosition(-from.mGunPositionX, from.mGunPositionY, from.mGunPositionZ)
, x5c_(ToPosition(from.x0_))
, mGrapplingArmPosition(ToPosition(from.mGrapplingArmPosition))
, mBomb(ToDamageInfo(from.mBomb, false, false))
, mPowerBomb(ToDamageInfo(from.mPowerBomb, false, false))
, xd4_(from.x194_)
, xe4_(from.x1a4_)
, mMissile(ToDamageInfo(from.mMissile, false, false))
, x424_(from.x220_) {
  mCombos.resize(5, CDamageInfoMP1());
  mRicochetData.resize(5, 0.1f);
  InitBeamData(from);
  mCombos[0] = ToDamageInfo(from.mCombos0, false, true);
  mCombos[1] = ToDamageInfo(from.mCombos1, false, true);
  mCombos[2] = ToDamageInfo(from.mCombos2, false, true);
  mCombos[3] = ToDamageInfo(from.mCombos3, false, true);
  mCombos[4] = ToDamageInfo(from.mCombos4, false, true);
  InitRicochetDamageFactor(from);
}

void CTweakPlayerGunMP1::InitBeamData(const SLdrTwk_PlayerGun_MP1Typedef& from) {
  SWeaponInfoMP1* beams[5] = {&mPowerBeam, &mIceBeam, &mWaveBeam, &mPlasmaBeam, &mPhazonBeam};
  const SLdrTwk_TBeamInfo_MP1Typedef* loaded[5] = {&from.mPowerBeam, &from.mIceBeam, &from.mWaveBeam, &from.mPlasmaBeam,
                                                   &from.mPhazonBeam};
  for (int i = 0; i < 5; ++i) {
    SWeaponInfoMP1& beam = *beams[i];
    beam.mCoolDown = loaded[i]->mCoolDown;
    beam.mNormal = ToDamageInfo(loaded[i]->mTwk_TWeaponDamage.mNormal, false, false);
    beam.mCharged = ToDamageInfo(loaded[i]->mTwk_TWeaponDamage.mCharged, true, false);
  }
}

void CTweakPlayerGunMP1::InitRicochetDamageFactor(const SLdrTwk_PlayerGun_MP1Typedef& from) {
  mRicochetData[0] = from.mRicochetPower;
  mRicochetData[1] = from.mRicochetIce;
  mRicochetData[2] = from.mRicochetWave;
  mRicochetData[3] = from.mRicochetPlasma;
  mRicochetData[4] = from.mRicochetMissile;
}

const SWeaponInfoMP1& CTweakPlayerGunMP1::GetBeamInfo(int beam) const {
  const SWeaponInfoMP1* beams[5] = {&mPowerBeam, &mIceBeam, &mWaveBeam, &mPlasmaBeam, &mPhazonBeam};
  if (beam < 0 || beam > 5) { // sic: 5 has no beam
    return mPowerBeam;
  }
  return *beams[beam];
}

float CTweakPlayerGunMP1::GetRichochetDamage(EWeaponType type) const {
  switch (type) {
  case kWT_Power:
    return mRicochetData[0];
  case kWT_Ice:
    return mRicochetData[1];
  case kWT_Wave:
    return mRicochetData[2];
  case kWT_Plasma:
    return mRicochetData[3];
  case kWT_Missile:
    return mRicochetData[4];
  case kWT_Phazon:
    return mRicochetData[5]; // sic: past the end, so the field after it
  default:
    return 1.0f;
  }
}
