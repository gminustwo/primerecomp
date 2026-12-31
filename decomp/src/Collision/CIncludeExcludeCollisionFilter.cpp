#include "Collision/CIncludeExcludeCollisionFilter.hpp"

#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('I', 'E', 'C', 'L');

CIncludeExcludeCollisionFilter::CIncludeExcludeCollisionFilter(const CIncludeCollisionFilter& include,
                                                               const CExcludeCollisionFilter& exclude)
: mInclude(include), mExclude(exclude) {}

// Its filters' types come before them in a stream, and aren't looked at.
CIncludeExcludeCollisionFilter::CIncludeExcludeCollisionFilter(CInputStream& in)
: mInclude((CFourCC(in), in)), mExclude((CFourCC(in), in)) {}

bool CIncludeExcludeCollisionFilter::Passes(const CCollidableObject& object, const CCollisionMaterial& material) const {
  return mInclude.Passes(object, material) && mExclude.Passes(object, material);
}

bool CIncludeExcludeCollisionFilter::SurfaceCollisionPasses(const CCollidableObject& object,
                                                            const CCollisionMaterial& material,
                                                            const CUnitVector3f& normal) const {
  return mInclude.SurfaceCollisionPasses(object, material, normal) &&
         mExclude.SurfaceCollisionPasses(object, material, normal);
}

void CIncludeExcludeCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mInclude.PutTo(out);
  mExclude.PutTo(out);
}
