#include "Collision/CExcludeSomeCollisionFilter.hpp"

#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('E', 'X', 'C', 'S');

CExcludeSomeCollisionFilter::CExcludeSomeCollisionFilter(const CCollisionBehaviorList& behaviors)
: mBehaviors(behaviors), mFilters(0) {}

CExcludeSomeCollisionFilter::CExcludeSomeCollisionFilter(const CCollisionBehaviorList& behaviors, const CCollisionFilterList& filters)
: mBehaviors(behaviors), mFilters(filters) {}

CExcludeSomeCollisionFilter::CExcludeSomeCollisionFilter(const CCollisionFilterList& filters)
: mBehaviors(0), mFilters(filters) {}

CExcludeSomeCollisionFilter::CExcludeSomeCollisionFilter(CInputStream& in) : mBehaviors(in), mFilters(in) {}

bool CExcludeSomeCollisionFilter::Passes(const CCollidableObject&, const CCollisionMaterial& material) const {
  return (mBehaviors.GetValue() & ~material.GetBehaviors()) != 0 || (mFilters.GetValue() & ~material.GetFilters()) != 0;
}

bool CExcludeSomeCollisionFilter::SurfaceCollisionPasses(const CCollidableObject&, const CCollisionMaterial& material,
                                                         const CUnitVector3f&) const {
  return (mBehaviors.GetValue() & ~material.GetBehaviors()) != 0 || (mFilters.GetValue() & ~material.GetFilters()) != 0;
}

void CExcludeSomeCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mBehaviors.PutTo(out);
  mFilters.PutTo(out);
}
