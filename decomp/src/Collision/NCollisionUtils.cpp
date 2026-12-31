#include "Collision/NCollisionUtils.hpp"

#include "Collision/CAABoxCollisionTree.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/Math/CLine.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"

namespace NCollisionUtils {
// The constants' names are guesses.
static const float kSteepest = 0.70710677f; // 45 degrees
static const float kFlat = 0.85f;           // up to here everything is a floor
static const float kEpsilon = 1e-5f;

bool is_floor(const CCollisionMaterial& material, const CUnitVector3f& normal) {
  if (normal.GetY() > kFlat || material.GetOrientation() == NCollisionMaterial::kCO_Floor) {
    return true;
  }
  if (material.GetOrientation() == NCollisionMaterial::kCO_Ceiling ||
      material.GetOrientation() == NCollisionMaterial::kCO_Wall) {
    return false;
  }
  return is_floor_normal(normal);
}

bool is_floor_normal(const CUnitVector3f& normal) { return normal.GetY() > kSteepest; }

bool is_wall(const CCollisionMaterial& material, const CUnitVector3f& normal) {
  if (normal.GetY() > kFlat) {
    return false;
  }
  if (material.GetOrientation() == NCollisionMaterial::kCO_Wall) {
    return true;
  }
  if (material.GetOrientation() == NCollisionMaterial::kCO_Floor ||
      material.GetOrientation() == NCollisionMaterial::kCO_Ceiling) {
    return false;
  }
  return is_wall_normal(normal);
}

bool is_wall_normal(const CUnitVector3f& normal) { return normal.GetY() <= kSteepest && normal.GetY() >= -kSteepest; }

bool is_ceiling(const CCollisionMaterial& material, const CUnitVector3f& normal) {
  if (material.GetOrientation() == NCollisionMaterial::kCO_Ceiling) {
    return true;
  }
  if (material.GetOrientation() == NCollisionMaterial::kCO_Floor ||
      material.GetOrientation() == NCollisionMaterial::kCO_Wall) {
    return false;
  }
  return is_ceiling_normal(normal);
}

bool is_ceiling_normal(const CUnitVector3f& normal) { return normal.GetY() < -kSteepest; }

float squared_distance_between_line_segments(const CVector3f& startA, const CVector3f& endA, const CVector3f& startB,
                                             const CVector3f& endB) {
  const CVector3f a = endA - startA;
  const CVector3f b = endB - startB;
  const CVector3f between = startA - startB;
  const float aa = a.MagSquared();
  const float bb = b.MagSquared();
  if (__builtin_fabsf(aa) < kEpsilon) {
    if (__builtin_fabsf(bb) < kEpsilon) {
      return between.MagSquared();
    }
    const float alongB = CMath::Clamp(0.f, CVector3f::Dot(b, between) * FastReciprocalF(bb), 1.f);
    return (startB + b * alongB - startA).MagSquared();
  }
  if (__builtin_fabsf(bb) < kEpsilon) {
    const float alongA = CMath::Clamp(0.f, CVector3f::Dot(a, -between) * FastReciprocalF(aa), 1.f);
    return (startA + a * alongA - startB).MagSquared();
  }
  const float ab = CVector3f::Dot(a, b);
  const float bBetween = CVector3f::Dot(b, between);
  const float aBetween = CVector3f::Dot(a, between);
  const float determinant = aa * bb - ab * ab;
  float alongA = 0.f;
  if (!(__builtin_fabsf(determinant) < kEpsilon)) {
    alongA = CMath::Clamp(0.f, (ab * bBetween - aBetween * bb) * FastReciprocalF(determinant), 1.f);
  }
  float alongB = (bBetween + ab * alongA) * FastReciprocalF(bb);
  if (alongB < 0.f) {
    alongB = 0.f;
    alongA = CMath::Clamp(0.f, -aBetween * FastReciprocalF(aa), 1.f);
  } else if (alongB > 1.f) {
    alongB = 1.f;
    alongA = CMath::Clamp(0.f, (ab - aBetween) * FastReciprocalF(aa), 1.f);
  }
  return ((startB + b * alongB) - (startA + a * alongA)).MagSquared();
}

float squared_distance_between_line_segments(const CVector3f& startA, const CVector3f& endA, const CVector3f& startB,
                                             const CVector3f& endB, CVector3f& closestA, CVector3f& closestB) {
  const CVector3f a = endA - startA;
  const CVector3f b = endB - startB;
  const CVector3f between = startA - startB;
  const float aa = a.MagSquared();
  const float bb = b.MagSquared();
  if (__builtin_fabsf(aa) < kEpsilon) {
    if (__builtin_fabsf(bb) < kEpsilon) {
      closestA = startA;
      closestB = startB;
      return between.MagSquared();
    }
    const float alongB = CMath::Clamp(0.f, CVector3f::Dot(b, between) * FastReciprocalF(bb), 1.f);
    const CVector3f onB = startB + b * alongB;
    const float distance = (onB - startA).MagSquared();
    closestA = startA;
    closestB = onB;
    return distance;
  }
  if (__builtin_fabsf(bb) < kEpsilon) {
    const float alongA = CMath::Clamp(0.f, CVector3f::Dot(a, -between) * FastReciprocalF(aa), 1.f);
    const CVector3f onA = startA + a * alongA;
    const float distance = (onA - startB).MagSquared();
    closestA = onA;
    closestB = startB;
    return distance;
  }
  const float ab = CVector3f::Dot(a, b);
  const float bBetween = CVector3f::Dot(b, between);
  const float aBetween = CVector3f::Dot(a, between);
  const float determinant = aa * bb - ab * ab;
  float alongA = 0.f;
  if (!(__builtin_fabsf(determinant) < kEpsilon)) {
    alongA = CMath::Clamp(0.f, (ab * bBetween - aBetween * bb) * FastReciprocalF(determinant), 1.f);
  }
  float alongB = (bBetween + ab * alongA) * FastReciprocalF(bb);
  if (alongB < 0.f) {
    alongB = 0.f;
    alongA = CMath::Clamp(0.f, -aBetween * FastReciprocalF(aa), 1.f);
  } else if (alongB > 1.f) {
    alongB = 1.f;
    alongA = CMath::Clamp(0.f, (ab - aBetween) * FastReciprocalF(aa), 1.f);
  }
  closestA = startA + a * alongA;
  closestB = startB + b * alongB;
  return (closestB - closestA).MagSquared();
}

bool SweptLine_Line(const CLine& line, const CUnitVector3f& direction, const CLine& other, float& distance) {
  CVector3f normal = CVector3f::Cross(line.GetNormal(), direction);
  if (!normal.IsNormalizable()) {
    return false;
  }
  normal.Normalize();
  if (__builtin_fabsf(CVector3f::Dot(normal, other.GetNormal())) < 1.1920929e-07f) {
    return false;
  }
  const float height = CVector3f::Dot(normal, other.GetRefPoint() - line.GetRefPoint());
  const CVector3f fromLine = other.GetRefPoint() + other.GetNormal() * height - line.GetRefPoint();
  const float along = CVector3f::Dot(normal, CVector3f::Cross(line.GetNormal(), fromLine));
  if (along < 0.f) {
    return false;
  }
  distance = along;
  return true;
}

CVector3f ClosestPointToLineSegment(const CVector3f& point, const CVector3f& start, const CVector3f& end) {
  const CVector3f segment = end - start;
  if (!segment.IsNormalizable()) {
    return start;
  }
  const float along = CVector3f::Dot(point - start, segment);
  if (along <= 0.f) {
    return start;
  }
  const float lengthSquared = segment.MagSquared();
  if (along >= lengthSquared) {
    return end;
  }
  return start + segment * (along * FastReciprocalF(lengthSquared));
}

namespace {
// The names of everything in here are guesses.
const float kPi = 3.1415927f;
const float kTwoPi = 6.2831855f;
const float kThinnest = 1.1920929e-07f;
const int kMostInALeaf = 5;
const int kDeepest = 256;

// What a box of the tree is made from.
struct SBuildNode {
  int mIndex;
  CAABox mBox;
  rstl::vector< int > mTriangles;
  rstl::reserved_vector< SBuildNode*, 2 > mChildren;

