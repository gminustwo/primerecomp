#include "Collision/COrientationCollisionFilter.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

using namespace NCollisionMaterial;

static const CFourCC kType('S', 'U', 'R', 'F');

COrientationCollisionFilter::COrientationCollisionFilter(uint orientations) : mOrientations(orientations) {}

COrientationCollisionFilter::COrientationCollisionFilter(CInputStream& in) : mOrientations(in.ReadUint32()) {}

bool COrientationCollisionFilter::Passes(const CCollidableObject&, const CCollisionMaterial& material) const {
  return ((mOrientations & kO_Floor) != 0 && material.GetOrientation() == kCO_Floor) ||
         ((mOrientations & kO_Wall) != 0 && material.GetOrientation() == kCO_Wall) ||
         ((mOrientations & kO_Ceiling) != 0 && material.GetOrientation() == kCO_Ceiling) ||
         material.GetOrientation() == kCO_None || material.GetOrientation() == kCO_Any;
}

bool COrientationCollisionFilter::SurfaceCollisionPasses(const CCollidableObject&, const CCollisionMaterial& material,
                                                         const CUnitVector3f& normal) const {
  return ((mOrientations & kO_Floor) != 0 && NCollisionUtils::is_floor(material, normal)) ||
         ((mOrientations & kO_Wall) != 0 && NCollisionUtils::is_wall(material, normal)) ||
         ((mOrientations & kO_Ceiling) != 0 && NCollisionUtils::is_ceiling(material, normal));
}

void COrientationCollisionFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  out.WriteUint32(mOrientations);
}
