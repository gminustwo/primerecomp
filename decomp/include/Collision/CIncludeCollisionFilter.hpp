#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/ICollisionFilter.hpp"

// Passes what has any of its behaviors or filters.
class CIncludeCollisionFilter : public ICollisionFilter {
public:
  CIncludeCollisionFilter(const CCollisionBehaviorList& behaviors);
  CIncludeCollisionFilter(const CCollisionBehaviorList& behaviors,
                          const CCollisionFilterList& filters);
  CIncludeCollisionFilter(const CCollisionFilterList& filters);
  CIncludeCollisionFilter(CInputStream& in);
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;
  inline const CCollisionFilterList& GetFilters() const { return mFilters; }
  inline CCollisionFilterList& Filters() { return mFilters; }

private:
  CCollisionBehaviorList mBehaviors;
  CCollisionFilterList mFilters;
};
CHECK_SIZEOF(CIncludeCollisionFilter, 0x10);
