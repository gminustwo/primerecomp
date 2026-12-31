#include "Collision/CExcludeCollisionFilter.hpp"

#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('E', 'X', 'C', 'L');

CExcludeCollisionFilter::CExcludeCollisionFilter(const CCollisionBehaviorList& behaviors)
: mBehaviors(behaviors), mFilters(0) {}

CExcludeCollisionFilter::CExcludeCollisionFilter(const CCollisionBehaviorList& behaviors, const CCollisionFilterList& filters)
: mBehaviors(behaviors), mFilters(filters) {}

CExcludeCollisionFilter::CExcludeCollisionFilter(const CCollisionFilterList& filters)
: mBehaviors(0), mFilters(filters) {}

CExcludeCollisionFilter::CExcludeCollisionFilter(CInputStream& in) : mBehaviors(in), mFilters(in) {}

bool CExcludeCollisionFilter::Passes(const CCollidableObject&, const CCollisionMaterial& material) const {
  return (material.GetBehaviors() & mBehaviors.GetValue()) == 0 && (material.GetFilters() & mFilters.GetValue()) == 0;
}

bool CExcludeCollisionFilter::SurfaceCollisionPasses(const CCollidableObject&, const CCollisionMaterial& material,
                                                     const CUnitVector3f&) const {
  return (material.GetBehaviors() & mBehaviors.GetValue()) == 0 && (material.GetFilters() & mFilters.GetValue()) == 0;
}

void CExcludeCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mBehaviors.PutTo(out);
  mFilters.PutTo(out);
}
