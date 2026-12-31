#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

// Passes what both of its filters pass.
class CAndCollisionFilter : public ICollisionFilter {
public:
  CAndCollisionFilter(const rstl::rc_ptr< ICollisionFilter >& first, const rstl::rc_ptr< ICollisionFilter >& second);
  ~CAndCollisionFilter() override;
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;

private:
  rstl::rc_ptr< ICollisionFilter > mFirst;
  rstl::rc_ptr< ICollisionFilter > mSecond;
};
CHECK_SIZEOF(CAndCollisionFilter, 0x28);
