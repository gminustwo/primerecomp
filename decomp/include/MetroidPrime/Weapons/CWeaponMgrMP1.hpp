#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/map.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// How many projectiles of each kind everyone has in the air.
class CWeaponMgrMP1 {
public:
  using TCounts = rstl::reserved_vector< int, 15 >;

  CWeaponMgrMP1();

  void Add(TUniqueId owner, EWeaponType type);
  void Remove(TUniqueId owner);
  void IncrCount(TUniqueId owner, EWeaponType type);
  void DecrCount(TUniqueId owner, EWeaponType type);
  int GetNumActive(TUniqueId owner, EWeaponType type) const;

private:
  TCounts* GetIndex(TUniqueId owner) const; // null: none

  rstl::map< TUniqueId, TCounts > mCounts;
};
CHECK_SIZEOF(CWeaponMgrMP1, 0x20);
