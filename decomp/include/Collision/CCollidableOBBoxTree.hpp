#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"

// The triangles of a model of the game's files, or of a copy that was scaled.
class CCollidableOBBoxTree : public CCollidableObject {
public:
  CCollidableOBBoxTree(const TUniqueId& scriptObjectId,
                       const rstl::optional_object< TLockedToken< COBBoxCollisionTree > >& token,
                       const rstl::rc_ptr< COBBoxCollisionTree >& tree);
  ~CCollidableOBBoxTree() override;
  CAABox GetTransformedAABox(const CTransform4f& xf) const override;
  CAABox GetAABox() const override;
  bool CanBoundsRotate() const override;
  EObjectType GetObjectType() const override;
  NCollisionRayCast::ERayResult RayCast(const CTransform4f& xf, const CFixedLengthRay& ray,
                                        const ICollisionFilter& filter, NCollisionRayCast::EBackfacingTris backfacing,
                                        float& distance, CUnitVector3f& normal,
                                        CCollisionMaterial& material) const override;
  const COBBoxCollisionTree* GetOBBoxCollisionTree() const; // whether it's a pointer is a guess

  static rstl::single_ptr< CCollidableOBBoxTree >
  BuildCollidableOBBoxTree(TUniqueId scriptObjectId, const TLockedToken< COBBoxCollisionTree >& token);
  static rstl::single_ptr< CCollidableOBBoxTree >
  BuildCollidableOBBoxTree(TUniqueId scriptObjectId, const rstl::rc_ptr< COBBoxCollisionTree >& tree);

  static bool AABox_OBBoxTree(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                              const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
  static bool Sphere_OBBoxTree(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                               const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);

private:
  // The name is a guess: always inlined.
  inline const COBBoxCollisionTree* GetTree() const { return mToken.valid() ? **mToken : mTree.get(); }

  rstl::optional_object< TLockedToken< COBBoxCollisionTree > > mToken;
  rstl::rc_ptr< COBBoxCollisionTree > mTree;
};
CHECK_SIZEOF(CCollidableOBBoxTree, 0x50);
