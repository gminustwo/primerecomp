#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageDescriptor.hpp"
#include "MetroidPrime/CDamageOverTime.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

struct SLdrDamageInfo;

// The new engine's damage; the GameCube game's is CDamageInfoMP1. The names of the fields are guesses.
class CDamageInfo : public CDamageDescriptor {
public:
  // The game inlines this one.
  inline CDamageInfo()
  : CDamageDescriptor(kDS_Invalid, NDamageType::TDamageTypes(), 0, CDataEnumValue::Invalid(),
                      CDataEnumValue::Invalid(), -1, -1)
  , mOverrideKnockbackCalculation(0)
  , mKnockbackDirection(CVector3f::skZeroVector)
  , mAmount()
  , mRadius(0.f)
  , xe8_(0.f)
  , mKnockbackSpeed(1.f)
  , xf0_(0.f)
  , mRadiusDamageTest(1)
  , mOriginatorId(kInvalidUniqueId)
  , x148_(true)
  , x149_(false) {}
  // The same, for damage that is only known by its flags; the game inlines it too.
  inline CDamageInfo(const NDamageType::TDamageAmount& amount, const CDataEnumValue& weaponType,
                     const CDataEnumValue& x10, uint sourceFlags, int attackPriority, int ignoreOffscreenDamage)
  : CDamageDescriptor(kDS_Invalid, NDamageType::create_damage_type_bit_field_from_typeamounts(amount), sourceFlags,
                      weaponType, x10, attackPriority, ignoreOffscreenDamage)
  , mOverrideKnockbackCalculation(0)
  , mKnockbackDirection(CVector3f::skZeroVector)
  , mAmount(amount)
  , mRadius(0.f)
  , xe8_(0.f)
  , mKnockbackSpeed(1.f)
  , xf0_(0.f)
  , mRadiusDamageTest(1)
  , mOriginatorId(kInvalidUniqueId)
  , x148_(true)
  , x149_(false) {}
  inline CDamageInfo(EDamageSource source, const NDamageType::TDamageAmount& amount, const CDataEnumValue& weaponType,
                     const CDataEnumValue& x10, uint sourceFlags, int attackPriority, int ignoreOffscreenDamage)
  : CDamageDescriptor(source, NDamageType::create_damage_type_bit_field_from_typeamounts(amount), sourceFlags,
                      weaponType, x10, attackPriority, ignoreOffscreenDamage)
  , mOverrideKnockbackCalculation(0)
  , mKnockbackDirection(CVector3f::skZeroVector)
  , mAmount(amount)
  , mRadius(0.f)
  , xe8_(0.f)
  , mKnockbackSpeed(1.f)
  , xf0_(0.f)
  , mRadiusDamageTest(1)
  , mOriginatorId(kInvalidUniqueId)
  , x148_(true)
  , x149_(false) {}
  explicit CDamageInfo(const SLdrDamageInfo& ldr);

  void SetDamageAmount(const NDamageType::TDamageAmount& amount);
  void SetRadius(float radius);
  inline rstl::optional_object< NDamageUtil::CDamageOverTime >& DamageOverTime() { return mDamageOverTime; } // the name is a guess
  // The names of these are guesses.
  inline float GetRadius() const { return mRadius; }
  inline int GetOverrideKnockbackCalculation() const { return mOverrideKnockbackCalculation; }
  inline const CVector3f& GetKnockbackDirection() const { return mKnockbackDirection; } // the name is a guess
  inline float GetFullDamageRadius() const { return xe8_; }
  inline bool HitsThroughWalls() const { return mRadiusDamageTest == 1; }
  inline bool HitsBlockers() const { return mRadiusDamageTest == 0; }
  inline const ICollisionFilter* GetCollisionFilter() const { return mCollisionFilter.get(); }
  inline float GetProneDuration() const { return xf0_; } // name is a guess

  inline float GetKnockbackSpeed() const { return mKnockbackSpeed; } // name is a guess
  inline TUniqueId GetOriginatorId() const { return mOriginatorId; } // the name is a guess
  inline const NDamageType::TDamageAmount& GetDamageAmount() const { return mAmount; }
  // The names of these are guesses too.
  inline const rstl::optional_object< NDamageUtil::CDamageOverTime >& GetDamageOverTime() const {
    return mDamageOverTime;
  }
  inline void SetOriginatorId(TUniqueId id) { mOriginatorId = id; }
  inline const rstl::optional_object< CTransform4f >& GetTransform() const { return mTransform; }
  inline bool RespectsVulnerability() const { return x148_; }
  inline void SetTransform(const rstl::optional_object< CTransform4f >& xf) { mTransform = xf; }
  inline void SetX149(bool x149) { x149_ = x149; }
  inline bool GetX149() const { return x149_; }
  inline void SetRespectsVulnerability(bool respects) { x148_ = respects; }
  // The way the game's own move goes; a name of its own as long as optional_object can only copy.
  inline void MoveFrom(CDamageInfo&& other) {
    static_cast< CDamageDescriptor& >(*this) = other;
    if (&other != this) {
      if (other.mDamageOverTime.valid()) {
        mDamageOverTime.assign(static_cast< NDamageUtil::CDamageOverTime&& >(*other.mDamageOverTime));
      } else {
        mDamageOverTime.clear();
      }
    }
    mOverrideKnockbackCalculation = other.mOverrideKnockbackCalculation;
    mKnockbackDirection = other.mKnockbackDirection;
    mAmount = other.mAmount;
    mRadius = other.mRadius;
    xe8_ = other.xe8_;
    mKnockbackSpeed = other.mKnockbackSpeed;
    xf0_ = other.xf0_;
    mRadiusDamageTest = other.mRadiusDamageTest;
    mOriginatorId = other.mOriginatorId;
    if (mTransform.valid() && other.mTransform.valid()) {
      *mTransform = *other.mTransform;
    } else {
      mTransform = other.mTransform;
    }
    x130_ = other.x130_;
    mCollisionFilter = static_cast< rstl::rc_ptr< ICollisionFilter >&& >(other.mCollisionFilter);
    x148_ = other.x148_;
    x149_ = other.x149_;
  }
  // Whether it is any damage at all; the name is a guess.
  inline bool IsSet() const {
    return mDamageSource != kDS_Invalid && (!(mWeaponType == NDamageType::AttackType_Generic()) ||
                                            !NDamageType::AreEqual(mAmount, NDamageType::get_zero_damage()));
  }

private:
  rstl::optional_object< NDamageUtil::CDamageOverTime > mDamageOverTime;
  int mOverrideKnockbackCalculation;
  CVector3f mKnockbackDirection;
  NDamageType::TDamageAmount mAmount;
  float mRadius;
  float xe8_;
  float mKnockbackSpeed;
  float xf0_;
  int mRadiusDamageTest;
  TUniqueId mOriginatorId;
  rstl::optional_object< CTransform4f > mTransform;
  rstl::optional_object< float > x130_;
  rstl::rc_ptr< ICollisionFilter > mCollisionFilter;
  bool x148_;
  bool x149_;
};
CHECK_SIZEOF(CDamageInfo, 0x150);
