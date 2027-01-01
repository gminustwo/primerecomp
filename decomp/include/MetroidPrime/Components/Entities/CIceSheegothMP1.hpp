#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CEntityInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;
struct SLdrIceSheegothMP1;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CIceSheegothMP1 : public CEntityMP1 {
public:
  CIceSheegothMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                  const CPatternedInfoMP1& patterned, const CActorParametersMP1& actor,
                  const SLdrIceSheegothMP1& properties);
  ~CIceSheegothMP1() override;

private:
  char x20_[0xfa0];
};
CHECK_SIZEOF(CIceSheegothMP1, 0xfc0);
