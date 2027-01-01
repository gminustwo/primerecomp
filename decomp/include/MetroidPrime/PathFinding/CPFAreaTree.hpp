#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/PathFinding/prereserved_vector.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "types.h"

class CInputStream;
class CPFArea;
class CPFRegion;

// Which regions are near a point: a tree of boxes that are halved or quartered.
class CPFAreaTree {
public:
  typedef prereserved_vector< CPFRegion* > TRegionList; // the names are guesses
  typedef rstl::growable_reserved_vector< TRegionList*, 64 > TRegionLists;

  CPFAreaTree(CPFArea& area, CInputStream& in);
  CPFAreaTree(CPFArea& area, const CPFAreaTree& other, const CPFArea& otherArea);
  inline CPFAreaTree(const CPFAreaTree& other)
  : mNumChildren(other.mNumChildren), mBounds(other.mBounds), mCenter(other.mCenter), mRegions(other.mRegions) {
    for (int i = 0; i < 4; ++i) {
      mChildren[i] = mNumChildren > 0 ? other.mChildren[i] : nullptr;
    }
  }

  int GetChildIndex(const CVector3f& point) const;
  const CPFAreaTree* GetLeafNodeAtPos(const CVector3f& point) const;
  TRegionList* RegionList(const CVector3f& point);
  void RegionListList(TRegionLists& lists, const CVector3f& point, float padding);
  void RegionListList(TRegionLists& lists, const CAABox& box);

private:
  int mNumChildren; // 0, 2 or 4
  CAABox mBounds;
  CVector3f mCenter;
  CPFAreaTree* mChildren[4];
  TRegionList mRegions; // only a leaf's
};
CHECK_SIZEOF(CPFAreaTree, 0x58);
