#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CColor4f;
class CModelDataMP1;
class CTransform4f;
class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptDebrisMP1 : public CEntityMP1 {
public:
  enum EScaleType : int;

  CScriptDebrisMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                   const CActorParametersMP1& actor, CObjectId particle, const CVector3f& particleScale,
                   float upImpulse, const CVector3f& velocity, const CColor4f& endColor, float mass,
                   float restitution, float duration, EScaleType scaleType, bool noBounce, bool randomSpin);
  ~CScriptDebrisMP1() override;

private:
  char x20_[0x560];
};
CHECK_SIZEOF(CScriptDebrisMP1, 0x580);
