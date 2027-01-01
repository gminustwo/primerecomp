#include "Collision/CAndCollisionFilter.hpp"

#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('A', 'N', 'D', 'F');

CAndCollisionFilter::CAndCollisionFilter(const rstl::rc_ptr< ICollisionFilter >& first,
                                         const rstl::rc_ptr< ICollisionFilter >& second)
: mFirst(first), mSecond(second) {}

CAndCollisionFilter::~CAndCollisionFilter() {}

bool CAndCollisionFilter::Passes(const CCollidableObject& object, const CCollisionMaterial& material) const {
  return mFirst->Passes(object, material) && mSecond->Passes(object, material);
}

bool CAndCollisionFilter::SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                                                 const CUnitVector3f& normal) const {
  return mFirst->SurfaceCollisionPasses(object, material, normal) &&
         mSecond->SurfaceCollisionPasses(object, material, normal);
}

void CAndCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mFirst->PutTo(out);
  mSecond->PutTo(out);
}