  inline SBuildNode()
  : mIndex(0), mBox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f)) {}
  ~SBuildNode();
};
CHECK_SIZEOF(SBuildNode, 0x48);

[[gnu::noinline]] SBuildNode::~SBuildNode() {
  for (SBuildNode* child : mChildren) {
    delete child;
  }
}

// Orders triangles by their centers along an axis.
struct SCompareCenters {
  const rstl::vector< CIndexedTriangle >& mTriangles;
  const rstl::vector< CVector3f >& mVertices;
  const int& mAxis;

  inline float GetCenter(int triangle) const {
    const CIndexedTriangle& corners = mTriangles[triangle];
    return (mVertices[corners.GetVertexA()][mAxis] + mVertices[corners.GetVertexB()][mAxis] +
            mVertices[corners.GetVertexC()][mAxis]) /
           3.f;
  }
  inline bool operator()(int a, int b) const { return GetCenter(a) < GetCenter(b); }
};

typedef rstl::vector< CVector3f > Vertices;
typedef rstl::vector< CIndexedTriangle > Triangles;
typedef rstl::vector< CAABoxCollisionTree::CTreeNode > TreeNodes;
typedef rstl::vector< CCollisionMaterial > Materials;

// Halves the triangles until few enough are left, and gives them in the order of the leaves.
[[gnu::noinline]] void BuildTree(const Vertices& vertices, const Triangles& triangles, Triangles& sorted,
                                 TreeNodes& nodes) {
  SBuildNode root;
  root.mTriangles.reserve(triangles.size());
  for (int i = 0; i < triangles.size(); ++i) {
    root.mTriangles.push_back(i);
  }

  rstl::reserved_vector< SBuildNode*, kDeepest > open;
  open.push_back(&root);
  int nodeCount = 1;
  while (!open.empty()) {
    SBuildNode* node = open.back();
    open.pop_back();
    for (int triangle : node->mTriangles) {
      const CIndexedTriangle& corners = triangles[triangle];
      node->mBox.AccumulateBounds(vertices[corners.GetVertexA()]);
      node->mBox.AccumulateBounds(vertices[corners.GetVertexB()]);
      node->mBox.AccumulateBounds(vertices[corners.GetVertexC()]);
    }
    if (node->mTriangles.size() <= kMostInALeaf) {
      continue;
    }
    const CVector3f extent = node->mBox.GetMaxPoint() - node->mBox.GetMinPoint();
    int axis = 0;
    float longest = extent.GetX();
    if (extent.GetY() > longest) {
      axis = 1;
      longest = extent.GetY();
    }
    if (extent.GetZ() > longest) {
      axis = 2;
    }
    rstl::sort(node->mTriangles.data(), node->mTriangles.data() + node->mTriangles.size(),
               SCompareCenters{triangles, vertices, axis});

    SBuildNode* low = NEW SBuildNode();
    SBuildNode* high = NEW SBuildNode();
    const int half = node->mTriangles.size() / 2;
    low->mTriangles.reserve(half);
    high->mTriangles.reserve(node->mTriangles.size() - half);
    nodeCount += 2;
    int left = half;
    for (int triangle : node->mTriangles) {
      if (left > 0) {
        low->mTriangles.push_back(triangle);
        --left;
      } else {
        high->mTriangles.push_back(triangle);
      }
    }
    node->mChildren.push_back(low);
    node->mChildren.push_back(high);
    open.push_back(low);
    open.push_back(high);
    rstl::vector< int >().swap(node->mTriangles);
  }

  sorted.clear();
  nodes.clear();
  sorted.reserve(triangles.size());
  nodes.reserve(nodeCount);
  open.push_back(&root);
  nodes.emplace_back(CAABoxCollisionTree::kTNT_Branch, 0, 0, root.mBox);
  while (!open.empty()) {
    SBuildNode* node = open.back();
    open.pop_back();
    if (node->mTriangles.empty()) {
      const int first = nodes.size();
      for (SBuildNode* child : node->mChildren) {
        child->mIndex = nodes.size();
        nodes.emplace_back(CAABoxCollisionTree::kTNT_Branch, 0, 0, child->mBox);
        open.push_back(child);
      }
      nodes[node->mIndex] =
          CAABoxCollisionTree::CTreeNode(CAABoxCollisionTree::kTNT_Branch, first, nodes.size(), node->mBox);
    } else {
      const int first = sorted.size();
      for (int triangle : node->mTriangles) {
        sorted.push_back(triangles[triangle]);
      }
      nodes[node->mIndex] =
          CAABoxCollisionTree::CTreeNode(CAABoxCollisionTree::kTNT_Leaf, first, sorted.size(), node->mBox);
    }
  }
}

