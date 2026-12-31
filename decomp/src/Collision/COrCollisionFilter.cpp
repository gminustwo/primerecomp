#include "Collision/COrCollisionFilter.hpp"

#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('O', 'R', 'F', 'I');

COrCollisionFilter::COrCollisionFilter(const rstl::rc_ptr< ICollisionFilter >& first,
                                       const rstl::rc_ptr< ICollisionFilter >& second)
: mFirst(first), mSecond(second) {}

COrCollisionFilter::~COrCollisionFilter() {}

bool COrCollisionFilter::Passes(const CCollidableObject& object, const CCollisionMaterial& material) const {
  return mFirst->Passes(object, material) || mSecond->Passes(object, material);
}

bool COrCollisionFilter::SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                                                const CUnitVector3f& normal) const {
  return mFirst->SurfaceCollisionPasses(object, material, normal) ||
         mSecond->SurfaceCollisionPasses(object, material, normal);
}

void COrCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mFirst->PutTo(out);
  mSecond->PutTo(out);
}
