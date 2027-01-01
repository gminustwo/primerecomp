#pragma once

#include "Collision/CCollisionPrimitiveMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "types.h"

class CCollidableAABoxMP1 : public CCollisionPrimitiveMP1 {
public:
  CCollidableAABoxMP1(const CAABox& box, const CMaterialListMP1& material);
  ~CCollidableAABoxMP1() override {}
  uint GetPrimType() const override;
  CRayCastResultMP1 CastRayInternal(const CVector3f& start, const CVector3f& dir, float length,
                                    const CMaterialFilterMP1& filter,
                                    const CTransform4f& xf) const override;

private:
  CAABox mBox;
  CMaterialListMP1 mMaterial;
};
CHECK_SIZEOF(CCollidableAABoxMP1, 0x28);
