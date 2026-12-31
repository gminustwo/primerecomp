#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

enum EContactType { kCT_None, kCT_Last = 35 }; // the names of its values aren't known
typedef rstl::enum_bit_field< EContactType, ulong, EContactType(35) > TContactTypes;

// What came of something touching a creature: who, how and the damage. The names of the fields are guesses.
class CContactResult {
public:
  static const TContactTypes skDamagedContactTypes;
  static const TContactTypes skHitReactionRequest;
  static CContactResult None();
  static CContactResult FromIdFlags(TUniqueId id, TContactTypes types, TUniqueId x178);

  // The game inlines both.
  inline CContactResult()
  : mTypes(1)
  , x168_(kInvalidUniqueId)
  , x16c_(kInvalidUniqueId)
  , x174_(CDataEnumValue::Invalid())
  , x178_(kInvalidUniqueId) {}
  inline CContactResult(const CDamageInfo& damage, TContactTypes types, TUniqueId id, TUniqueId x178)
  : mDamageInfo(damage)
  , mTypes(types)
  , x168_(id)
  , x16c_(kInvalidUniqueId)
  , x174_(CDataEnumValue::Invalid())
  , x178_(x178) {}

  // With what answers the damage, for the rules; the game inlines this one too.
  inline CContactResult(const CDamageInfo& damage, TContactTypes types, TUniqueId id, const CDataEnumValue& x174,
                        TUniqueId x178)
  : mDamageInfo(damage)
  , mTypes(types)
  , x168_(id)
  , x16c_(kInvalidUniqueId)
  , x174_(x174)
  , x178_(x178) {}

  void MergeContactResult(const CContactResult& other);
  void SetDamageInfo(const CDamageInfo& info);
  // The way the game's own move goes; a name of its own because everything else copies.
  inline void MoveFrom(CContactResult&& other) {
    mDamageInfo.MoveFrom(static_cast< CDamageInfo&& >(other.mDamageInfo));
    x150_ = other.x150_;
    mTypes = other.mTypes;
    x168_ = other.x168_;
    x16c_ = other.x16c_;
    x170_ = other.x170_;
    x174_ = other.x174_;
    x178_ = other.x178_;
  }

  inline bool IsNone() const { return mTypes.GetBits() == 1; }
  inline TContactTypes GetTypes() const { return mTypes; }

  CDamageInfo mDamageInfo;
  rstl::optional_object< CDamageResult > x150_; // what the damage comes to
  TContactTypes mTypes;
  TUniqueId x168_; // of the one that touched
  TUniqueId x16c_;
  CStringCRC32 x170_; // guess: 0 is none
  CDataEnumValue x174_;
  TUniqueId x178_;
};
CHECK_SIZEOF(CContactResult, 0x180);
CHECK_OFFSETOF(CContactResult, mTypes, 0x160);
