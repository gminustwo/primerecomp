#pragma once

#include "Collision/CCollisionPrimitiveMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "types.h"

// Its center moves with the transform but isn't turned.
class CCollidableSphereMP1 : public CCollisionPrimitiveMP1 {
public:
  CCollidableSphereMP1(const CSphere& sphere, const CMaterialListMP1& material);
  ~CCollidableSphereMP1() override {}
  uint GetPrimType() const override;
  CRayCastResultMP1 CastRayInternal(const CVector3f& start, const CVector3f& dir, float length,
                                    const CMaterialFilterMP1& filter,
                                    const CTransform4f& xf) const override;
  inline const CSphere& GetSphere() const { return mSphere; }

private:
  CSphere mSphere;
  CMaterialListMP1 mMaterial;
};
CHECK_SIZEOF(CCollidableSphereMP1, 0x20);
