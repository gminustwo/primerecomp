#pragma once

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionFrustum6.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "rstl/reserved_vector.hpp"

// How shapes meet the triangles of the collision trees.
namespace NCollidableBoxTree {
// Members' names are guesses.
template < typename Shape, typename Tree >
struct STreeData {
  const Shape& mShape;
  const ICollisionFilter& mFilter;
  const Tree& mTree;
  const CTransform4f& mTransform; // the tree's
  const CCollidableObject& mTreeObject;
};

template < typename Shape, typename Tree >
struct STreeDataWithCollisionInfo {
  const Shape& mShape;
  const CAABox& mBounds; // of the shape
  const ICollisionFilter& mFilter;
  const Tree& mTree;
  const CTransform4f& mTransform; // the tree's
  const CCollidableObject& mObject;
  const CCollidableObject& mTreeObject;
  CCollisionInfoList& mList;
  CCollisionInfo& mInfo;
};

typedef rstl::reserved_vector< CPlane, 6 > TBoxPlanes; // the name is a guess

void build_box_clipping_planes(const CAABox& box, TBoxPlanes& planes);
void build_box_clipping_planes(const COBBox& box, TBoxPlanes& planes);
void build_collision_info(const CAABox& box, const CCollisionTriangle& triangle, const CUnitVector3f& normal,
                          const CCollidableObject& object, const CCollidableObject& treeObject,
                          CCollisionInfoList& list, CCollisionInfo& info);
void build_collision_info(const CSphere& sphere, const CCollisionTriangle& triangle, const CUnitVector3f& normal,
                          const CCollidableObject& object, const CCollidableObject& treeObject,
                          CCollisionInfoList& list, CCollisionInfo& info);
void build_collision_info(const CCapsule& capsule, const CCollisionTriangle& triangle, const CUnitVector3f& normal,
                          const CCollidableObject& object, const CCollidableObject& treeObject,
                          CCollisionInfoList& list, CCollisionInfo& info);
void regression_test();

namespace NCollisionHelpers {
NCollisionRayCast::ERayResult do_swept_collide(const CSphere& sphere, const CCollisionTriangle& triangle,
                                               const CUnitVector3f& direction, float& distance);
NCollisionRayCast::ERayResult do_swept_collide_results(const CSphere& sphere, const CCollisionTriangle& triangle,
                                                       const CCollidableObject& object,
                                                       const CCollidableObject& treeObject,
                                                       const CUnitVector3f& direction, CCollisionInfoList& list,
                                                       CCollisionInfo& info, float& distance);

// Everything below is inlined: the names are guesses.
inline CAABox transform_box(const CAABox& box, const CTransform4f& xf) { return box.GetTransformedAABox(xf); }
inline COBBox transform_box(const COBBox& box, const CTransform4f& xf) { return COBBox(box, xf); }

inline CAABox calculate_bounds(const CAABox& box) { return box; }
inline CAABox calculate_bounds(const COBBox& box) { return box.CalculateAABox(); }

inline bool do_collide(const CAABox& shape, const CAABox& box) { return shape.DoBoundsOverlap(box); }
inline bool do_collide(const CAABox& shape, const COBBox& box) { return box.IntersectsAABox(shape); }
inline bool do_collide(const CSphere& shape, const CAABox& box) { return NCollisionBoolean::Sphere_AABox(shape, box); }
inline bool do_collide(const CSphere& shape, const COBBox& box) { return NCollisionBoolean::Sphere_OBBox(shape, box); }
inline bool do_collide(const COBBox& shape, const CAABox& box) { return shape.IntersectsAABox(box); }
inline bool do_collide(const COBBox& shape, const COBBox& box) { return box.OBBIntersectsBox(shape); }
inline bool do_collide(const CCapsule& shape, const CAABox& box) {
  return NCollisionBoolean::Capsule_AABox(shape, box);
}
inline bool do_collide(const CCapsule& shape, const COBBox& box) {
  return NCollisionBoolean::Capsule_OBBox(shape, box);
}

inline bool do_collide(const CAABox& shape, const CCollisionTriangle& triangle) {
  return NCollisionBoolean::AABox_Triangle(shape, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC());
}
inline bool do_collide(const CSphere& shape, const CCollisionTriangle& triangle) {
  return NCollisionBoolean::Sphere_Triangle(shape, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC());
}
inline bool do_collide(const COBBox& shape, const CCollisionTriangle& triangle) {
  const CTransform4f& xf = shape.GetTransform();
  const CAABox local(-shape.GetSize(), shape.GetSize());
  return NCollisionBoolean::AABox_Triangle(local, xf.TransposeRotate(triangle.GetPointA() - xf.GetColumn(3)),
                                           xf.TransposeRotate(triangle.GetPointB() - xf.GetColumn(3)),
                                           xf.TransposeRotate(triangle.GetPointC() - xf.GetColumn(3)));
}
inline bool do_collide(const CCapsule& shape, const CCollisionTriangle& triangle) {
  return NCollisionBoolean::Capsule_Triangle(shape, triangle.GetPointA(), triangle.GetPointB(), triangle.GetPointC());
}

inline CVector3f calculate_normal(const CCollisionTriangle& triangle) {
  return CVector3f::Cross(triangle.GetPointB() - triangle.GetPointA(), triangle.GetPointC() - triangle.GetPointA())
      .AsNormalized();
}

inline CAABox calculate_bounds(const CCollisionTriangle& triangle) {
  CAABox bounds(triangle.GetPointA(), triangle.GetPointA());
  bounds.AccumulateBounds(triangle.GetPointB());
  bounds.AccumulateBounds(triangle.GetPointC());
  return bounds;
}
} // namespace NCollisionHelpers

// Whether the shape touches a triangle that the filter passes.
template < typename Shape, typename Tree >
bool iterative_collide_boxtree(const STreeData< Shape, Tree >& data) {
  rstl::reserved_vector< int, 256 > nodes;
  nodes.push_back(0);
  while (nodes.size() != 0) {
    const typename Tree::CTreeNode& node = data.mTree.GetNode(nodes.back());
    nodes.pop_back();
    if (node.GetType() == Tree::kTNT_Branch) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        if (NCollisionHelpers::do_collide(
                data.mShape, NCollisionHelpers::transform_box(data.mTree.GetNode(i).GetBox(), data.mTransform))) {
          nodes.push_back(i);
        }
      }
    } else if (node.GetType() == Tree::kTNT_Leaf) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const CCollisionTriangle triangle = data.mTree.GetTriangle(i, data.mTransform);
        const CVector3f normal = NCollisionHelpers::calculate_normal(triangle);
        const CCollisionMaterial material = CCollisionMaterial::MergeSurfaceWithObjectMaterial(
            triangle.GetMaterial(), data.mTreeObject.GetMaterial());
        if (data.mFilter.SurfaceCollisionPasses(data.mTreeObject, material,
                                                static_cast< const CUnitVector3f& >(normal)) &&
            NCollisionHelpers::do_collide(data.mShape, triangle)) {
          return true;
        }
      }
    }
  }
  return false;
}