inline CAABoxCollisionTree* MakeTree(Vertices& vertices, const Triangles& triangles, TreeNodes& nodes,
                                     Materials& materials) {
  // Nothing uses these bounds.
  CAABox bounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
  for (const CVector3f& vertex : vertices) {
    bounds.AccumulateBounds(vertex);
  }
  Triangles sorted;
  BuildTree(vertices, triangles, sorted, nodes);
  return NEW CAABoxCollisionTree(vertices, sorted, nodes, materials);
}

inline void AddTriangle(Triangles& triangles, int a, int b, int c, short material = 0) {
  triangles.push_back(CIndexedTriangle(a, b, c, material, 0));
}

// To the side of the way, or the last one where the way goes straight along the up vector.
inline CVector3f GetSide(const CVector3f& along, const CVector3f& up, CVector3f& lastSide) {
  CVector3f side = CVector3f::Cross(along, up);
  if (side.IsNormalizable()) {
    side.Normalize();
    lastSide = side;
  } else {
    side = lastSide;
  }
  return side;
}

[[gnu::always_inline]] inline void AddFlatPoints(const CMotionSpline& spline, float length, float halfWidth, float depth, CVector3f& lastSide,
                          Vertices& vertices) {
  const CVector3f side = GetSide(spline.GetTangentByLength(length), CVector3f(0.f, 1.f, 0.f), lastSide);
  const CVector3f center = spline.GetInterpolatedSplinePointByLength(length) - depth * CVector3f(0.f, 1.f, 0.f);
  vertices.push_back(center - halfWidth * side);
  vertices.push_back(center + halfWidth * side);
}

