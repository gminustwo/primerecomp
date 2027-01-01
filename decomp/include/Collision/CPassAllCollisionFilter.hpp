#pragma once

#include "Collision/ICollisionFilter.hpp"

// Collides with everything.
class CPassAllCollisionFilter : public ICollisionFilter {
public:
  inline CPassAllCollisionFilter() {}
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;
};
