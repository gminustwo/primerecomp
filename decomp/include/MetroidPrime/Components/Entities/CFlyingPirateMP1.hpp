#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CStateManager;
class CTransform4f;
struct SLdrFlyingPirateMP1;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CFlyingPirateMP1 : public CEntityMP1 {
public:
  CFlyingPirateMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                   const CModelDataMP1& model, const CActorParametersMP1& actor,
                   const CPatternedInfoMP1& patterned, const SLdrFlyingPirateMP1& properties);
  ~CFlyingPirateMP1() override;

private:
  char x20_[0xe20];
};
CHECK_SIZEOF(CFlyingPirateMP1, 0xe40);