[[gnu::always_inline]] inline void AddRectangle(const CMotionSpline& spline, float length, float halfWidth, float halfHeight, CVector3f& up,
                         CVector3f& lastSide, Vertices& vertices) {
  const CVector3f center = spline.GetInterpolatedSplinePointByLength(length);
  const CVector3f side = GetSide(spline.GetTangentByLength(length), up, lastSide);
  up = CVector3f(0.f, 1.f, 0.f);
  const CVector3f across = halfWidth * side;
  const CVector3f height = halfHeight * up;
  vertices.push_back(center - across - height);
  vertices.push_back(center + across - height);
  vertices.push_back(center - across + height);
  vertices.push_back(center + across + height);
}
} // namespace

CAABoxCollisionTree* BuildCollisionMeshTreeForSpline(const CMotionSpline& spline, float stepLength, float width,
                                                     float depth, const CCollisionMaterial& top,
                                                     const CCollisionMaterial& sides,
                                                     const CCollisionMaterial& bottom) {
  if (stepLength <= 0.f) {
    return nullptr;
  }
  const float length = spline.GetLength();
  if (length <= 0.f) {
    return nullptr;
  }
  Vertices vertices;
  Triangles triangles;
  TreeNodes nodes;
  Materials materials;
  const float steps = CMath::CeilingF(length * FastReciprocalF(stepLength));
  const int count = int(steps);
  const int perLayer = count * 2 + 2;
  const float step = length * FastReciprocalF(steps);
  vertices.reserve(perLayer * 2);
  triangles.reserve(count * 8 + 4);
  nodes.reserve(1);
  materials.reserve(3);
  materials.push_back(top);
  materials.push_back(sides);
  materials.push_back(bottom);

  const float halfWidth = width * 0.5f;
  CVector3f lastSide(-1.f, 0.f, 0.f);
  float down = 0.f;
  for (int layer = 0; layer < 2; ++layer) {
    float at = 0.f;
    for (int i = 0; i < count; ++i) {
      AddFlatPoints(spline, at, halfWidth, down, lastSide, vertices);
      at += step;
    }
    AddFlatPoints(spline, length, halfWidth, down, lastSide, vertices);
    down += depth;
  }

  for (int i = 0; i < count; ++i) {
    const int first = i * 2;
    AddTriangle(triangles, first, first + 1, first + 2);
    AddTriangle(triangles, first + 1, first + 3, first + 2);
  }
  for (int i = 0; i < count; ++i) {
    const int first = perLayer + i * 2;
    AddTriangle(triangles, first, first + 2, first + 1, 2);
    AddTriangle(triangles, first + 1, first + 2, first + 3, 2);
  }
  for (int i = 0; i < count; ++i) {
    const int first = i * 2;
    const int below = first + perLayer;
    AddTriangle(triangles, below + 2, below, first + 2, 1);
    AddTriangle(triangles, below, first, first + 2, 1);
  }
  for (int i = 0; i < count; ++i) {
    const int first = i * 2 + 1;
    const int below = first + perLayer;
    AddTriangle(triangles, below, below + 2, first, 1);
    AddTriangle(triangles, below + 2, first + 2, first, 1);
  }
  AddTriangle(triangles, perLayer, perLayer + 1, 0, 1);
  AddTriangle(triangles, perLayer + 1, 1, 0, 1);
  AddTriangle(triangles, perLayer * 2 - 1, perLayer * 2 - 2, perLayer - 1, 1);
  AddTriangle(triangles, perLayer * 2 - 2, perLayer - 2, perLayer - 1, 1);
  return MakeTree(vertices, triangles, nodes, materials);
}

