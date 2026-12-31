#include "Collision/CCollidableAABoxTree.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/NCollidableBoxTree.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"

CCollidableAABoxTree::CCollidableAABoxTree(
    TUniqueId scriptObjectId, const rstl::optional_object< TLockedToken< CAABoxCollisionTree > >& token,
    const rstl::rc_ptr< CAABoxCollisionTree >& tree)
: CCollidableObject(scriptObjectId, CCollisionMaterial::DefaultCollisionMaterial()), mToken(token), mTree(tree) {}

rstl::single_ptr< CCollidableAABoxTree >
CCollidableAABoxTree::BuildCollidableAABoxTree(TUniqueId scriptObjectId,
                                               const TLockedToken< CAABoxCollisionTree >& token) {
  const rstl::optional_object< TLockedToken< CAABoxCollisionTree > > optionalToken(token);
  const rstl::rc_ptr< CAABoxCollisionTree > tree;
  return rstl::single_ptr< CCollidableAABoxTree >(NEW CCollidableAABoxTree(scriptObjectId, optionalToken, tree));
}

rstl::single_ptr< CCollidableAABoxTree >
CCollidableAABoxTree::BuildCollidableAABoxTree(TUniqueId scriptObjectId,
                                               const rstl::rc_ptr< CAABoxCollisionTree >& tree) {
  const rstl::optional_object< TLockedToken< CAABoxCollisionTree > > token;
  return rstl::single_ptr< CCollidableAABoxTree >(NEW CCollidableAABoxTree(scriptObjectId, token, tree));
}

CAABox CCollidableAABoxTree::GetTransformedAABox(const CTransform4f& xf) const {
  return GetAABox().GetTransformedAABox(xf);
}

CAABox CCollidableAABoxTree::GetAABox() const { return GetTree()->GetNode(0).GetBox(); }

const CAABoxCollisionTree& CCollidableAABoxTree::GetAABoxCollisionTree() const { return *GetTree(); }

bool CCollidableAABoxTree::CanBoundsRotate() const { return true; }

CCollidableObject::EObjectType CCollidableAABoxTree::GetObjectType() const { return kOT_AABoxTree; }

NCollisionRayCast::ERayResult CCollidableAABoxTree::RayCast(
    const CTransform4f& xf, const CFixedLengthRay& ray, const ICollisionFilter& filter,
    NCollisionRayCast::EBackfacingTris backfacing, float& distance, CUnitVector3f& normal,
    CCollisionMaterial& material) const {
  float hitDistance = distance;
  CUnitVector3f hitNormal(0.f, 1.f, 0.f);
  CCollisionMaterial hitMaterial = CCollisionMaterial::DefaultCollisionMaterial();
  const NCollisionRayCast::ERayResult result = NCollisionRayCast::AABoxCollisionTree(
      ray, *this, *GetTree(), xf, filter, backfacing, hitNormal, hitDistance, hitMaterial);
  if (result != NCollisionRayCast::kRR_Miss) {
    distance = hitDistance;
    material = hitMaterial;
    normal = hitNormal;
  }
  return result;
}

bool CCollidableAABoxTree::AABox_AABoxTree(const CCollidableObject& a, const CTransform4f& xfA,
                                           const CCollidableObject& b, const CTransform4f& xfB,
                                           const ICollisionFilter& filter, CCollisionInfoList& list) {
  const CAABox box = a.GetTransformedAABox(xfA);
  const CAABoxCollisionTree& tree = *static_cast< const CCollidableAABoxTree& >(b).GetTree();
  CCollisionInfo info;
  const NCollidableBoxTree::STreeDataWithCollisionInfo< CAABox, CAABoxCollisionTree > data = {
      box, box, filter, tree, xfB, a, b, list, info};
  if (!NCollidableBoxTree::iterative_collide_boxtree(data)) {
    return false;
  }
  list.AddCollisionInfo(info);
  return true;
}

bool CCollidableAABoxTree::Sphere_AABoxTree(const CCollidableObject& a, const CTransform4f& xfA,
                                            const CCollidableObject& b, const CTransform4f& xfB,
                                            const ICollisionFilter& filter, CCollisionInfoList& list) {
  const CSphere sphere = static_cast< const CCollidableSphere& >(a).GetTransformedSphere(xfA);
  const CAABoxCollisionTree& tree = *static_cast< const CCollidableAABoxTree& >(b).GetTree();
  CCollisionInfo info;
  const CAABox bounds = sphere.CalculateAABox();
  const NCollidableBoxTree::STreeDataWithCollisionInfo< CSphere, CAABoxCollisionTree > data = {
      sphere, bounds, filter, tree, xfB, a, b, list, info};
  if (!NCollidableBoxTree::iterative_collide_boxtree(data)) {
    return false;
  }
  list.AddCollisionInfo(info);
  return true;
}

CCollidableAABoxTree::~CCollidableAABoxTree() {}

// Named here too because the checker reads no function bodies.
template bool NCollidableBoxTree::iterative_collide_boxtree(
    const STreeDataWithCollisionInfo< CAABox, CAABoxCollisionTree >&);
template bool NCollidableBoxTree::iterative_collide_boxtree(
    const STreeDataWithCollisionInfo< CSphere, CAABoxCollisionTree >&);
