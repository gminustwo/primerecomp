#include "MetroidPrime/Weapons/CWeaponMgrMP1.hpp"

CWeaponMgrMP1::CWeaponMgrMP1() {}

void CWeaponMgrMP1::Add(TUniqueId owner, EWeaponType type) {
  rstl::pair< TUniqueId, TCounts > counts(owner, TCounts(15));
  ++counts.second[type];
  mCounts.insert(counts);
}

void CWeaponMgrMP1::Remove(TUniqueId owner) {
  const auto it = mCounts.find(owner);
  if (it != mCounts.end()) {
    mCounts.erase(it);
  }
}

void CWeaponMgrMP1::IncrCount(TUniqueId owner, EWeaponType type) {
  if (TCounts* const counts = GetIndex(owner)) {
    ++(*counts)[type];
  } else {
    Add(owner, type);
  }
}

CWeaponMgrMP1::TCounts* CWeaponMgrMP1::GetIndex(TUniqueId owner) const {
  const auto it = mCounts.find(owner);
  return it != mCounts.end() ? const_cast< TCounts* >(&it->second) : nullptr;
}

void CWeaponMgrMP1::DecrCount(TUniqueId owner, EWeaponType type) {
  TCounts* const counts = GetIndex(owner);
  if (counts == nullptr) {
    return;
  }
  int& count = *(counts->data() + type); // kWT_None has none: it is the place before
  --count;
  for (auto it = counts->begin(); it != counts->end(); ++it) {
    if (*it > 0) {
      return;
    }
  }
  Remove(owner);
}

int CWeaponMgrMP1::GetNumActive(TUniqueId owner, EWeaponType type) const {
  const TCounts* const counts = GetIndex(owner);
  return counts != nullptr ? (*counts)[type] : 0;
}