CAABoxCollisionTree* BuildCollisionMeshTreeForSplineCylinder(const CMotionSpline& spline, const CVector3f& firstUp,
                                                             float stepLength, float radius, float sideLength,
                                                             const CCollisionMaterial& material,
                                                             EGenerateUnderSpline generateUnder) {
  if (sideLength <= 0.f) {
    return nullptr;
  }
  if (radius <= 0.f) {
    return nullptr;
  }
  if (stepLength <= 0.f) {
    return nullptr;
  }
  const float length = spline.GetLength();
  if (length <= 0.f) {
    return nullptr;
  }
  if (!CVector3f::Cross(firstUp, spline.GetTangentByLength(0.f)).IsNormalizable()) {
    return nullptr;
  }

  Vertices vertices;
  Triangles triangles;
  TreeNodes nodes;
  Materials materials;
  const float steps = CMath::CeilingF(length * FastReciprocalF(stepLength));
  const int count = int(steps);
  const int sides = int(CMath::CeilingF(radius * kTwoPi * FastReciprocalF(sideLength)));
  const int perRing = sides + 1;
  const int ringVertices = perRing * (count + 1);
  vertices.reserve(ringVertices + 2);
  triangles.reserve((perRing * count + perRing) * 2);
  nodes.reserve(1);
  materials.assign(1, material);

  CVector3f up = firstUp;
  float at = 0.f;
  const float step = length * FastReciprocalF(steps);
  const float sideAngle = FastReciprocalF(float(perRing)) * kTwoPi;
  for (int i = 0; i <= count; ++i) {
    CVector3f center = spline.GetInterpolatedSplinePointByLength(at);
    const CVector3f along = spline.GetTangentByLength(at);
    CVector3f side = CVector3f::Cross(along, up);
    if (side.IsNormalizable()) {
      side.Normalize();
      up = CVector3f::Cross(side, along);
    }
    if (generateUnder == kGUS_Yes) {
      center = center - up * radius;
    }
    const CTransform4f xf = CTransform4f::FromColumns(-side, up, along, center);
    float angle = -kPi;
    for (int j = 0; j <= sides; ++j) {
      vertices.push_back(xf * CVector3f(CMath::FastCosR(angle) * radius, CMath::FastSinR(angle) * radius, 0.f));
      angle += sideAngle;
    }
    at = CMath::FastMin(at + step, length);
  }

  CVector3f offset(0.f, 0.f, 0.f);
  if (generateUnder == kGUS_Yes) {
    offset = -firstUp * radius;
  }
  vertices.push_back(offset + spline.GetInterpolatedSplinePointByLength(0.f));
  offset = CVector3f(0.f, 0.f, 0.f);
  if (generateUnder == kGUS_Yes) {
    offset = -up * radius;
  }
  vertices.push_back(offset + spline.GetInterpolatedSplinePointByLength(length));

  for (int i = 0; i < count; ++i) {
    const int ring = i * perRing;
    const int nextRing = (i + 1) * perRing;
    for (int j = 0; j <= sides; ++j) {
      const int next = (j + 1) % perRing;
      AddTriangle(triangles, ring + j, ring + next, nextRing + j);
      AddTriangle(triangles, ring + next, nextRing + next, nextRing + j);
    }
  }

  const int start = vertices.size() - 2;
  for (int j = 0; j < sides; ++j) {
    AddTriangle(triangles, start, j + 1, j);
  }
  AddTriangle(triangles, start, 0, sides);
  const int end = vertices.size() - 1;
  const int lastRing = ringVertices - perRing;
  for (int j = 0; j < sides; ++j) {
    AddTriangle(triangles, end, lastRing + j, lastRing + j + 1);
  }
  AddTriangle(triangles, end, ringVertices - 1, lastRing);
  return MakeTree(vertices, triangles, nodes, materials);
}

