#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CCollisionTriangle.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CCollidableAABox;
class CCollidableAABoxTree;
class CCollidableOBBox;
class CCollidableOBBoxTree;
class CCollidableSphere;
class CPhysicsObject;
class CStateManager;
class CTransform4f;

// Goes through the surfaces in a box: each triangle of a room's collision, each side of a box, and spheres. The
// functions' names are the game's, except for the getters, which it inlines.
class CTerrainSurfaceIterator {
public:
  CTerrainSurfaceIterator(const NPhysicsTypes::CPhysicsNearList& nearList, const CAABox& box,
                          const CVector3f& point);

  void Reset();
  void Reset(const CVector3f& point);
  bool NextSurface(const CStateManager& mgr);

  // From the point to the surface.
  inline float GetSquareDistance() const { return mSquareDistance; }
  inline const CPlane& GetPlane() const { return mPlane; }
  inline const CUnitVector3f& GetNormal() const { return mPlane.GetNormal(); }
  inline const CCollisionMaterial& GetMaterial() const { return mMaterial; }
  inline TUniqueId GetScriptObjectId() const { return mScriptObjectId; }
  inline TPhysicsObjectId GetPhysicsObjectId() const { return mPhysicsObjectId; }
  // Only a tree has one.
  inline const rstl::optional_object< CCollisionTriangle >& GetTriangle() const { return mTriangle; }

private:
  bool NextSubSurface(const CStateManager& mgr);
  bool NextAABoxSurface(const CCollidableAABox& box, const CTransform4f& xf);
  bool NextAABoxTreeSurface(const CCollidableAABoxTree& tree, const CTransform4f& xf,
                            const CPhysicsObject& object);
  bool NextOBBoxTreeSurface(const CCollidableOBBoxTree& tree, const CTransform4f& xf,
                            const CPhysicsObject& object);
  bool NextSphereSurface(const CCollidableSphere& sphere, const CTransform4f& xf);
  bool NextOBBoxSurface(const CCollidableOBBox& box, const CTransform4f& xf);

  NPhysicsTypes::CPhysicsNearList mNearList;
  CAABox mBox;
  CVector3f mPoint;
  const TPhysicsObjectId* mObject;
  float mSquareDistance;
  CPlane mPlane;
  CCollisionMaterial mMaterial;
  TUniqueId mScriptObjectId;
  TPhysicsObjectId mPhysicsObjectId;
  rstl::optional_object< CCollisionTriangle > mTriangle;
  int mLeaf;       // of a tree's leaves in the box
  int mSubSurface; // a leaf's triangle or a box's side
  rstl::reserved_vector< int, 256 > mLeaves;

  friend struct STerrainSurfaceIteratorLayout;
};
CHECK_SIZEOF(CTerrainSurfaceIterator, 0x6a8);

struct STerrainSurfaceIteratorLayout {
  CHECK_OFFSETOF(CTerrainSurfaceIterator, mObject, 0x228);
  CHECK_OFFSETOF(CTerrainSurfaceIterator, mMaterial, 0x244);
  CHECK_OFFSETOF(CTerrainSurfaceIterator, mTriangle, 0x260);
  CHECK_OFFSETOF(CTerrainSurfaceIterator, mLeaves, 0x2a4);
};
