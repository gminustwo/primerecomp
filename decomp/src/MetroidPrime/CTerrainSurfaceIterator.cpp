#include "MetroidPrime/CTerrainSurfaceIterator.hpp"

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableAABoxTree.hpp"
#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollidableOBBoxTree.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/COBBox.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"

// The numbers of the leaves that touch the box. A tree of one leaf has just number 0.
static void find_leaves(const CAABox& box, const CAABoxCollisionTree& tree, const CAABoxCollisionTree::CTreeNode& node,
                        const CTransform4f& xf, rstl::reserved_vector< int, 256 >& leaves) {
  if (node.GetType() == CAABoxCollisionTree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CAABoxCollisionTree::CTreeNode& child = tree.GetNode(i);
      if (box.DoBoundsOverlap(child.GetBox().GetTransformedAABox(xf))) {
        if (child.GetType() == CAABoxCollisionTree::kTNT_Leaf) {
          if (leaves.size() < 256) {
            leaves.push_back(i);
          }
        } else if (child.GetType() == CAABoxCollisionTree::kTNT_Branch) {
          find_leaves(box, tree, child, xf, leaves);
        }
      }
    }
  } else if (node.GetType() == CAABoxCollisionTree::kTNT_Leaf) {
    leaves.push_back(0);
  }
}

static void find_leaves(const CAABox& box, const COBBoxCollisionTree& tree, const COBBoxCollisionTree::CTreeNode& node,
                        const CTransform4f& xf, rstl::reserved_vector< int, 256 >& leaves) {
  if (node.GetType() == COBBoxCollisionTree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const COBBoxCollisionTree::CTreeNode& child = tree.GetNode(i);
      if (COBBox(child.GetBox(), xf).IntersectsAABox(box)) {
        if (child.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
          if (leaves.size() < 256) {
            leaves.push_back(i);
          }
        } else if (child.GetType() == COBBoxCollisionTree::kTNT_Branch) {
          find_leaves(box, tree, child, xf, leaves);
        }
      }
    }
  } else if (node.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
    leaves.push_back(0);
  }
}

static inline float square(float v) { return v * v; }

// Through a point.
static inline CPlane make_plane(const CVector3f& normal, const CVector3f& point) {
  return CPlane(static_cast< const CUnitVector3f& >(normal), CVector3f::Dot(point, normal));
}

CTerrainSurfaceIterator::CTerrainSurfaceIterator(const NPhysicsTypes::CPhysicsNearList& nearList, const CAABox& box,
                                                 const CVector3f& point)
: mNearList(nearList)
, mBox(box)
, mPoint(point)
, mObject(mNearList.begin())
, mSquareDistance(0.0f)
, mPlane(make_plane(CVector3f::skUpVector, CVector3f::skZeroVector))
, mMaterial(CCollisionMaterial::DefaultCollisionMaterial())
, mScriptObjectId(kInvalidUniqueId)
, mPhysicsObjectId(kInvalidPhysicsObjectId)
, mLeaf(-1)
, mSubSurface(-1) {}

void CTerrainSurfaceIterator::Reset() {
  mObject = mNearList.begin();
  mSquareDistance = 0.0f;
  mPlane = make_plane(CVector3f::skUpVector, CVector3f::skZeroVector);
  mMaterial = CCollisionMaterial::DefaultCollisionMaterial();
  mScriptObjectId = kInvalidUniqueId;
  mPhysicsObjectId = kInvalidPhysicsObjectId;
  mTriangle.clear();
  mLeaf = -1;
  mSubSurface = -1;
  mLeaves.clear();
}

void CTerrainSurfaceIterator::Reset(const CVector3f& point) {
  Reset();
  mPoint = point;
}

bool CTerrainSurfaceIterator::NextSurface(const CStateManager& mgr) {
  mTriangle.clear();
  while (mObject != mNearList.end()) {
    if (NextSubSurface(mgr)) {
      break;
    }
    ++mObject;
    mLeaf = -1;
    mSubSurface = -1;
    mLeaves.clear();
  }
  return mObject != mNearList.end();
}