CAABoxCollisionTree* BuildCollisionMeshTreeForSplinePipe(const CMotionSpline& spline, const CVector3f& firstUp,
                                                         float stepLength, float radius, float sideLength,
                                                         float thickness, const CCollisionMaterial& material,
                                                         CAbsAngle from, CAbsAngle range) {
  if (sideLength <= 0.f || radius <= 0.f || stepLength <= 0.f) {
    return nullptr;
  }
  const float length = spline.GetLength();
  if (length <= 0.f) {
    return nullptr;
  }
  if (!CVector3f::Cross(firstUp, spline.GetTangentByLength(0.f)).IsNormalizable()) {
    return nullptr;
  }

  Vertices vertices;
  Triangles triangles;
  TreeNodes nodes;
  Materials materials;
  const float steps = CMath::CeilingF(length * FastReciprocalF(stepLength));
  const int count = int(steps);
  const bool whole = __builtin_fabsf(range.AsRadians()) < kEpsilon;
  const float arc = whole ? kTwoPi : range.AsRadians();
  // A whole one needs no points of its own for the last side.
  const int perRing = int(CMath::CeilingF(arc * radius * FastReciprocalF(sideLength))) + (whole ? 1 : 0);
  const int sides = perRing - (whole ? 0 : 1);
  const float step = length * FastReciprocalF(steps);
  const float sideAngle = arc * FastReciprocalF(float(sides));
  const int perLayer = perRing * (count + 1);
  const bool thick = thickness > kThinnest;
  int vertexCount = perLayer;
  int quads = sides * count;
  if (thick) {
    vertexCount = perLayer * 2;
    quads = (sides * count + sides) * 2;
    if (!whole) {
      quads += count * 2;
    }
  }
  vertices.reserve(vertexCount);
  triangles.reserve(quads * 2);
  nodes.reserve(1);
  materials.assign(1, material);

  const uint layers = thick ? 2 : 1;
  for (uint layer = 0; layer < layers; ++layer) {
    const float layerRadius = layer == 0 ? radius : radius + thickness;
    CVector3f up = firstUp;
    float at = 0.f;
    for (int i = 0; i <= count; ++i) {
      const CVector3f center = spline.GetInterpolatedSplinePointByLength(at);
      const CVector3f along = spline.GetTangentByLength(at);
      CVector3f side = CVector3f::Cross(along, up);
      if (side.IsNormalizable()) {
        side.Normalize();
        up = CVector3f::Cross(side, along);
      }
      const CTransform4f xf = CTransform4f::FromColumns(-side, up, along, center);
      float angle = from.AsRadians();
      for (int j = 0; j < perRing; ++j) {
        const float x = -CMath::FastCosR(angle);
        const float y = CMath::FastSinR(angle);
        vertices.push_back(xf * CVector3f(layerRadius * x, layerRadius * y, 0.f));
        angle += sideAngle;
      }
      at = CMath::FastMin(at + step, length);
    }
  }

  for (uint layer = 0; layer < layers; ++layer) {
    for (int i = 0; i < count; ++i) {
      const int ring = layer * perLayer + i * perRing;
      const int nextRing = layer * perLayer + (i + 1) * perRing;
      for (int j = 0; j < sides; ++j) {
        const int next = (j + 1) % perRing;
        if (layer == 1) {
          AddTriangle(triangles, ring + j, nextRing + j, ring + next);
          AddTriangle(triangles, ring + next, nextRing + j, nextRing + next);
        } else {
          AddTriangle(triangles, ring + j, ring + next, nextRing + j);
          AddTriangle(triangles, ring + next, nextRing + next, nextRing + j);
        }
      }
    }
  }
  if (thick) {
    // Closes the ends, and the sides of one that doesn't go all around.
    for (int j = 0; j < sides; ++j) {
      const int next = (j + 1) % perRing;
      AddTriangle(triangles, perLayer + j, next, j);
      AddTriangle(triangles, perLayer + next, next, perLayer + j);
    }
    const int innerRing = perRing * count;
    const int outerRing = vertexCount - perRing;
    for (int j = 0; j < sides; ++j) {
      const int next = (j + 1) % perRing;
      AddTriangle(triangles, outerRing + j, innerRing + j, innerRing + next);
      AddTriangle(triangles, outerRing + next, outerRing + j, innerRing + next);
    }
    if (!whole) {
      for (int i = 0; i < count; ++i) {
        const int inner = i * perRing;
        const int outer = inner + perLayer;
        AddTriangle(triangles, outer, inner, inner + perRing);
        AddTriangle(triangles, outer + perRing, outer, inner + perRing);
        const int innerEnd = (i + 1) * perRing - 1;
        const int outerEnd = innerEnd + perLayer;
        AddTriangle(triangles, outerEnd, innerEnd + perRing, innerEnd);
        AddTriangle(triangles, outerEnd + perRing, innerEnd + perRing, outerEnd);
      }
    }
  }
  return MakeTree(vertices, triangles, nodes, materials);
}

