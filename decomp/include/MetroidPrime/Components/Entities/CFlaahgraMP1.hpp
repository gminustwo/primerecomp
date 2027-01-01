#pragma once

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CAnimResMPT;
class CPatternedInfoMP1;
class CStateManager;
class CTransform4f;
struct SLdrFlaahgraMP1;

// Only its size, how it is made and what has to go with it are known here.
class CFlaahgraDataMP1 {
public:
  explicit CFlaahgraDataMP1(const SLdrFlaahgraMP1& properties);

private:
  char x0_[0x138];
  CActorParametersMP1 mActor; // the names are guesses
  char x1e8_[0x10];
  CAnimationParametersMP1 mAnimation;
  char x238_[0x10];
};
CHECK_SIZEOF(CFlaahgraDataMP1, 0x248);

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CFlaahgraMP1 : public CEntityMP1 {
public:
  CFlaahgraMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CAnimResMPT& character,
               const CPatternedInfoMP1& patterned, const CActorParametersMP1& actor, const CFlaahgraDataMP1& data,
               CStateManager& mgr);
  ~CFlaahgraMP1() override;

private:
  char x20_[0xd20];
};
CHECK_SIZEOF(CFlaahgraMP1, 0xd40);
