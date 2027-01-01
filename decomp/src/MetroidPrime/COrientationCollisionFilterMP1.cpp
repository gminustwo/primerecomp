#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"

using namespace NCollisionMaterial;

static const CFourCC kType('O', 'R', 'I', '1');

COrientationCollisionFilterMP1::COrientationCollisionFilterMP1(const CMaterialListMP1& list)
: mFilter(NGamePhysicsUtilsMP1::TranslateMP1OrientationFlags(list)) {}

COrientationCollisionFilterMP1::COrientationCollisionFilterMP1(CInputStream& in) : mFilter(in) {}

bool COrientationCollisionFilterMP1::Passes(const CCollidableObject& object, const CCollisionMaterial& material) const {
  if (material.GetOrientation() == kCO_None || material.GetOrientation() == kCO_Any) {
    return false;
  }
  return mFilter.Passes(object, material);
}

bool COrientationCollisionFilterMP1::SurfaceCollisionPasses(const CCollidableObject& object,
                                                            const CCollisionMaterial& material,
                                                            const CUnitVector3f& normal) const {
  return mFilter.SurfaceCollisionPasses(object, material, normal);
}

void COrientationCollisionFilterMP1::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mFilter.PutTo(out);
}
