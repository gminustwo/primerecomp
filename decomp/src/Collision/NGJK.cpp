#include "Collision/NGJK.hpp"

namespace NGJK {
static const float kEpsilon = 1e-5f; // the name is a guess

// Out of the line through the origin, at a right angle. The name is a guess.
static inline CVector3f TowardOrigin(const CVector3f& edge, const CVector3f& toOrigin) {
  return CVector3f::Cross(edge, CVector3f::Cross(toOrigin, edge));
}

static inline bool NearestOnLine(TSimplex& simplex, CVector3f& direction) {
  const CVector3f edge = simplex[0] - simplex[1];
  const CVector3f toOrigin = -simplex[1];
  const float along = CVector3f::Dot(edge, toOrigin);
  if (__builtin_fabsf(along) < kEpsilon) {
    return true;
  }
  if (along > 0.f) {
    direction = TowardOrigin(edge, toOrigin);
  } else {
    simplex.erase(simplex.begin(), simplex.begin() + 1);
    direction = toOrigin;
  }
  return false;
}

// The names of the static functions are guesses.
static bool NearestOnTriangle(TSimplex& simplex, CVector3f& direction) {
  const CVector3f edge0 = simplex[0] - simplex[2];
  const CVector3f edge1 = simplex[1] - simplex[2];
  const CVector3f toOrigin = -simplex[2];
  const CVector3f normal = CVector3f::Cross(edge0, edge1);
  if (CVector3f::Dot(CVector3f::Cross(edge0, normal), toOrigin) > 0.f) {
    if (CVector3f::Dot(edge0, toOrigin) > 0.f) {
      direction = TowardOrigin(edge0, toOrigin);
      simplex.erase(simplex.begin() + 1, simplex.begin() + 2);
      return false;
    }
  } else if (CVector3f::Dot(CVector3f::Cross(normal, edge1), toOrigin) < 0.f) {
    const float height = CVector3f::Dot(normal, toOrigin);
    if (__builtin_fabsf(height) < kEpsilon) {
      return true;
    }
    direction = height > 0.f ? normal : -normal;
    return false;
  }
  if (CVector3f::Dot(edge1, toOrigin) > 0.f) {
    direction = TowardOrigin(edge1, toOrigin);
    simplex.erase(simplex.begin(), simplex.begin() + 1);
  } else {
    simplex.erase(simplex.begin(), simplex.begin() + 1);
    simplex.erase(simplex.begin(), simplex.begin() + 1);
    direction = toOrigin;
  }
  return false;
}

static inline bool NearestOnTetrahedron(TSimplex& simplex, CVector3f& direction) {
  const CVector3f edge0 = simplex[0] - simplex[3];
  const CVector3f edge1 = simplex[1] - simplex[3];
  const CVector3f edge2 = simplex[2] - simplex[3];
  const CVector3f toOrigin = -simplex[3];
  const CVector3f normal01 = CVector3f::Cross(edge0, edge1);
  const CVector3f normal12 = CVector3f::Cross(edge1, edge2);
  const CVector3f normal20 = CVector3f::Cross(edge2, edge0);
  const float side = CMath::FastFSel(CVector3f::Dot(edge2, normal01), 1.f, -1.f);
  if (__builtin_fabsf(side) < kEpsilon) {
    return true;
  }
  if (CVector3f::Dot(normal01 * -side, toOrigin) > 0.f) {
    simplex.erase(simplex.begin() + 2, simplex.begin() + 3);
  } else if (CVector3f::Dot(normal12 * -side, toOrigin) > 0.f) {
    simplex.erase(simplex.begin(), simplex.begin() + 1);
  } else if (CVector3f::Dot(normal20 * -side, toOrigin) > 0.f) {
    simplex.erase(simplex.begin() + 1, simplex.begin() + 2);
  } else {
    return true;
  }
  return NearestOnTriangle(simplex, direction);
}

bool NearestSimplex(TSimplex& simplex, CVector3f& direction) {
  switch (simplex.size()) {
  case 2:
    return NearestOnLine(simplex, direction);
  case 3:
    return NearestOnTriangle(simplex, direction);
  case 4:
    return NearestOnTetrahedron(simplex, direction);
  default:
    return false;
  }
}
} // namespace NGJK
