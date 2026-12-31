#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CTryclopsMP1 : public CEntityMP1 {
public:
  CTryclopsMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
               const CPatternedInfoMP1& patterned, const CActorParametersMP1& actor, float suckForceMultiplier,
               float suckAngle, float suckRange, float launchSpeed);
  ~CTryclopsMP1() override;

private:
  char x20_[0x960];
};
CHECK_SIZEOF(CTryclopsMP1, 0x980);