CAABoxCollisionTree* BuildCollisionMeshTreeForSplineRectangularPipe(const CMotionSpline& spline,
                                                                    const CVector3f& firstUp, float stepLength,
                                                                    float width, float height, float thickness,
                                                                    const CCollisionMaterial& material) {
  if (height <= 0.f || width <= 0.f || stepLength <= 0.f) {
    return nullptr;
  }
  const float length = spline.GetLength();
  if (length <= 0.f) {
    return nullptr;
  }
  Vertices vertices;
  Triangles triangles;
  TreeNodes nodes;
  Materials materials;
  const float steps = CMath::CeilingF(length * FastReciprocalF(stepLength));
  const int count = int(steps);
  const float step = length * FastReciprocalF(steps);
  const bool thick = thickness > 0.f;
  vertices.reserve((count * 2 + 2) * (thick ? 4 : 2));
  triangles.reserve(((thick ? 8 : 4) * count + (thick ? 8 : 0)) * 2);
  nodes.reserve(1);
  materials.assign(1, material);

  const uint layers = thick ? 2 : 1;
  for (uint layer = 0; layer < layers; ++layer) {
    CVector3f up = firstUp;
    CVector3f lastSide(-1.f, 0.f, 0.f);
    const float added = layer == 1 ? thickness : 0.f;
    const float halfHeight = height * 0.5f + added;
    const float halfWidth = width * 0.5f + added;
    float at = 0.f;
    for (int i = 0; i < count; ++i) {
      AddRectangle(spline, at, halfWidth, halfHeight, up, lastSide, vertices);
      at += step;
    }
    AddRectangle(spline, length, halfWidth, halfHeight, up, lastSide, vertices);
  }

  for (int i = 0; i < count; ++i) {
    const int at = i * 4;
    AddTriangle(triangles, at, at + 1, at + 5);
    AddTriangle(triangles, at, at + 5, at + 4);
    AddTriangle(triangles, at + 3, at + 2, at + 7);
    AddTriangle(triangles, at + 2, at + 6, at + 7);
    AddTriangle(triangles, at, at + 4, at + 2);
    AddTriangle(triangles, at + 4, at + 6, at + 2);
    AddTriangle(triangles, at + 1, at + 3, at + 7);
    AddTriangle(triangles, at + 7, at + 5, at + 1);
  }
  if (thick) {
    const int outer = vertices.size() / 2;
    for (int i = 0; i < count; ++i) {
      const int at = outer + i * 4;
      AddTriangle(triangles, at, at + 5, at + 1);
      AddTriangle(triangles, at, at + 4, at + 5);
      AddTriangle(triangles, at + 3, at + 7, at + 2);
      AddTriangle(triangles, at + 2, at + 7, at + 6);
      AddTriangle(triangles, at, at + 2, at + 4);
      AddTriangle(triangles, at + 4, at + 2, at + 6);
      AddTriangle(triangles, at + 1, at + 7, at + 3);
      AddTriangle(triangles, at + 7, at + 1, at + 5);
    }
    AddTriangle(triangles, 0, outer, outer + 1);
    AddTriangle(triangles, 0, outer + 1, 1);
    AddTriangle(triangles, 1, outer + 1, outer + 3);
    AddTriangle(triangles, 1, outer + 3, 3);
    AddTriangle(triangles, 3, outer + 3, outer + 2);
    AddTriangle(triangles, 3, outer + 2, 2);
    AddTriangle(triangles, 2, outer + 2, outer);
    AddTriangle(triangles, 2, outer, 0);
    const int innerEnd = outer - 4;
    const int outerEnd = vertices.size() - 4;
    AddTriangle(triangles, innerEnd, outerEnd + 1, outerEnd);
    AddTriangle(triangles, innerEnd, innerEnd + 1, outerEnd + 1);
    AddTriangle(triangles, innerEnd + 1, outerEnd + 3, outerEnd + 1);
    AddTriangle(triangles, innerEnd + 1, innerEnd + 3, outerEnd + 3);
    AddTriangle(triangles, innerEnd + 3, outerEnd + 2, outerEnd + 3);
    AddTriangle(triangles, innerEnd + 3, innerEnd + 2, outerEnd + 2);
    AddTriangle(triangles, innerEnd + 2, outerEnd, outerEnd + 2);
    AddTriangle(triangles, innerEnd + 2, innerEnd, outerEnd);
  }
  return MakeTree(vertices, triangles, nodes, materials);
}