bool CTerrainSurfaceIterator::NextSubSurface(const CStateManager& mgr) {
  const CPhysicsObject* const object = mgr.PhysicsWorld()->GetPhysicsObjectById(*mObject);
  if (object == nullptr) {
    return false;
  }
  const CTransform4f xf = object->GetTransform();
  const CCollidableObject& collidable = *object->GetState().GetCollisionObject();
  bool found = false;
  switch (collidable.GetObjectType()) {
  case CCollidableObject::kOT_AABox:
    found = NextAABoxSurface(static_cast< const CCollidableAABox& >(collidable), xf);
    break;
  case CCollidableObject::kOT_Sphere:
    found = NextSphereSurface(static_cast< const CCollidableSphere& >(collidable), xf);
    break;
  case CCollidableObject::kOT_OBBox:
    found = NextOBBoxSurface(static_cast< const CCollidableOBBox& >(collidable), xf);
    break;
  case CCollidableObject::kOT_AABoxTree:
    found = NextAABoxTreeSurface(static_cast< const CCollidableAABoxTree& >(collidable), xf, *object);
    break;
  case CCollidableObject::kOT_OBBoxTree:
    found = NextOBBoxTreeSurface(static_cast< const CCollidableOBBoxTree& >(collidable), xf, *object);
    break;
  default:
    break;
  }
  if (!found) {
    return false;
  }
  mScriptObjectId = object->GetScriptObjectId();
  mPhysicsObjectId = object->GetId();
  return true;
}

bool CTerrainSurfaceIterator::NextAABoxSurface(const CCollidableAABox& box, const CTransform4f& xf) {
  if (mSubSurface >= 0) {
    return false;
  }
  mSubSurface = 0;
  mSquareDistance = 0.0f;
  const CAABox bounds = box.GetTransformedAABox(xf);
  CVector3f normal = CVector3f::skUpVector;
  if (mPoint.GetX() < bounds.GetMinPoint().GetX()) {
    mSquareDistance += square(mPoint.GetX() - bounds.GetMinPoint().GetX());
    normal = CVector3f(-1.0f, 0.0f, 0.0f);
  } else if (mPoint.GetX() > bounds.GetMaxPoint().GetX()) {
    mSquareDistance += square(mPoint.GetX() - bounds.GetMaxPoint().GetX());
    normal = CVector3f(1.0f, 0.0f, 0.0f);
  }
  if (mPoint.GetY() < bounds.GetMinPoint().GetY()) {
    mSquareDistance += square(mPoint.GetY() - bounds.GetMinPoint().GetY());
    normal = CVector3f(0.0f, -1.0f, 0.0f);
  } else if (mPoint.GetY() > bounds.GetMaxPoint().GetY()) {
    mSquareDistance += square(mPoint.GetY() - bounds.GetMaxPoint().GetY());
    normal = CVector3f(0.0f, 1.0f, 0.0f);
  }
  if (mPoint.GetZ() < bounds.GetMinPoint().GetZ()) {
    mSquareDistance += square(mPoint.GetZ() - bounds.GetMinPoint().GetZ());
    normal = CVector3f(0.0f, 0.0f, -1.0f);
  } else if (mPoint.GetZ() > bounds.GetMaxPoint().GetZ()) {
    mSquareDistance += square(mPoint.GetZ() - bounds.GetMaxPoint().GetZ());
    normal = CVector3f(0.0f, 0.0f, 1.0f);
  }
  if (mSquareDistance == 0.0f) {
    return false;
  }
  mMaterial = box.GetMaterial();
  mPlane = make_plane(normal, bounds.FurthestPointAlongVector(normal));
  return true;
}

bool CTerrainSurfaceIterator::NextAABoxTreeSurface(const CCollidableAABoxTree& collidable, const CTransform4f& xf,
                                                   const CPhysicsObject&) {
  const CAABoxCollisionTree& tree = collidable.GetAABoxCollisionTree();
  if (mLeaf < 0) {
    find_leaves(mBox, tree, tree.GetNode(0), xf, mLeaves);
    if (mLeaves.size() == 0) {
      return false;
    }
    mLeaf = 0;
    mSubSurface = 0;
  }
  if (mLeaf >= mLeaves.size() || tree.GetTriangleCount() == 0) {
    return false;
  }
  const CAABoxCollisionTree::CTreeNode& leaf = tree.GetNode(mLeaves[mLeaf]);
  const CCollisionTriangle triangle = tree.GetTriangle(mSubSurface + leaf.GetFirst(), xf);
  mSquareDistance = CMath::TrianglePointSquareDistance(mPoint, triangle.GetPointA(), triangle.GetPointB(),
                                                       triangle.GetPointC(), nullptr, nullptr);
  mPlane = make_plane(triangle.GetNormal(), triangle.GetPointA());
  mMaterial =
      CCollisionMaterial::MergeSurfaceWithObjectMaterial(triangle.GetMaterial(), collidable.GetMaterial());
  mTriangle = triangle;
  ++mSubSurface;
  if (mSubSurface + leaf.GetFirst() >= leaf.GetEnd()) {
    ++mLeaf;
    mSubSurface = 0;
  }
  return true;
}

