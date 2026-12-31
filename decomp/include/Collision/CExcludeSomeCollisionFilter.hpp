#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/ICollisionFilter.hpp"

// Passes what lacks any of its behaviors or filters.
class CExcludeSomeCollisionFilter : public ICollisionFilter {
public:
  CExcludeSomeCollisionFilter(const CCollisionBehaviorList& behaviors);
  CExcludeSomeCollisionFilter(const CCollisionBehaviorList& behaviors, const CCollisionFilterList& filters);
  CExcludeSomeCollisionFilter(const CCollisionFilterList& filters);
  CExcludeSomeCollisionFilter(CInputStream& in);
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;

private:
  CCollisionBehaviorList mBehaviors;
  CCollisionFilterList mFilters;
};
CHECK_SIZEOF(CExcludeSomeCollisionFilter, 0x10);
