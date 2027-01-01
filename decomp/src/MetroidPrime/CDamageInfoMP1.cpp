#include "MetroidPrime/CDamageInfoMP1.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"

// x24_ stays unset.
CDamageInfoMP1::CDamageInfoMP1(CInputStream& in)
: mWeaponMode(CWeaponModeMP1::Invalid()), x14_(CObjectId::Invalid()), mNoImmunity(false) {
  in.ReadInt32();
  mWeaponMode = CWeaponModeMP1(EWeaponType(in.ReadInt32()));
  mDamage = in.ReadReal32();
  mRadiusDamage = mDamage;
  mRadius = in.ReadReal32();
  mKnockback = in.ReadReal32();
}

float CDamageInfoMP1::GetDamage(const CDamageVulnerabilityMP1& vulnerability) const {
  switch (vulnerability.GetVulnerability(mWeaponMode, CDamageVulnerabilityMP1::kRD_No)) {
  case kVN_Deflect:
    return 0.f;
  case kVN_Weak:
    return 2.f * mDamage;
  default:
    return mDamage;
  }
}

float CDamageInfoMP1::GetRadiusDamage(const CDamageVulnerabilityMP1& vulnerability) const {
  switch (vulnerability.GetVulnerability(mWeaponMode, CDamageVulnerabilityMP1::kRD_No)) {
  case kVN_Deflect:
    return 0.f;
  case kVN_Weak:
    return 2.f * mRadiusDamage;
  default:
    return mRadiusDamage;
  }
}

// Weaker with distance.
float CDamageInfoMP1::GetKnockBackPower(const CDamageVulnerabilityMP1& vulnerability,
                                        float distance) const {
  const EVulnerability v =
      vulnerability.GetVulnerability(mWeaponMode, CDamageVulnerabilityMP1::kRD_No);
  if (v == kVN_Deflect) {
    return 0.f;
  }
  float scale = 1.f;
  if (distance != 0.f && mRadius != 0.f) {
    scale = (mRadius - distance) / mRadius;
  }
  if (v == kVN_Weak) {
    scale *= 2.f;
  }
  return mKnockback * scale;
}

CDamageInfoMP1 CDamageInfoMP1::MakeScaledForTime(float dt) const {
  return CDamageInfoMP1(mWeaponMode, mDamage * (dt * 60.f), mRadius, mKnockback, x14_, x24_, x28_,
                        true);
}

CDamageInfoMP1 CDamageInfoMP1::MakeContinuous() const {
  return CDamageInfoMP1(mWeaponMode, mDamage, mRadius, mKnockback, x14_, x24_, x28_, true);
}
