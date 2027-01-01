#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/reserved_vector.hpp"

struct SLdrTwk_PlayerGun_MP1Typedef;

struct SWeaponInfoMP1 { // the GameCube game's SWeaponInfo
  float mCoolDown;
  CDamageInfoMP1 mNormal;
  CDamageInfoMP1 mCharged;

  inline SWeaponInfoMP1();
};
CHECK_SIZEOF(SWeaponInfoMP1, 0x64);

class CTweakPlayerGunMP1 : public ITweakObjectMP1, public TOneStatic< CTweakPlayerGunMP1 > {
public:
  CTweakPlayerGunMP1(const SLdrTwk_PlayerGun_MP1Typedef& from);

  inline float GetUpLookAngle() const { return mUpLookAngle; }
  inline float Get_x424() const { return x424_; }
  inline float GetDownLookAngle() const { return mDownLookAngle; }
  inline float GetVerticalSpread() const { return mVerticalSpread; }
  inline float GetHorizontalSpread() const { return mHorizontalSpread; }
  inline float GetHighVerticalSpread() const { return mHighVerticalSpread; }
  inline float GetHighHorizontalSpread() const { return mHighHorizontalSpread; }
  inline float GetLowVerticalSpread() const { return mLowVerticalSpread; }
  inline float GetLowHorizontalSpread() const { return mLowHorizontalSpread; }
  inline float GetAimVerticalSpeed() const { return mAimVerticalSpeed; }
  inline float GetAimHorizontalSpeed() const { return mAimHorizontalSpeed; }
  inline float GetBombFuseTime() const { return mBombFuseTime; }
  inline float GetBombDropDelayTime() const { return mBombDropDelayTime; }
  inline float GetHoloHoldTime() const { return mHoloHoldTime; }
  inline float GetGunTransformTime() const { return mGunTransformTime; }
  inline float GetGunHolsterTime() const { return mGunHolsterTime; }
  inline float GetGunNotFiringTime() const { return mGunNotFiringTime; }
  inline float GetFixedVerticalAim() const { return mFixedVerticalAim; }
  inline float GetGunExtendDistance() const { return mGunExtendDistance; }
  inline const CVector3f& GetGunPosition() const { return mGunPosition; }
  inline const CVector3f& GetGrapplingArmPosition() const { return mGrapplingArmPosition; }
  inline const CDamageInfoMP1& GetBombInfo() const { return mBomb; }
  inline const CDamageInfoMP1& GetPowerBombInfo() const { return mPowerBomb; }
  inline const CColor4f& GetPowerBombColor() const { return xd4_; }
  inline const CObjectId& GetXe4() const { return xe4_; }
  inline const CDamageInfoMP1& GetMissleDamage() const { return mMissile; }
  inline const CDamageInfoMP1& GetComboDamage(int beam) const { return mCombos[beam]; }

  const SWeaponInfoMP1& GetBeamInfo(int beam) const;
  float GetRichochetDamage(EWeaponType type) const;

private:
  void InitBeamData(const SLdrTwk_PlayerGun_MP1Typedef& from);
  void InitRicochetDamageFactor(const SLdrTwk_PlayerGun_MP1Typedef& from);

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
  CVector3f mGunPosition;
  CVector3f x5c_;
  CVector3f mGrapplingArmPosition;
  CDamageInfoMP1 mBomb;
  CDamageInfoMP1 mPowerBomb;
  CColor4f xd4_;  // this and the next: the power bomb's
  CObjectId xe4_;
  SWeaponInfoMP1 mPowerBeam;
  SWeaponInfoMP1 mIceBeam;
  SWeaponInfoMP1 mWaveBeam;
  SWeaponInfoMP1 mPlasmaBeam;
  SWeaponInfoMP1 mPhazonBeam;
  CDamageInfoMP1 mMissile;
  rstl::reserved_vector< CDamageInfoMP1, 5 > mCombos;
  rstl::reserved_vector< float, 5 > mRicochetData;
  float x424_;

  friend struct STweakPlayerGunLayout;
};

struct STweakPlayerGunLayout {
  CHECK_OFFSETOF(CTweakPlayerGunMP1, mGunPosition, 0x50);
  CHECK_OFFSETOF(CTweakPlayerGunMP1, mBomb, 0x74);
  CHECK_OFFSETOF(CTweakPlayerGunMP1, xd4_, 0xd4);
  CHECK_OFFSETOF(CTweakPlayerGunMP1, mPowerBeam, 0xf4);
  CHECK_OFFSETOF(CTweakPlayerGunMP1, mMissile, 0x2e8);
  CHECK_OFFSETOF(CTweakPlayerGunMP1, mCombos, 0x318);
  CHECK_OFFSETOF(CTweakPlayerGunMP1, mRicochetData, 0x40c);
};
CHECK_SIZEOF(CTweakPlayerGunMP1, 0x428);

extern CTweakPlayerGunMP1* gpTweakPlayerGun;
