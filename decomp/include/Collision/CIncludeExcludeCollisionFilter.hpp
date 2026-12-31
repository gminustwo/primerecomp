#pragma once

#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"

// Passes what both of its filters pass.
class CIncludeExcludeCollisionFilter : public ICollisionFilter {
public:
  CIncludeExcludeCollisionFilter(const CIncludeCollisionFilter& include,
                                 const CExcludeCollisionFilter& exclude);
  CIncludeExcludeCollisionFilter(CInputStream& in);
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;
  inline const CIncludeCollisionFilter& GetInclude() const { return mInclude; }
  inline const CExcludeCollisionFilter& GetExclude() const { return mExclude; }

private:
  CIncludeCollisionFilter mInclude;
  CExcludeCollisionFilter mExclude;
};
CHECK_SIZEOF(CIncludeExcludeCollisionFilter, 0x28);
