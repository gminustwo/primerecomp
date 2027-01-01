#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"

static const CFourCC kType('I', 'N', 'C', '1');

static CIncludeCollisionFilter BuildPositive(const CMaterialListMP1& list) {
  const CCollisionMaterial material = NGamePhysicsUtilsMP1::TranslatePositiveMP1Material(list);
  return CIncludeCollisionFilter(material.GetBehaviorList(), material.GetFilterList());
}

static CExcludeSomeCollisionFilter BuildNegative(const CMaterialListMP1& list) {
  const CCollisionMaterial material = NGamePhysicsUtilsMP1::TranslateNegativeMP1Material(list);
  return CExcludeSomeCollisionFilter(material.GetBehaviorList(), material.GetFilterList());
}

CIncludeCollisionFilterMP1::CIncludeCollisionFilterMP1(const CMaterialListMP1& list)
: mPositive(BuildPositive(list)), mNegative(BuildNegative(list)), mOrientation(list) {}

CIncludeCollisionFilterMP1::CIncludeCollisionFilterMP1(CInputStream& in) : mPositive(in), mNegative(in), mOrientation(in) {}

bool CIncludeCollisionFilterMP1::Passes(const CCollidableObject& object, const CCollisionMaterial& material) const {
  return mPositive.Passes(object, material) || mNegative.Passes(object, material) ||
         mOrientation.Passes(object, material);
}

bool CIncludeCollisionFilterMP1::SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                                                        const CUnitVector3f& normal) const {
  return mPositive.SurfaceCollisionPasses(object, material, normal) ||
         mNegative.SurfaceCollisionPasses(object, material, normal) ||
         mOrientation.SurfaceCollisionPasses(object, material, normal);
}

void CIncludeCollisionFilterMP1::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mPositive.PutTo(out);
  mNegative.PutTo(out);
  mOrientation.PutTo(out);
}
