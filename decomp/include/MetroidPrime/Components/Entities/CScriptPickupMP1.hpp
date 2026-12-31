#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CAABox;
class CActorParametersMP1;
class CModelDataMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptPickupMP1 : public CEntityMP1 {
public:
  CScriptPickupMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                   const CActorParametersMP1& actor, const CAABox& box, int itemType, int amount, int capacity,
                   float possibility, float lifeTime, float fadeInTime, float startDelay, CObjectId pickupEffect,
                   CVector3f v, bool b1, bool b2);
  ~CScriptPickupMP1() override;

private:
  char x20_[0x260];
};
CHECK_SIZEOF(CScriptPickupMP1, 0x280);
