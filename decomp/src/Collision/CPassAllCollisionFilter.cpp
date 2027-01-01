#include "Collision/CPassAllCollisionFilter.hpp"

#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('P', 'A', 'L', 'L');

bool CPassAllCollisionFilter::Passes(const CCollidableObject&, const CCollisionMaterial&) const { return true; }

bool CPassAllCollisionFilter::SurfaceCollisionPasses(const CCollidableObject&, const CCollisionMaterial&,
                                                     const CUnitVector3f&) const {
  return true;
}

void CPassAllCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
}
