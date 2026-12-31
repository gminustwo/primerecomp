#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"

static const CFourCC kType('E', 'X', 'C', '1');

static CExcludeCollisionFilter BuildPositive(const CMaterialListMP1& list) {
  const CCollisionMaterial material = NGamePhysicsUtilsMP1::TranslatePositiveMP1Material(list);
  return CExcludeCollisionFilter(material.GetBehaviorList(), material.GetFilterList());
}

static CIncludeAllCollisionFilter BuildNegative(const CMaterialListMP1& list) {
  const CCollisionMaterial material = NGamePhysicsUtilsMP1::TranslateNegativeMP1Material(list);
  return CIncludeAllCollisionFilter(material.GetBehaviorList(), material.GetFilterList());
}

CExcludeCollisionFilterMP1::CExcludeCollisionFilterMP1(const CMaterialListMP1& list)
: mPositive(BuildPositive(list)), mNegative(BuildNegative(list)), mOrientation(list) {}

CExcludeCollisionFilterMP1::CExcludeCollisionFilterMP1(CInputStream& in) : mPositive(in), mNegative(in), mOrientation(in) {}

bool CExcludeCollisionFilterMP1::Passes(const CCollidableObject& object, const CCollisionMaterial& material) const {
  return mPositive.Passes(object, material) && mNegative.Passes(object, material) &&
         !mOrientation.Passes(object, material);
}

bool CExcludeCollisionFilterMP1::SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                                                        const CUnitVector3f& normal) const {
  return mPositive.SurfaceCollisionPasses(object, material, normal) &&
         mNegative.SurfaceCollisionPasses(object, material, normal) &&
         !mOrientation.SurfaceCollisionPasses(object, material, normal);
}

void CExcludeCollisionFilterMP1::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mPositive.PutTo(out);
  mNegative.PutTo(out);
  mOrientation.PutTo(out);
}