template < typename Shape, typename Tree, typename Node >
bool recursive_collide_boxtree(const STreeData< Shape, Tree >& data, const Node& node) {
  if (node.GetType() == Tree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const Node& child = data.mTree.GetNode(i);
      if (NCollisionHelpers::do_collide(data.mShape,
                                        NCollisionHelpers::transform_box(child.GetBox(), data.mTransform)) &&
          recursive_collide_boxtree(data, child)) {
        return true;
      }
    }
  } else if (node.GetType() == Tree::kTNT_Leaf) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CCollisionTriangle triangle = data.mTree.GetTriangle(i, data.mTransform);
      const CVector3f normal = NCollisionHelpers::calculate_normal(triangle);
      const CCollisionMaterial material = CCollisionMaterial::MergeSurfaceWithObjectMaterial(
          triangle.GetMaterial(), data.mTreeObject.GetMaterial());
      if (data.mFilter.SurfaceCollisionPasses(data.mTreeObject, material,
                                              static_cast< const CUnitVector3f& >(normal)) &&
          NCollisionHelpers::do_collide(data.mShape, triangle)) {
        return true;
      }
    }
  }
  return false;
}

// Adds an impact for every triangle the shape touches.
template < typename Shape, typename Tree >
bool iterative_collide_boxtree(const STreeDataWithCollisionInfo< Shape, Tree >& data) {
  rstl::reserved_vector< int, 256 > nodes;
  nodes.push_back(0);
  bool collides = false;
  while (nodes.size() != 0) {
    const typename Tree::CTreeNode& node = data.mTree.GetNode(nodes.back());
    nodes.pop_back();
    if (node.GetType() == Tree::kTNT_Branch) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        if (NCollisionHelpers::do_collide(
                data.mBounds, NCollisionHelpers::transform_box(data.mTree.GetNode(i).GetBox(), data.mTransform))) {
          nodes.push_back(i);
        }
      }
    } else if (node.GetType() == Tree::kTNT_Leaf) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const CCollisionTriangle triangle = data.mTree.GetTriangle(i, data.mTransform);
        const CVector3f normal = NCollisionHelpers::calculate_normal(triangle);
        const CCollisionMaterial material = CCollisionMaterial::MergeSurfaceWithObjectMaterial(
            triangle.GetMaterial(), data.mTreeObject.GetMaterial());
        if (data.mBounds.DoBoundsOverlap(NCollisionHelpers::calculate_bounds(triangle)) &&
            data.mFilter.SurfaceCollisionPasses(data.mTreeObject, material,
                                                static_cast< const CUnitVector3f& >(normal)) &&
            NCollisionHelpers::do_collide(data.mShape, triangle)) {
          build_collision_info(data.mShape, triangle, static_cast< const CUnitVector3f& >(normal), data.mObject,
                               data.mTreeObject, data.mList, data.mInfo);
          collides = data.mInfo.GetImpactCount() > 0;
        }
      }
    }
  }
  return collides;
}