COBBoxCollisionTree* BuildDynamicCollisionForPlane(const CVector3f& center, const CUnitVector3f& normal, float width,
                                                   float height, const CCollisionMaterial& material) {
  Vertices vertices;
  Triangles triangles;
  rstl::vector< COBBoxCollisionTree::CTreeNode > nodes;
  Materials materials;
  const CVector3f worldUp(0.f, 1.f, 0.f);
  const float alongNormal = CVector3f::Dot(normal, worldUp);
  CVector3f up(0.f, 0.f, 1.f);
  if (!(__builtin_fabsf(alongNormal - 1.f) < kEpsilon)) {
    const CVector3f inPlane = worldUp - normal * alongNormal;
    if (inPlane.IsNormalizable()) {
      up = inPlane.AsNormalized();
    }
  }
  materials.reserve(1);
  materials.push_back(material);
  const CVector3f side = CVector3f::Cross(up, normal);
  const float halfWidth = width * 0.5f;
  const float halfHeight = height * 0.5f;
  vertices.reserve(4);
  vertices.push_back(center + halfHeight * up + halfWidth * side);
  vertices.push_back(center + halfHeight * up - halfWidth * side);
  vertices.push_back(center - halfHeight * up - halfWidth * side);
  vertices.push_back(center - halfHeight * up + halfWidth * side);
  triangles.reserve(2);
  AddTriangle(triangles, 0, 1, 3);
  AddTriangle(triangles, 1, 2, 3);
  nodes.reserve(1);
  nodes.push_back(COBBoxCollisionTree::CTreeNode(
      COBBox(CTransform4f::FromColumns(-side, up, normal, center), CVector3f(halfWidth, halfHeight, 0.1f)), 0,
      triangles.size(), COBBoxCollisionTree::kTNT_Leaf));
  return NEW COBBoxCollisionTree(vertices, triangles, nodes, materials);
}
} // namespace NCollisionUtils
