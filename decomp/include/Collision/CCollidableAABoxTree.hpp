#pragma once

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"

class CCollisionInfoList;

// Triangles of the game's files or made by the game.
class CCollidableAABoxTree : public CCollidableObject {
public:
  CCollidableAABoxTree(TUniqueId scriptObjectId,
                       const rstl::optional_object< TLockedToken< CAABoxCollisionTree > >& token,
                       const rstl::rc_ptr< CAABoxCollisionTree >& tree);
  ~CCollidableAABoxTree() override;
  CAABox GetTransformedAABox(const CTransform4f& xf) const override;
  CAABox GetAABox() const override;
  bool CanBoundsRotate() const override;
  EObjectType GetObjectType() const override;
  NCollisionRayCast::ERayResult RayCast(const CTransform4f& xf, const CFixedLengthRay& ray,
                                        const ICollisionFilter& filter, NCollisionRayCast::EBackfacingTris backfacing,
                                        float& distance, CUnitVector3f& normal,
                                        CCollisionMaterial& material) const override;
  const CAABoxCollisionTree& GetAABoxCollisionTree() const; // whether it's a reference is a guess

  static rstl::single_ptr< CCollidableAABoxTree >
  BuildCollidableAABoxTree(TUniqueId scriptObjectId, const TLockedToken< CAABoxCollisionTree >& token);
  static rstl::single_ptr< CCollidableAABoxTree >
  BuildCollidableAABoxTree(TUniqueId scriptObjectId, const rstl::rc_ptr< CAABoxCollisionTree >& tree);

  static bool AABox_AABoxTree(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                              const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
  static bool Sphere_AABoxTree(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                               const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);

private:
  // The name is a guess: always inlined.
  inline const CAABoxCollisionTree* GetTree() const { return mToken.valid() ? **mToken : mTree.get(); }

  rstl::optional_object< TLockedToken< CAABoxCollisionTree > > mToken;
  rstl::rc_ptr< CAABoxCollisionTree > mTree;
};
CHECK_SIZEOF(CCollidableAABoxTree, 0x50);
