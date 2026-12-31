#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "types.h"

// What kind of damage it is, without how much. The names of the fields are guesses.
class CDamageDescriptor {
public:
  // The game's data has the values; what they are isn't known. CCreatureRulesGOC has a condition for each of the seven.
  enum EDamageSource {
    kDS_Invalid = -1,
    kDS_Unknown0,
    kDS_Unknown1,
    kDS_Unknown2,
    kDS_Unknown3,
    kDS_Unknown4,
    kDS_OverTime,
    kDS_Unknown6,
  };

  inline CDamageDescriptor(EDamageSource source, NDamageType::TDamageTypes types, uint sourceFlags,
                           const CDataEnumValue& weaponType, const CDataEnumValue& x10, int attackPriority,
                           int ignoreOffscreenDamage)
  : mDamageSource(source)
  , mDamageTypes(types)
  , mSourceFlags(sourceFlags)
  , mWeaponType(weaponType)
  , x10_(x10)
  , mAttackPriority(attackPriority)
  , mIgnoreOffscreenDamage(ignoreOffscreenDamage) {}

  // The names are guesses.
  inline const CDataEnumValue& GetWeaponType() const { return mWeaponType; }
  inline EDamageSource GetDamageSource() const { return mDamageSource; }
  inline NDamageType::TDamageTypes GetDamageTypes() const { return mDamageTypes; }
  inline uint GetSourceFlags() const { return mSourceFlags; }
  inline int GetIgnoreOffscreenDamage() const { return mIgnoreOffscreenDamage; }
  inline bool HasDamageTypes() const { return mDamageTypes.GetBits() != 0; }
  inline void AddSourceFlags(uint flags) { mSourceFlags |= flags; }
  inline bool HasX8Bits() const { return (mSourceFlags & 3) != 0; } // which kind of damage these mark isn't known

protected:
  EDamageSource mDamageSource;
  NDamageType::TDamageTypes mDamageTypes;
  uint mSourceFlags; // 4: has a radius, 8: hits its target directly, 0x40: goes on for a while
  CDataEnumValue mWeaponType;
  CDataEnumValue x10_;
  int mAttackPriority;
  int mIgnoreOffscreenDamage;
};
CHECK_SIZEOF(CDamageDescriptor, 0x1c);
