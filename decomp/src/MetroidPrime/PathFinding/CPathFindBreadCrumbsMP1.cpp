#include "MetroidPrime/PathFinding/CPathFindBreadCrumbsMP1.hpp"

#include "Kyoto/Math/CloseEnough.hpp"

CPathFindBreadCrumbsMP1::CPathFindBreadCrumbsMP1(float minDistance) : mMinDistanceSq(minDistance * minDistance) {}

void CPathFindBreadCrumbsMP1::DropBreadCrumb(CVector3f position) {
  if (mCrumbs.size() < 16 && (mCrumbs.empty() || (position - mCrumbs.back()).MagSquared() > mMinDistanceSq)) {
    mCrumbs.push_back(position);
  }
}

CVector3f CPathFindBreadCrumbsMP1::FollowBreadCrumbTrail(CVector3f position, CVector3f direction) {
  while (!mCrumbs.empty()) {
    const CVector3f delta = mCrumbs.back() - position;
    if (!close_enough(delta, CVector3f::skZeroVector, 0.01f) && CVector3f::Dot(direction, delta) > 0.f &&
        delta.IsNormalizable()) {
      return delta.AsNormalized();
    }
    mCrumbs.pop_back();
  }
  return CVector3f::skZeroVector;
}
