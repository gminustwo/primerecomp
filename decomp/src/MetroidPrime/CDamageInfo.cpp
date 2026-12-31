#include "MetroidPrime/CDamageInfo.hpp"

#include "MetroidPrime/ScriptLoader/SLdrDamageInfo.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

CDamageInfo::CDamageInfo(const SLdrDamageInfo& ldr)
: CDamageDescriptor(EDamageSource(ldr.mDamageSource),
                    NDamageType::create_damage_type_bit_field_from_SldrDamageTypeAmounts(ldr.mDamageTypeAmount),
                    uint(ldr.xd5_) | uint(__builtin_bit_cast(float, ldr.xb4_) > 0.f) << 2 | uint(ldr.xd7_) << 4 |
                        uint(ldr.xd8_) << 5,
                    ldr.x0_, ldr.x4_, int(ldr.mAttackPriority), int(ldr.mIgnoreOffscreenDamage))
, mOverrideKnockbackCalculation(int(ldr.mOverrideKnockbackCalculation))
, mKnockbackDirection(ldr.x30_)
, mAmount()
, mRadius(__builtin_bit_cast(float, ldr.xb4_))
, xe8_(__builtin_bit_cast(float, ldr.xbc_))
, mKnockbackSpeed(ldr.xc0_)
, xf0_(ldr.xcc_)
, mRadiusDamageTest(int(ldr.mRadiusDamageTest))
, mOriginatorId(kInvalidUniqueId)
, x148_(true)
, x149_(false) {
  if (ldr.xd4_) {
    x130_ = rstl::optional_object< float >(__builtin_bit_cast(float, ldr.xc8_));
  }
  mAmount[NDamageType::kDT_Unknown0] = __builtin_bit_cast(float, ldr.mDamageTypeAmount.x0_);
  mAmount[NDamageType::kDT_Unknown1] = __builtin_bit_cast(float, ldr.mDamageTypeAmount.x4_);
  mAmount[NDamageType::kDT_Unknown2] = __builtin_bit_cast(float, ldr.mDamageTypeAmount.x8_);
  mAmount[NDamageType::kDT_Unknown3] = __builtin_bit_cast(float, ldr.mDamageTypeAmount.xc_);
  mAmount[NDamageType::kDT_Unknown4] = __builtin_bit_cast(float, ldr.mDamageTypeAmount.x10_);
  if (ldr.xd6_) {
    const SLdrDamageOverTime& time = ldr.mDamageOverTime;
    mDamageOverTime.assign(NDamageUtil::CDamageOverTime(
        kInvalidUniqueId, time.x50_, NDamageType::create_damage_type_amount_from_ldr(time.mDamageTypeAmount),
        mSourceFlags | 0x40, ldr.x0_, ldr.x4_, time.x60_, time.mSpline, time.x54_, time.x61_ ? time.x58_ : 0,
        time.x61_ ? time.x5c_ : 0.f, time.x62_, time.x63_));
  }
  if (ldr.x20_) {
    const rstl::auto_ptr< ICollisionFilterType > type = ICollisionFilterType::BuildFromScriptData(
        reinterpret_cast< const rstl::rc_ptr< SLdrICollisionFilterType >& >(ldr.x20_));
    mCollisionFilter = type->BuildFilter();
  }
}

void CDamageInfo::SetDamageAmount(const NDamageType::TDamageAmount& amount) {
  mAmount = amount;
  mDamageTypes = NDamageType::create_damage_type_bit_field_from_typeamounts(mAmount);
}

void CDamageInfo::SetRadius(float radius) {
  if (radius > 0.f) {
    mSourceFlags |= 4;
  } else {
    mSourceFlags &= ~4;
  }
  mRadius = radius;
}
