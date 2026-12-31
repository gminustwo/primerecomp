#pragma once

#include "Collision/CCollisionTriangle.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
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

// Goes through the surfaces in a box that small creatures can walk on: each triangle of a room's collision, the side
// of a box that faces the point, and spheres. A simpler CTerrainSurfaceIterator, which has the same functions.
class CWallCrawlerSurfaceIteratorMP1 {
public:
  CWallCrawlerSurfaceIteratorMP1(const NPhysicsTypes::CPhysicsNearList& nearList, const CAABox& box,
                                 const CVector3f& point);

  void Reset();
  void Reset(const CVector3f& point);
  bool NextSurface(const CStateManager& mgr);

  // The names of the inline functions are guesses.
  inline const CPlane& GetPlane() const { return mPlane; }
  // Only a tree has one.
  inline const rstl::optional_object< CCollisionTriangle >& GetTriangle() const { return mTriangle; }

private:
  bool NextSubSurface(const CStateManager& mgr);
  bool NextAABoxSurface(const CCollidableAABox& box, const CTransform4f& xf);
  bool NextAABoxTreeSurface(const CCollidableAABoxTree& tree, const CTransform4f& xf, const CPhysicsObject& object);
  bool NextOBBoxTreeSurface(const CCollidableOBBoxTree& tree, const CTransform4f& xf, const CPhysicsObject& object);
  bool NextSphereSurface(const CCollidableSphere& sphere, const CTransform4f& xf);
  bool NextOBBoxSurface(const CCollidableOBBox& box, const CTransform4f& xf);
  inline void ResetSubSurface() {
    mLeaf = -1;
    mSubSurface = -1;
    mLeaves.clear();
    mTransform.clear();
  }

  NPhysicsTypes::CPhysicsNearList mNearList;
  CAABox mBox;
  CVector3f mPoint;
  const TPhysicsObjectId* mObject;
  CPlane mPlane;
  TUniqueId mScriptObjectId;
  TPhysicsObjectId mPhysicsObjectId;
  rstl::optional_object< CCollisionTriangle > mTriangle;
  rstl::optional_object< CTransform4f > mTransform; // the object's
  int mLeaf;                                        // of a tree's leaves in the box
  int mSubSurface;                                  // a leaf's triangle; 0 after a shape without a tree
  rstl::reserved_vector< int, 256 > mLeaves;

  friend struct SWallCrawlerSurfaceIteratorMP1Layout;
};
CHECK_SIZEOF(CWallCrawlerSurfaceIteratorMP1, 0x6c8);

struct SWallCrawlerSurfaceIteratorMP1Layout {
  CHECK_OFFSETOF(CWallCrawlerSurfaceIteratorMP1, mObject, 0x228);
  CHECK_OFFSETOF(CWallCrawlerSurfaceIteratorMP1, mTriangle, 0x248);
  CHECK_OFFSETOF(CWallCrawlerSurfaceIteratorMP1, mTransform, 0x284);
  CHECK_OFFSETOF(CWallCrawlerSurfaceIteratorMP1, mLeaves, 0x2c0);
};
