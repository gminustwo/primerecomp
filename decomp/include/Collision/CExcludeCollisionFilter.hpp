#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/ICollisionFilter.hpp"

// Passes what has none of its behaviors and filters.
class CExcludeCollisionFilter : public ICollisionFilter {
public:
  CExcludeCollisionFilter(const CCollisionBehaviorList& behaviors);
  CExcludeCollisionFilter(const CCollisionBehaviorList& behaviors,
                          const CCollisionFilterList& filters);
  CExcludeCollisionFilter(const CCollisionFilterList& filters);
  CExcludeCollisionFilter(CInputStream& in);
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;
  inline const CCollisionFilterList& GetFilters() const { return mFilters; }

private:
  CCollisionBehaviorList mBehaviors;
  CCollisionFilterList mFilters;
};
CHECK_SIZEOF(CExcludeCollisionFilter, 0x10);
