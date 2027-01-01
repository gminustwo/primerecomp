#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CDamageDescriptor.hpp"
#include "MetroidPrime/NDamageType.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CStateManager;
class CTakeDamageGOC;
struct SLdrDamageOverTime;

namespace NDamageUtil {

// Damage that goes on for a while. The names of the fields are guesses.
class CDamageOverTime {
public:
  inline void SetX70(float value) { x70_ = value; }
  inline NDamageType::TDamageAmount& Amount() { return mAmount; } // the names of these two are guesses
  CDamageOverTime(const SLdrDamageOverTime& ldr, const CDataEnumValue& weaponType, const CDataEnumValue& x24,
                  TUniqueId originator);
  // As CDamageInfo makes it: with the flags of the damage itself.
  inline CDamageOverTime(TUniqueId originator, const CDataEnumValue& type, const NDamageType::TDamageAmount& amount,
                         uint sourceFlags, const CDataEnumValue& weaponType, const CDataEnumValue& x24, bool x28,
                         const CMayaSpline& spline, float x70, int x78, float x80, bool x98, bool x99)
  : mOriginatorId(originator)
  , mType(type)
  , mAmount(amount)
  , mSourceFlags(sourceFlags)
  , mWeaponType(weaponType)
  , x24_(x24)
  , x28_(x28)
  , mSpline(spline)
  , mAge(0.f)
  , mTimeToNextTick(0.f)
  , x70_(x70)
  , x74_(false)
  , x78_(x78)
  , x7c_(x78)
  , x80_(x80)
  , mDone()
  , x98_(x98)
  , x99_(x99) {}

  // Whether it goes on.
  bool Update(CStateManager& mgr, CTakeDamageGOC& target, float dt);
  // Whether the target is still there.
  bool Tick(CStateManager& mgr, CTakeDamageGOC& target);
  void Refresh(const rstl::optional_object< CDamageOverTime >& damage);
  CDamageDescriptor GetDamageDescriptor() const;
  // The names of these three are guesses.
  inline TUniqueId GetOriginatorId() const { return mOriginatorId; }
  inline const CDataEnumValue& GetType() const { return mType; }
  inline void SetOriginatorId(TUniqueId id) { mOriginatorId = id; }

private:
  TUniqueId mOriginatorId;
  CDataEnumValue mType;
  NDamageType::TDamageAmount mAmount;
  uint mSourceFlags; // as in CDamageInfo; 0x40 is for damage over time
  CDataEnumValue mWeaponType;
  CDataEnumValue x24_;
  bool x28_;
  CMayaSpline mSpline;
  float mAge;
  float mTimeToNextTick;
  float x70_; // the time between two ticks while it is refreshed all the time
  bool x74_;  // false when it was refreshed since the last update
  int x78_;   // ticks after the last refresh
  int x7c_;   // of them left
  float x80_; // the time between two of them
  NDamageType::TDamageAmount mDone;
  bool x98_; // what is done between two refreshes is kept for the next tick
  bool x99_; // not on the ground and not in a liquid
};
CHECK_SIZEOF(CDamageOverTime, 0xa0);

} // namespace NDamageUtil
