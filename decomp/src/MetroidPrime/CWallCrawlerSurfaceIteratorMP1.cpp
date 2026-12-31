#include "MetroidPrime/CWallCrawlerSurfaceIteratorMP1.hpp"

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableAABoxTree.hpp"
#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollidableOBBoxTree.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/COBBox.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CEntityMP1.hpp"

static const CIncludeExcludeCollisionFilterMP1
    skSurfaceFilter(CMaterialFilterMP1::MakeExclude(CMaterialListMP1(kMT_AIPassthrough)));

CWallCrawlerSurfaceIteratorMP1::CWallCrawlerSurfaceIteratorMP1(const NPhysicsTypes::CPhysicsNearList& nearList,
                                                               const CAABox& box, const CVector3f& point)
: mNearList(nearList)
, mBox(box)
, mPoint(point)
, mObject(mNearList.begin())
, mPlane(CUnitVector3f(0.f, 1.f, 0.f), 0.f)
, mScriptObjectId(kInvalidUniqueId)
, mPhysicsObjectId(kInvalidPhysicsObjectId)
, mLeaf(-1)
, mSubSurface(-1) {}

void CWallCrawlerSurfaceIteratorMP1::Reset() {
  mObject = mNearList.begin();
  mPlane = CPlane(CUnitVector3f(0.f, 1.f, 0.f), 0.f);
  mScriptObjectId = kInvalidUniqueId;
  mPhysicsObjectId = kInvalidPhysicsObjectId;
  mTriangle.clear();
  ResetSubSurface();
}

void CWallCrawlerSurfaceIteratorMP1::Reset(const CVector3f& point) {
  Reset();
  mPoint = point;
}

bool CWallCrawlerSurfaceIteratorMP1::NextSurface(const CStateManager& mgr) {
  mTriangle.clear();
  while (mObject != mNearList.end()) {
    if (NextSubSurface(mgr)) {
      break;
    }
    ++mObject;
    ResetSubSurface();
  }
  return mObject != mNearList.end();
}

bool CWallCrawlerSurfaceIteratorMP1::NextSubSurface(const CStateManager& mgr) {
  const CPhysicsObject* object = mgr.PhysicsWorld()->GetPhysicsObjectById(*mObject);
  if (object == nullptr) {
    return false;
  }
  if (!mTransform.valid()) {
    mTransform = object->GetTransform();
  }
  const CCollidableObject& shape = *object->GetState().GetCollisionObject();
  bool found = false;
  switch (shape.GetObjectType()) {
  case CCollidableObject::kOT_AABox:
    found = NextAABoxSurface(static_cast< const CCollidableAABox& >(shape), *mTransform);
    break;
  case CCollidableObject::kOT_Sphere:
    found = NextSphereSurface(static_cast< const CCollidableSphere& >(shape), *mTransform);
    break;
  case CCollidableObject::kOT_OBBox:
    found = NextOBBoxSurface(static_cast< const CCollidableOBBox& >(shape), *mTransform);
    break;
  case CCollidableObject::kOT_AABoxTree:
    found = NextAABoxTreeSurface(static_cast< const CCollidableAABoxTree& >(shape), *mTransform, *object);
    break;
  case CCollidableObject::kOT_OBBoxTree:
    found = NextOBBoxTreeSurface(static_cast< const CCollidableOBBoxTree& >(shape), *mTransform, *object);
    break;
  default:
    break;
  }
  if (found) {
    mScriptObjectId = object->GetScriptObjectId();
    mPhysicsObjectId = object->GetId();
    return true;
  }
  return false;
}