// Bounds holds the whole path. The distance becomes that to the first triangle in the way.
template < typename Shape, typename Tree, typename Node >
const NCollisionRayCast::ERayResult recursive_swept_boolean_collide_boxtree(const STreeData< Shape, Tree >& data,
                                                                            const Node& node, const CAABox& bounds,
                                                                            const CUnitVector3f& direction,
                                                                            float& distance) {
  NCollisionRayCast::ERayResult result = NCollisionRayCast::kRR_Miss;
  if (node.GetType() == Tree::kTNT_Branch) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const Node& child = data.mTree.GetNode(i);
      if (NCollisionHelpers::do_collide(bounds, NCollisionHelpers::transform_box(child.GetBox(), data.mTransform))) {
        const NCollisionRayCast::ERayResult below =
            recursive_swept_boolean_collide_boxtree(data, child, bounds, direction, distance);
        if (below != NCollisionRayCast::kRR_Miss) {
          result = below;
        }
      }
    }
  } else if (node.GetType() == Tree::kTNT_Leaf) {
    for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
      const CCollisionTriangle triangle = data.mTree.GetTriangle(i, data.mTransform);
      if (!bounds.DoBoundsOverlap(NCollisionHelpers::calculate_bounds(triangle))) {
        continue;
      }
      const CVector3f normal = NCollisionHelpers::calculate_normal(triangle);
      const CCollisionMaterial material = CCollisionMaterial::MergeSurfaceWithObjectMaterial(
          triangle.GetMaterial(), data.mTreeObject.GetMaterial());
      if (data.mFilter.SurfaceCollisionPasses(data.mTreeObject, material,
                                              static_cast< const CUnitVector3f& >(normal))) {
        const NCollisionRayCast::ERayResult hit =
            NCollisionHelpers::do_swept_collide(data.mShape, triangle, direction, distance);
        if (hit != NCollisionRayCast::kRR_Miss) {
          result = hit;
        }
      }
    }
  }
  return result;
}

template < typename Shape, typename Tree >
const NCollisionRayCast::ERayResult
iterative_swept_collide_boxtree(const STreeDataWithCollisionInfo< Shape, Tree >& data, const CAABox& bounds,
                                const CUnitVector3f& direction, float& distance) {
  rstl::reserved_vector< int, 256 > nodes;
  nodes.push_back(0);
  const CCollisionFrustum6 frustum = CCollisionFrustum6::FromSweptAABox(data.mBounds, direction * distance);
  NCollisionRayCast::ERayResult result = NCollisionRayCast::kRR_Miss;
  while (nodes.size() != 0) {
    const typename Tree::CTreeNode& node = data.mTree.GetNode(nodes.back());
    nodes.pop_back();
    if (node.GetType() == Tree::kTNT_Branch) {
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        if (NCollisionHelpers::do_collide(
                bounds, NCollisionHelpers::transform_box(data.mTree.GetNode(i).GetBox(), data.mTransform))) {
          nodes.push_back(i);
        }
      }
    } else if (node.GetType() == Tree::kTNT_Leaf) {
      if (!frustum.BoxTouches(NCollisionHelpers::calculate_bounds(
              NCollisionHelpers::transform_box(node.GetBox(), data.mTransform)))) {
        continue;
      }
      for (int i = node.GetFirst(); i < node.GetEnd(); ++i) {
        const CCollisionTriangle triangle = data.mTree.GetTriangle(i, data.mTransform);
        if (!bounds.DoBoundsOverlap(NCollisionHelpers::calculate_bounds(triangle))) {
          continue;
        }
        const CVector3f normal = NCollisionHelpers::calculate_normal(triangle);
        const CCollisionMaterial material = CCollisionMaterial::MergeSurfaceWithObjectMaterial(
            triangle.GetMaterial(), data.mTreeObject.GetMaterial());
        if (data.mFilter.SurfaceCollisionPasses(data.mTreeObject, material,
                                                static_cast< const CUnitVector3f& >(normal))) {
          const NCollisionRayCast::ERayResult hit = NCollisionHelpers::do_swept_collide_results(
              data.mShape, triangle, data.mObject, data.mTreeObject, direction, data.mList, data.mInfo, distance);
          if (hit != NCollisionRayCast::kRR_Miss) {
            result = hit;
          }
        }
      }
    }
  }
  return result;
}
} // namespace NCollidableBoxTree
