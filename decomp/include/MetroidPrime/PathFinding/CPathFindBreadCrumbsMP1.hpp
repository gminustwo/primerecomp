#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Where someone went, to find the way back.
class CPathFindBreadCrumbsMP1 {
public:
  explicit CPathFindBreadCrumbsMP1(float minDistance);

  inline void Clear() { mCrumbs.clear(); }
  void DropBreadCrumb(CVector3f position);
  // The direction to the last crumb that is ahead; zero when there is none.
  CVector3f FollowBreadCrumbTrail(CVector3f position, CVector3f direction);

private:
  float mMinDistanceSq; // between two crumbs
  rstl::reserved_vector< CVector3f, 16 > mCrumbs;
};
