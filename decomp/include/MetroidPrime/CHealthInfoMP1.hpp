#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

class CHealthInfoMP1 {
public:
  CHealthInfoMP1(CInputStream& in);
  inline CHealthInfoMP1(float hp, float knockbackResistance)
  : mHealth(hp), mKnockbackResistance(knockbackResistance), mInitialHealth(hp) {}

  void PutTo(COutputStream& out) const;

  inline float GetHP() const { return mHealth; }
  inline float GetInitialHealth() const { return mInitialHealth; }
  inline void SetHP(float hp) { mHealth = hp; }
  inline float GetKnockBackResistance() const { return mKnockbackResistance; }
  inline void SetKnockbackResistance(float resistance) { mKnockbackResistance = resistance; }

private:
  float mHealth;
  float mKnockbackResistance;
  float mInitialHealth; // new in Remastered; the name is a guess: it starts as the health does
};
CHECK_SIZEOF(CHealthInfoMP1, 0xc);
