#include "Collision/CIncludeAllCollisionFilter.hpp"

#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('I', 'N', 'C', 'A');

CIncludeAllCollisionFilter::CIncludeAllCollisionFilter(const CCollisionBehaviorList& behaviors)
: mBehaviors(behaviors), mFilters(0) {}

CIncludeAllCollisionFilter::CIncludeAllCollisionFilter(const CCollisionBehaviorList& behaviors, const CCollisionFilterList& filters)
: mBehaviors(behaviors), mFilters(filters) {}

CIncludeAllCollisionFilter::CIncludeAllCollisionFilter(const CCollisionFilterList& filters)
: mBehaviors(0), mFilters(filters) {}

CIncludeAllCollisionFilter::CIncludeAllCollisionFilter(CInputStream& in) : mBehaviors(in), mFilters(in) {}

bool CIncludeAllCollisionFilter::Passes(const CCollidableObject&, const CCollisionMaterial& material) const {
  return (mBehaviors.GetValue() & ~material.GetBehaviors()) == 0 && (mFilters.GetValue() & ~material.GetFilters()) == 0;
}

bool CIncludeAllCollisionFilter::SurfaceCollisionPasses(const CCollidableObject&, const CCollisionMaterial& material,
                                                        const CUnitVector3f&) const {
  return (mBehaviors.GetValue() & ~material.GetBehaviors()) == 0 && (mFilters.GetValue() & ~material.GetFilters()) == 0;
}

void CIncludeAllCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mBehaviors.PutTo(out);
  mFilters.PutTo(out);
}
