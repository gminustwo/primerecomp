#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CAtomicAlphaMP1 : public CEntityMP1 {
public:
  CAtomicAlphaMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                  const CActorParametersMP1& actor, const CPatternedInfoMP1& patterned,
                  CObjectId bombWeapon, const CDamageInfoMP1& bombDamage, float bombDropDelay,
                  CObjectId model2, float bombReappearDelay, float bombReappearTime,
                  bool invisible, bool applyBeamAttraction);
  ~CAtomicAlphaMP1() override;

private:
  char x20_[0xa20];
};
CHECK_SIZEOF(CAtomicAlphaMP1, 0xa40);
