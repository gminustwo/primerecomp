#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

// What damage did to its target. The names of the members are guesses.
class CDamageResult {
public:
  enum EResult { kR_None, kR_Damaged = 2, kR_NoEffect, kR_NowDead, kR_Killed };

  static const CDamageResult skNone;

  TUniqueId mTargetId;
  EResult mResult;
  float mDamage;
};
CHECK_SIZEOF(CDamageResult, 0xc);
