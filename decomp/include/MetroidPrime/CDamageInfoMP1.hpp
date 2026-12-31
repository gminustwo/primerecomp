#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "types.h"

class CDamageVulnerabilityMP1;
class CInputStream;

class CDamageInfoMP1 {
public:
  inline CDamageInfoMP1()
  : mDamage(0.0f)
  , mRadiusDamage(0.0f)
  , mRadius(0.0f)
  , mKnockback(0.0f)
  , x14_(CObjectId::Invalid())
  , x24_(1.0f)
  , mNoImmunity(false) {}
  CDamageInfoMP1(CInputStream& in);
  inline CDamageInfoMP1(const CWeaponModeMP1& mode, float damage, float radius, float knockback,
                        const CObjectId& asset, float x24, const CDataEnumValue& x28,
                        bool noImmunity)
  : mWeaponMode(mode)
  , mDamage(damage)
  , mRadiusDamage(mDamage)
  , mRadius(radius)
  , mKnockback(knockback)
  , x14_(asset)
  , x24_(x24)
  , x28_(x28)
  , mNoImmunity(noImmunity) {}

  float GetDamage(const CDamageVulnerabilityMP1& vulnerability) const;
  float GetRadiusDamage(const CDamageVulnerabilityMP1& vulnerability) const;
  float GetKnockBackPower(const CDamageVulnerabilityMP1& vulnerability, float distance) const;
  CDamageInfoMP1 MakeScaledForTime(float dt) const;
  CDamageInfoMP1 MakeContinuous() const;

  inline const CWeaponModeMP1& GetWeaponMode() const { return mWeaponMode; }
  inline void SetWeaponMode(const CWeaponModeMP1& mode) { mWeaponMode = mode; }
  inline void MultiplyDamageAndRadius(float factor) { // as in the GameCube game
    mDamage *= factor;
    mRadiusDamage *= factor;
    mRadius *= factor;
    mKnockback *= factor;
  }
  inline float GetDamage() const { return mDamage; }
  inline void SetDamage(float damage) { mDamage = damage; }
  inline float GetRadiusDamage() const { return mRadiusDamage; }
  inline void SetRadiusDamage(float damage) { mRadiusDamage = damage; }
  inline float GetRadius() const { return mRadius; }
  inline void SetRadius(float radius) { mRadius = radius; }
  inline float GetKnockBackPower() const { return mKnockback; }
  inline bool GetNoImmunity() const { return mNoImmunity; }
  inline const CDataEnumValue& GetRumble() const { return x28_; } // guess: what the player's hit shakes with
  inline const CObjectId& GetX14() const { return x14_; }
  inline float GetX24() const { return x24_; }
  inline void SetKnockBackPower(float knockback) { mKnockback = knockback; }
  inline bool NoImmunity() const { return mNoImmunity; }
  inline void SetNoImmunity(bool b) { mNoImmunity = b; }

private:
  CWeaponModeMP1 mWeaponMode;
  float mDamage;
  float mRadiusDamage;
  float mRadius;
  float mKnockback;
  CObjectId x14_; // this and the next two are new in Remastered: the contact damage's first property
  float x24_;     // 1 by default
  CDataEnumValue x28_;
  bool mNoImmunity : 1;

  friend struct SDamageInfoLayout;
};

struct SDamageInfoLayout {
  CHECK_OFFSETOF(CDamageInfoMP1, mDamage, 0x4);
  CHECK_OFFSETOF(CDamageInfoMP1, x14_, 0x14);
  CHECK_OFFSETOF(CDamageInfoMP1, x28_, 0x28);
};
CHECK_SIZEOF(CDamageInfoMP1, 0x30);
