#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CEntityInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CMetroidPrimeStage2MP1 : public CEntityMP1 {
public:
  CMetroidPrimeStage2MP1(const CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                         const CModelDataMP1& model, const CPatternedInfoMP1& patterned,
                         const CActorParametersMP1& actor, CObjectId particle1, CDamageInfoMP1 contactDamage,
                         CObjectId electric, CObjectId sfx, CObjectId particle2, CObjectId id1, CObjectId id2);
  ~CMetroidPrimeStage2MP1() override;

  void SetBrainIntensityDriverId(TUniqueId id);

private:
  char x20_[0xa60];
};
CHECK_SIZEOF(CMetroidPrimeStage2MP1, 0xa80);
