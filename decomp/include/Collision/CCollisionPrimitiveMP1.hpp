#pragma once

#include "Collision/CRayCastResultMP1.hpp"
#include "types.h"

class CAABox;
class CMaterialFilterMP1;
class CTransform4f;
class CVector3f;

// What is left of the GameCube game's shapes: rays can hit them.
class CCollisionPrimitiveMP1 {
public:
  CCollisionPrimitiveMP1();
  virtual ~CCollisionPrimitiveMP1();
  virtual uint GetPrimType() const = 0;
  virtual CRayCastResultMP1 CastRayInternal(const CVector3f& start, const CVector3f& dir,
                                            float length, const CMaterialFilterMP1& filter,
                                            const CTransform4f& xf) const = 0;

  CAABox CalculateAABox(const CTransform4f& xf) const;
  CRayCastResultMP1 CastRay(const CVector3f& start, const CVector3f& dir, float length,
                            const CTransform4f& xf) const;
  CRayCastResultMP1 CastRay(const CVector3f& start, const CVector3f& dir, float length,
                            const CMaterialFilterMP1& filter, const CTransform4f& xf) const;
};
