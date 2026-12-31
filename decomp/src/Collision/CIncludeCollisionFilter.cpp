#include "Collision/CIncludeCollisionFilter.hpp"

#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('I', 'N', 'C', 'L');

CIncludeCollisionFilter::CIncludeCollisionFilter(const CCollisionBehaviorList& behaviors)
: mBehaviors(behaviors), mFilters(0) {}

CIncludeCollisionFilter::CIncludeCollisionFilter(const CCollisionBehaviorList& behaviors,
                                                 const CCollisionFilterList& filters)
: mBehaviors(behaviors), mFilters(filters) {}

CIncludeCollisionFilter::CIncludeCollisionFilter(const CCollisionFilterList& filters)
: mBehaviors(0), mFilters(filters) {}

CIncludeCollisionFilter::CIncludeCollisionFilter(CInputStream& in)
: mBehaviors(in), mFilters(in) {}

bool CIncludeCollisionFilter::Passes(const CCollidableObject&,
                                     const CCollisionMaterial& material) const {
  return (material.GetBehaviors() & mBehaviors.GetValue()) != 0 ||
         (material.GetFilters() & mFilters.GetValue()) != 0;
}

bool CIncludeCollisionFilter::SurfaceCollisionPasses(const CCollidableObject&,
                                                     const CCollisionMaterial& material,
                                                     const CUnitVector3f&) const {
  return (material.GetBehaviors() & mBehaviors.GetValue()) != 0 ||
         (material.GetFilters() & mFilters.GetValue()) != 0;
}

void CIncludeCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mBehaviors.PutTo(out);
  mFilters.PutTo(out);
}