bool CWallCrawlerSurfaceIteratorMP1::NextAABoxSurface(const CCollidableAABox& box, const CTransform4f& xf) {
  if (mSubSurface >= 0) {
    return false;
  }
  mSubSurface = 0;
  const CAABox bounds = box.GetTransformedAABox(xf);
  const CVector3f min = bounds.GetMinPoint();
  const CVector3f max = bounds.GetMaxPoint();
  CVector3f normal(0.f, 1.f, 0.f);
  if (mPoint.GetX() < min.GetX()) {
    normal = CVector3f(-1.f, 0.f, 0.f);
  } else if (mPoint.GetX() > max.GetX()) {
    normal = CVector3f(1.f, 0.f, 0.f);
  }
  if (mPoint.GetY() < min.GetY()) {
    normal = CVector3f(0.f, -1.f, 0.f);
  } else if (mPoint.GetY() > max.GetY()) {
    normal = CVector3f(0.f, 1.f, 0.f);
  }
  if (mPoint.GetZ() < min.GetZ()) {
    normal = CVector3f(0.f, 0.f, -1.f);
  } else if (mPoint.GetZ() > max.GetZ()) {
    normal = CVector3f(0.f, 0.f, 1.f);
  }
  const CVector3f point = bounds.FurthestPointAlongVector(normal);
  mPlane = CPlane(CUnitVector3f(normal.GetX(), normal.GetY(), normal.GetZ()), CVector3f::Dot(point, normal));
  return true;
}

// Adds the numbers of the leaves whose boxes touch the box.
static void FindLeaves(const CAABox& box, const CAABoxCollisionTree& tree, const CAABoxCollisionTree::CTreeNode& node,
                       const CTransform4f& xf, rstl::reserved_vector< int, 256 >& leaves) {
  if (node.GetType() == CAABoxCollisionTree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CAABoxCollisionTree::CTreeNode& child = tree.GetNode(i);
      if (box.DoBoundsOverlap(child.GetBox().GetTransformedAABox(xf))) {
        if (child.GetType() == CAABoxCollisionTree::kTNT_Leaf) {
          if (leaves.size() < 256) {
            leaves.push_back(i);
          }
        } else if (node.GetType() == CAABoxCollisionTree::kTNT_Branch) {
          FindLeaves(box, tree, child, xf, leaves);
        }
      }
    }
  } else if (node.GetType() == CAABoxCollisionTree::kTNT_Leaf) {
    leaves.push_back(0);
  }
}

static void FindLeaves(const CAABox& box, const COBBoxCollisionTree& tree, const COBBoxCollisionTree::CTreeNode& node,
                       const CTransform4f& xf, rstl::reserved_vector< int, 256 >& leaves) {
  if (node.GetType() == COBBoxCollisionTree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const COBBoxCollisionTree::CTreeNode& child = tree.GetNode(i);
      if (COBBox(child.GetBox(), xf).IntersectsAABox(box)) {
        if (child.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
          if (leaves.size() < 256) {
            leaves.push_back(i);
          }
        } else if (node.GetType() == COBBoxCollisionTree::kTNT_Branch) {
          FindLeaves(box, tree, child, xf, leaves);
        }
      }
    }
  } else if (node.GetType() == COBBoxCollisionTree::kTNT_Leaf) {
    leaves.push_back(0);
  }
}

bool CWallCrawlerSurfaceIteratorMP1::NextAABoxTreeSurface(const CCollidableAABoxTree& tree, const CTransform4f& xf,
                                                          const CPhysicsObject&) {
  const CAABoxCollisionTree& collisionTree = tree.GetAABoxCollisionTree();
  if (collisionTree.GetTriangleCount() == 0) {
    return false;
  }
  if (mLeaf < 0) {
    FindLeaves(mBox, collisionTree, collisionTree.GetNode(0), xf, mLeaves);
    if (mLeaves.size() == 0) {
      return false;
    }
    mLeaf = 0;
    mSubSurface = 0;
  }
  while (mLeaf < mLeaves.size()) {
    const CAABoxCollisionTree::CTreeNode& node = collisionTree.GetNode(mLeaves[mLeaf]);
    const int count = node.GetEnd() - node.GetFirst();
    while (mSubSurface < count) {
      const CCollisionTriangle triangle = collisionTree.GetTriangle(node.GetFirst() + mSubSurface, xf);
      if (++mSubSurface >= count) {
        ++mLeaf;
        mSubSurface = 0;
      }
      if (skSurfaceFilter.Passes(tree, triangle.GetMaterial())) {
        mTriangle = triangle;
        const CUnitVector3f normal = triangle.GetNormal();
        mPlane = CPlane(normal, CVector3f::Dot(triangle.GetPointA(), normal));
        return true;
      }
    }
  }
  return false;
}

