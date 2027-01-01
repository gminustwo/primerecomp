#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Math/CCapsule.hpp"

class CCollidableCapsule : public CCollidableObject {
public:
  enum ETransformType { kTT_Unknown0, kTT_Unknown1 }; // 1 where it may turn with its object: guess

  CCollidableCapsule(const TUniqueId& scriptObjectId, const CCollisionMaterial& material,
                     const CCapsule& capsule, ETransformType transform);
  CCollidableCapsule(CInputStream& in);
  CAABox GetTransformedAABox(const CTransform4f& xf) const override;
  CAABox GetAABox() const override;
  bool CanBoundsRotate() const override;
  EObjectType GetObjectType() const override;
  NCollisionRayCast::ERayResult RayCast(const CTransform4f& xf, const CFixedLengthRay& ray,
                                        const ICollisionFilter& filter, NCollisionRayCast::EBackfacingTris backfacing,
                                        float& distance, CUnitVector3f& normal,
                                        CCollisionMaterial& material) const override;
  CCapsule GetTransformedCapsule(const CTransform4f& xf) const;
  const CCapsule& GetCapsule() const;
  void SetCapsule(const CCapsule& capsule);

private:
  CCapsule mCapsule;
  ETransformType mTransformType;
  bool x44_; // set by SetCapsule
};
CHECK_SIZEOF(CCollidableCapsule, 0x48);