bool CTerrainSurfaceIterator::NextOBBoxTreeSurface(const CCollidableOBBoxTree& collidable, const CTransform4f& xf,
                                                   const CPhysicsObject&) {
  const COBBoxCollisionTree& tree = *collidable.GetOBBoxCollisionTree();
  if (mLeaf < 0) {
    find_leaves(mBox, tree, tree.GetNode(0), xf, mLeaves);
    if (mLeaves.size() == 0) {
      return false;
    }
    mLeaf = 0;
    mSubSurface = 0;
  }
  if (mLeaf >= mLeaves.size() || tree.GetTriangleCount() == 0) {
    return false;
  }
  const COBBoxCollisionTree::CTreeNode& leaf = tree.GetNode(mLeaves[mLeaf]);
  const CCollisionTriangle triangle = tree.GetTriangle(mSubSurface + leaf.GetFirst(), xf);
  mSquareDistance = CMath::TrianglePointSquareDistance(mPoint, triangle.GetPointA(), triangle.GetPointB(),
                                                       triangle.GetPointC(), nullptr, nullptr);
  mPlane = make_plane(triangle.GetNormal(), triangle.GetPointA());
  mMaterial =
      CCollisionMaterial::MergeSurfaceWithObjectMaterial(triangle.GetMaterial(), collidable.GetMaterial());
  mTriangle = triangle;
  ++mSubSurface;
  if (mSubSurface + leaf.GetFirst() >= leaf.GetEnd()) {
    ++mLeaf;
    mSubSurface = 0;
  }
  return true;
}

bool CTerrainSurfaceIterator::NextSphereSurface(const CCollidableSphere& sphere, const CTransform4f& xf) {
  if (mSubSurface >= 0) {
    return false;
  }
  mSubSurface = 0;
  const CVector3f center = xf * sphere.GetSphere().GetCenter();
  const float radius = sphere.GetSphere().GetRadius();
  CVector3f normal = mPoint - center;
  if (!normal.IsNormalizable()) {
    return false;
  }
  const float distance = CMath::FastMax(0.0f, normal.NormalizeWithMagnitude() - radius);
  mSquareDistance = distance * distance;
  mMaterial = sphere.GetMaterial();
  mPlane = make_plane(normal, center + sphere.GetSphere().GetRadius() * normal);
  return true;
}

bool CTerrainSurfaceIterator::NextOBBoxSurface(const CCollidableOBBox& box, const CTransform4f& xf) {
  if (mSubSurface >= 0) {
    return false;
  }
  mSubSurface = 0;
  mSquareDistance = 0.0f;
  const COBBox bounds = box.GetTransformedOBBox(xf);
  const CVector3f center = bounds.GetTransform().GetTranslation();
  const CVector3f offset = mPoint - center;
  CVector3f normal = CVector3f::skUpVector;
  CVector3f point = CVector3f::skZeroVector;
  for (int i = 0; i < 3; ++i) {
    const CVector3f axis = bounds.GetTransform().GetColumn(i);
    const float along = CVector3f::Dot(offset, axis);
    const float distance = __builtin_fabsf(along) - bounds.GetSize()[i];
    if (distance > 0.0f) {
      mSquareDistance = distance * distance;
      normal = along > 0.0f ? axis : -axis;
      point = center + bounds.GetSize()[i] * normal;
    }
  }
  if (mSquareDistance == 0.0f) {
    return false;
  }
  mMaterial = box.GetMaterial();
  mPlane = make_plane(normal, point);
  return true;
}
