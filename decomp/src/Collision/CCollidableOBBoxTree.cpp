#include "Collision/CCollidableOBBoxTree.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/NCollidableBoxTree.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"

CCollidableOBBoxTree::CCollidableOBBoxTree(
    const TUniqueId& scriptObjectId, const rstl::optional_object< TLockedToken< COBBoxCollisionTree > >& token,
    const rstl::rc_ptr< COBBoxCollisionTree >& tree)
: CCollidableObject(scriptObjectId, CCollisionMaterial::DefaultCollisionMaterial()), mToken(token), mTree(tree) {}

rstl::single_ptr< CCollidableOBBoxTree >
CCollidableOBBoxTree::BuildCollidableOBBoxTree(TUniqueId scriptObjectId,
                                               const TLockedToken< COBBoxCollisionTree >& token) {
  const rstl::optional_object< TLockedToken< COBBoxCollisionTree > > optionalToken(token);
  const rstl::rc_ptr< COBBoxCollisionTree > tree;
  return rstl::single_ptr< CCollidableOBBoxTree >(NEW CCollidableOBBoxTree(scriptObjectId, optionalToken, tree));
}

rstl::single_ptr< CCollidableOBBoxTree >
CCollidableOBBoxTree::BuildCollidableOBBoxTree(TUniqueId scriptObjectId,
                                               const rstl::rc_ptr< COBBoxCollisionTree >& tree) {
  const rstl::optional_object< TLockedToken< COBBoxCollisionTree > > token;
  return rstl::single_ptr< CCollidableOBBoxTree >(NEW CCollidableOBBoxTree(scriptObjectId, token, tree));
}

CAABox CCollidableOBBoxTree::GetTransformedAABox(const CTransform4f& xf) const {
  return GetTree()->GetBounds().GetTransformedAABox(xf);
}

const COBBoxCollisionTree* CCollidableOBBoxTree::GetOBBoxCollisionTree() const { return GetTree(); }

CAABox CCollidableOBBoxTree::GetAABox() const { return GetTree()->GetBounds(); }

bool CCollidableOBBoxTree::CanBoundsRotate() const { return true; }

CCollidableObject::EObjectType CCollidableOBBoxTree::GetObjectType() const { return kOT_OBBoxTree; }

NCollisionRayCast::ERayResult CCollidableOBBoxTree::RayCast(
    const CTransform4f& xf, const CFixedLengthRay& ray, const ICollisionFilter& filter,
    NCollisionRayCast::EBackfacingTris backfacing, float& distance, CUnitVector3f& normal,
    CCollisionMaterial& material) const {
  float hitDistance = distance;
  CUnitVector3f hitNormal(0.f, 1.f, 0.f);
  CCollisionMaterial hitMaterial = CCollisionMaterial::DefaultCollisionMaterial();
  const NCollisionRayCast::ERayResult result = NCollisionRayCast::OBBoxCollisionTree(
      ray, *this, *GetTree(), xf, filter, backfacing, hitNormal, hitDistance, hitMaterial);
  if (result != NCollisionRayCast::kRR_Miss) {
    distance = hitDistance;
    material = hitMaterial;
    normal = hitNormal;
  }
  return result;
}

bool CCollidableOBBoxTree::AABox_OBBoxTree(const CCollidableObject& a, const CTransform4f& xfA,
                                           const CCollidableObject& b, const CTransform4f& xfB,
                                           const ICollisionFilter& filter, CCollisionInfoList& list) {
  const CAABox box = a.GetTransformedAABox(xfA);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetTree();
  CCollisionInfo info;
  const NCollidableBoxTree::STreeDataWithCollisionInfo< CAABox, COBBoxCollisionTree > data = {
      box, box, filter, tree, xfB, a, b, list, info};
  if (!NCollidableBoxTree::iterative_collide_boxtree(data)) {
    return false;
  }
  list.AddCollisionInfo(info);
  return true;
}

bool CCollidableOBBoxTree::Sphere_OBBoxTree(const CCollidableObject& a, const CTransform4f& xfA,
                                            const CCollidableObject& b, const CTransform4f& xfB,
                                            const ICollisionFilter& filter, CCollisionInfoList& list) {
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const COBBoxCollisionTree& tree = *static_cast< const CCollidableOBBoxTree& >(b).GetTree();
  CCollisionInfo info;
  const CAABox bounds = sphere.CalculateAABox();
  const NCollidableBoxTree::STreeDataWithCollisionInfo< CSphere, COBBoxCollisionTree > data = {
      sphere, bounds, filter, tree, xfB, a, b, list, info};
  if (!NCollidableBoxTree::iterative_collide_boxtree(data)) {
    return false;
  }
  list.AddCollisionInfo(info);
  return true;
}

CCollidableOBBoxTree::~CCollidableOBBoxTree() {}

// Named here too because the checker reads no function bodies.
template bool NCollidableBoxTree::iterative_collide_boxtree(
    const STreeDataWithCollisionInfo< CAABox, COBBoxCollisionTree >&);
template bool NCollidableBoxTree::iterative_collide_boxtree(
    const STreeDataWithCollisionInfo< CSphere, COBBoxCollisionTree >&);
