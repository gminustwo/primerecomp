#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/ICollisionFilter.hpp"

// Passes what has all of its behaviors and filters.
class CIncludeAllCollisionFilter : public ICollisionFilter {
public:
  CIncludeAllCollisionFilter(const CCollisionBehaviorList& behaviors);
  CIncludeAllCollisionFilter(const CCollisionBehaviorList& behaviors, const CCollisionFilterList& filters);
  CIncludeAllCollisionFilter(const CCollisionFilterList& filters);
  CIncludeAllCollisionFilter(CInputStream& in);
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;

private:
  CCollisionBehaviorList mBehaviors;
  CCollisionFilterList mFilters;
};
CHECK_SIZEOF(CIncludeAllCollisionFilter, 0x10);
