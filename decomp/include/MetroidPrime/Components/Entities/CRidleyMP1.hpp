#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CEntityInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;
struct SLdrRidleyMP1;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CRidleyMP1 : public CEntityMP1 {
public:
  CRidleyMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
             const CPatternedInfoMP1& patterned, const CActorParametersMP1& actor, const SLdrRidleyMP1& properties);
  ~CRidleyMP1() override;

  void SetBodyDamageReactionDriverId(TUniqueId id);
  // The game inlines this; the name is a guess.
  inline void SetShadowEnabled(bool enabled) { mShadowEnabled = enabled; }

private:
  char x20_[0x1038];
  uint : 0;
  uint x1054_ : 19;
  uint mShadowEnabled : 1;
  char x1058_[0x528];
};
CHECK_SIZEOF(CRidleyMP1, 0x1580);
