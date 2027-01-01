#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

// Passes what one of its filters passes.
class COrCollisionFilter : public ICollisionFilter {
public:
  COrCollisionFilter(const rstl::rc_ptr< ICollisionFilter >& first, const rstl::rc_ptr< ICollisionFilter >& second);
  ~COrCollisionFilter() override;
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;

private:
  rstl::rc_ptr< ICollisionFilter > mFirst;
  rstl::rc_ptr< ICollisionFilter > mSecond;
};
CHECK_SIZEOF(COrCollisionFilter, 0x28);
