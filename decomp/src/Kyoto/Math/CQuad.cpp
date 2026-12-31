#include "Kyoto/Math/CQuad.hpp"

#include "Kyoto/Math/CLineSeg.hpp"
#include "Kyoto/Math/CTri.hpp"

extern "C" void qsort(void* base, size_t count, size_t size,
                      int (*compare)(const void*, const void*));

CQuad::CQuad(const CVector3f& a, const CVector3f& b, const CVector3f& c, const CVector3f& d)
: mPlane(a, b, c), mPoints{a, b, c, d} {}

CLineSeg CQuad::GetEdge(EEdgeId edge) const {
  switch (edge) {
  default:
  case kEI_Edge01:
    return CLineSeg(mPoints[0], mPoints[1]);
  case kEI_Edge12:
    return CLineSeg(mPoints[1], mPoints[2]);
  case kEI_Edge23:
    return CLineSeg(mPoints[2], mPoints[3]);
  case kEI_Edge30:
    return CLineSeg(mPoints[3], mPoints[0]);
  case kEI_Diagonal02:
    return CLineSeg(mPoints[0], mPoints[2]);
  case kEI_Diagonal13:
    return CLineSeg(mPoints[1], mPoints[3]);
  }
}

CTri CQuad::GetTriangle(EEdgeId edge) const {
  switch (edge) {
  default:
  case kEI_Edge01:
  case kEI_Diagonal02:
    return CTri(mPoints[0], mPoints[1], mPoints[2]);
  case kEI_Edge12:
  case kEI_Diagonal13:
    return CTri(mPoints[1], mPoints[2], mPoints[3]);
  case kEI_Edge23:
    return CTri(mPoints[2], mPoints[3], mPoints[0]);
  case kEI_Edge30:
    return CTri(mPoints[3], mPoints[0], mPoints[1]);
  }
}

// Only looks at the first three points of each quad, as the game does.
CQuad::EEdgeId CQuad::GetSharedEdge(const CQuad& other) const {
  const CVector3f* points[4] = {&mPoints[0], &mPoints[1], &mPoints[2], &mPoints[3]};
  const CVector3f* otherPoints[4] = {&other.mPoints[0], &other.mPoints[1], &other.mPoints[2],
                                     &other.mPoints[3]};
  int first = -1;
  int second = -1;
  int otherFirst = -1;
  int otherSecond = -1;
  for (int i = 0; i < 3 && second == -1; ++i) {
    for (int j = 0; j < 3 && second == -1; ++j) {
      if (*points[i] == *otherPoints[j]) {
        if (first == -1) {
          first = i;
          otherFirst = j;
        } else {
          second = i;
          otherSecond = j;
        }
      }
    }
  }
  if (__builtin_abs(first - second) == 1 && __builtin_abs(otherFirst - otherSecond) == 1 &&
      second == kEI_None) {
    return kEI_None;
  }
  return static_cast< EEdgeId >(first);
}

// Only looks at the first three points of each quad, as the game does.
int CQuad::GetSharedPoint(const CQuad& other) const {
  const CVector3f* points[4] = {&mPoints[0], &mPoints[1], &mPoints[2], &mPoints[3]};
  const CVector3f* otherPoints[4] = {&other.mPoints[0], &other.mPoints[1], &other.mPoints[2],
                                     &other.mPoints[3]};
  int shared = -1;
  for (int i = 0; i < 3 && shared == -1; ++i) {
    for (int j = 0; j < 3 && shared == -1; ++j) {
      if (*points[i] == *otherPoints[j]) {
        shared = i;
      }
    }
  }
  return shared == -1 ? 6 : shared;
}

// How many of the next three distances equal the one before them.
static inline int CountEqual(const CQuadPntInfo* infos) {
  int i = 0;
  for (; i < 3; ++i) {
    if (infos[i].GetDistanceSquared() != infos[i + 1].GetDistanceSquared()) {
      break;
    }
  }
  return i;
}

// After the first run of equal corners the count goes on past the array's end, as in the game.
int CQuad::GetState() const {
  CQuadPntInfo infos[4] = {
      CQuadPntInfo(mPoints[0], 0, (mPoints[0] - mPoints[0]).MagSquared()),
      CQuadPntInfo(mPoints[1], 1, (mPoints[1] - mPoints[0]).MagSquared()),
      CQuadPntInfo(mPoints[2], 2, (mPoints[2] - mPoints[0]).MagSquared()),
      CQuadPntInfo(mPoints[3], 3, (mPoints[3] - mPoints[0]).MagSquared()),
  };
  qsort(infos, 4, sizeof(CQuadPntInfo), CQuadPntInfo::Compare);
  const int first = CountEqual(infos);
  if (first == 3) {
    return 0;
  }
  const int next = CountEqual(infos + first);
  if (next < 2) {
    return 0;
  }
  if (next == 2) {
    return 1;
  }
  return next == 3 ? 2 : 0;
}

int CQuadPntInfo::Compare(const void* a, const void* b) {
  const float distanceA = static_cast< const CQuadPntInfo* >(a)->mDistanceSquared;
  const float distanceB = static_cast< const CQuadPntInfo* >(b)->mDistanceSquared;
  if (distanceA < distanceB) {
    return -1;
  }
  return distanceB < distanceA ? 1 : 0;
}
