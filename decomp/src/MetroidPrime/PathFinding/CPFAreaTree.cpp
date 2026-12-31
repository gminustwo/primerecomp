#include "MetroidPrime/PathFinding/CPFAreaTree.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"

CPFAreaTree::CPFAreaTree(CPFArea& area, CInputStream& in) : mNumChildren(in.ReadInt32()), mBounds(in), mCenter(in) {
  for (int i = 0; i < 4; ++i) {
    mChildren[i] = i < mNumChildren ? area.LoadedTree() + in.ReadInt32() : nullptr;
  }
  const int count = in.ReadInt32();
  const int first = in.ReadInt32();
  mRegions.set(count, mNumChildren == 0 && area.GetNumRegions() != 0 ? area.LoadedTreeRegions() + first : nullptr);
}

CPFAreaTree::CPFAreaTree(CPFArea& area, const CPFAreaTree& other, const CPFArea& otherArea)
: mNumChildren(other.mNumChildren), mBounds(other.mBounds), mCenter(other.mCenter) {
  for (int i = 0; i < 4; ++i) {
    mChildren[i] =
        i < mNumChildren ? area.LoadedTree() + int(other.mChildren[i] - otherArea.LoadedTree()) : nullptr;
  }
  mRegions.set(other.mRegions.size(),
               mNumChildren == 0 && area.GetNumRegions() != 0
                   ? area.LoadedTreeRegions() + int(other.mRegions.data() - otherArea.LoadedTreeRegions())
                   : nullptr);
}

int CPFAreaTree::GetChildIndex(const CVector3f& point) const {
  if (mNumChildren == 2) {
    return point.GetY() > mCenter.GetY() ? 1 : 0;
  }
  if (mNumChildren == 4) {
    int index = point.GetX() > mCenter.GetX() ? 1 : 0;
    if (point.GetZ() > mCenter.GetZ()) {
      index |= 2;
    }
    return index;
  }
  return 0;
}

const CPFAreaTree* CPFAreaTree::GetLeafNodeAtPos(const CVector3f& point) const {
  const CPFAreaTree* at = this;
  while (at->mNumChildren != 0) {
    at = at->mChildren[at->GetChildIndex(point)];
  }
  return at;
}

CPFAreaTree::TRegionList* CPFAreaTree::RegionList(const CVector3f& point) {
  return &const_cast< CPFAreaTree* >(GetLeafNodeAtPos(point))->mRegions;
}

void CPFAreaTree::RegionListList(TRegionLists& lists, const CVector3f& point, float padding) {
  if (mNumChildren == 0) {
    lists.reserve_by_double_for_push_back_if_overflowed();
    lists.push_back(&mRegions);
    return;
  }
  for (int i = 0; i < mNumChildren; ++i) {
    CPFAreaTree* const child = mChildren[i];
    const CVector3f& min = child->mBounds.GetMinPoint();
    const CVector3f& max = child->mBounds.GetMaxPoint();
    if (point.GetX() >= min.GetX() - padding && point.GetX() <= max.GetX() + padding &&
        point.GetY() >= min.GetY() - padding && point.GetY() <= max.GetY() + padding &&
        point.GetZ() >= min.GetZ() - padding && point.GetZ() <= max.GetZ() + padding) {
      child->RegionListList(lists, point, padding);
    }
  }
}

void CPFAreaTree::RegionListList(TRegionLists& lists, const CAABox& box) {
  if (mNumChildren == 0) {
    lists.reserve_by_double_for_push_back_if_overflowed();
    lists.push_back(&mRegions);
    return;
  }
  for (int i = 0; i < mNumChildren; ++i) {
    CPFAreaTree* const child = mChildren[i];
    if (child->mBounds.DoBoundsOverlap(box)) {
      child->RegionListList(lists, box);
    }
  }
}
