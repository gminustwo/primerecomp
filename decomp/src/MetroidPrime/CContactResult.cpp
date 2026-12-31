#include "MetroidPrime/CContactResult.hpp"

const TContactTypes CContactResult::skDamagedContactTypes(0x30040ul);
const TContactTypes CContactResult::skHitReactionRequest(0x298045c92ul);

CContactResult CContactResult::FromIdFlags(TUniqueId id, TContactTypes types, TUniqueId x178) {
  // Two of the contact types are flags of the damage as well.
  return CContactResult(CDamageInfo(NDamageType::get_zero_damage(), NDamageType::AttackType_Generic(),
                                    CDataEnumValue::Invalid(), uint(types.GetBits() >> 16) & 3, 2, 0),
                        types, id, x178);
}

CContactResult CContactResult::None() { return CContactResult(); }

void CContactResult::MergeContactResult(const CContactResult& other) {
  mTypes = TContactTypes(mTypes.GetBits() | other.mTypes.GetBits());
  if (!mDamageInfo.IsSet()) {
    SetDamageInfo(other.mDamageInfo);
  }
  if (x168_ == kInvalidUniqueId) {
    x168_ = other.x168_;
  }
  if (x170_ == CStringCRC32()) {
    x170_ = other.x170_;
  }
  if (!x150_.valid()) {
    x150_ = other.x150_;
  }
}

void CContactResult::SetDamageInfo(const CDamageInfo& info) { mDamageInfo = info; }