bool CWallCrawlerSurfaceIteratorMP1::NextOBBoxTreeSurface(const CCollidableOBBoxTree& tree, const CTransform4f& xf,
                                                          const CPhysicsObject&) {
  const COBBoxCollisionTree& collisionTree = *tree.GetOBBoxCollisionTree();
  if (collisionTree.GetTriangleCount() == 0) {
    return false;
  }
  if (mLeaf < 0) {
    FindLeaves(mBox, collisionTree, collisionTree.GetNode(0), xf, mLeaves);
    if (mLeaves.size() == 0) {
      return false;
    }
    mLeaf = 0;
    mSubSurface = 0;
  }
  while (mLeaf < mLeaves.size()) {
    if (collisionTree.GetTriangleCount() == 0) {
      return false;
    }
    const COBBoxCollisionTree::CTreeNode& node = collisionTree.GetNode(mLeaves[mLeaf]);
    const int count = node.GetEnd() - node.GetFirst();
    while (mSubSurface < count) {
      const CCollisionTriangle triangle = collisionTree.GetTriangle(node.GetFirst() + mSubSurface, xf);
      if (++mSubSurface >= count) {
        ++mLeaf;
        mSubSurface = 0;
      }
      if (skSurfaceFilter.Passes(tree, triangle.GetMaterial())) {
        mTriangle = triangle;
        const CUnitVector3f normal = triangle.GetNormal();
        mPlane = CPlane(normal, CVector3f::Dot(triangle.GetPointA(), normal));
        return true;
      }
    }
  }
  return false;
}

bool CWallCrawlerSurfaceIteratorMP1::NextSphereSurface(const CCollidableSphere& sphere, const CTransform4f& xf) {
  if (mSubSurface >= 0) {
    return false;
  }
  mSubSurface = 0;
  const CVector3f center = xf * sphere.GetSphere().GetCenter();
  CVector3f normal = mPoint - center;
  if (!normal.IsNormalizable()) {
    return false;
  }
  normal.Normalize();
  const CVector3f point = center + sphere.GetSphere().GetRadius() * normal;
  mPlane = CPlane(CUnitVector3f(normal.GetX(), normal.GetY(), normal.GetZ()), CVector3f::Dot(normal, point));
  return true;
}

bool CWallCrawlerSurfaceIteratorMP1::NextOBBoxSurface(const CCollidableOBBox& box, const CTransform4f& xf) {
  if (mSubSurface >= 0) {
    return false;
  }
  mSubSurface = 0;
  const COBBox bounds = box.GetTransformedOBBox(xf);
  const CTransform4f& boxXf = bounds.GetTransform();
  const CVector3f center = boxXf.GetTranslation();
  const CVector3f offset = mPoint - center;
  CVector3f normal(0.f, 1.f, 0.f);
  CVector3f point(0.f, 0.f, 0.f);
  for (int i = 0; i < 3; ++i) {
    const CVector3f axis = boxXf.GetColumn(i);
    const float distance = CVector3f::Dot(offset, axis);
    if (__builtin_fabsf(distance) - bounds.GetSize()[i] > 0.f) {
      normal = distance > 0.f ? axis : -axis;
      point = center + bounds.GetSize()[i] * normal;
    }
  }
  mPlane = CPlane(CUnitVector3f(normal.GetX(), normal.GetY(), normal.GetZ()), CVector3f::Dot(point, normal));
  return true;
}
