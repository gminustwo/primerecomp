#include "MetroidPrime/PathFinding/NPathFindPoint.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"

namespace NPathFindPoint {

CPFPoint::CPFPoint(CInputStream& in) : mPosition(in), xc_(in) {
  mFlags = in.ReadUint32();
  mNumLinks = in.ReadInt32();
  mLinks = reinterpret_cast< int* >(ulong(in.ReadUint32()));
  mLinkCosts = reinterpret_cast< float* >(ulong(in.ReadUint32()));
  x30_ = in.ReadBool();
}

void CPFPoint::Fixup(const CPFArea& area) {
  if (mNumLinks != 0) {
    mLinks = area.LoadedPointLinks() + int(reinterpret_cast< long >(mLinks));
    mLinkCosts = area.LoadedPointLinkCosts() + int(reinterpret_cast< long >(mLinkCosts));
  } else {
    mLinks = nullptr;
    mLinkCosts = nullptr;
  }
}

namespace {
inline bool IsDearer(const CPFPointSearchNode* a, const CPFPointSearchNode* b) {
  return a->mCost + a->mHeuristic > b->mCost + b->mHeuristic;
}

// The last of them goes up to where it belongs.
inline void PushHeap(CPFPointSearchNode** first, CPFPointSearchNode** last) {
  const long count = last - first;
  if (count < 2) {
    return;
  }
  long hole = count - 1;
  long parent = (count - 2) / 2;
  CPFPointSearchNode* const node = first[hole];
  if (!IsDearer(first[parent], node)) {
    return;
  }
  do {
    first[hole] = first[parent];
    hole = parent;
    parent = (parent - 1) / 2;
  } while (hole > 0 && IsDearer(first[parent], node));
  first[hole] = node;
}

// The first of them becomes the last.
inline void PopHeap(CPFPointSearchNode** first, CPFPointSearchNode** last) {
  const long count = last - first;
  if (count < 2) {
    return;
  }
  CPFPointSearchNode* const node = last[-1];
  last[-1] = first[0];
  if (count == 2) {
    first[0] = node;
    return;
  }
  long hole = 0;
  long child = 2;
  while (child < count) {
    if (child == count - 1 || IsDearer(first[child], first[child - 1])) {
      --child;
    }
    if (!IsDearer(node, first[child])) {
      break;
    }
    first[hole] = first[child];
    hole = child;
    child = 2 * child + 2;
  }
  first[hole] = node;
}
} // namespace

CPFPointSearchList::CPFPointSearchList(int numPoints) : mNumPoints(numPoints), mNodes(numPoints, CPFPointSearchNode()) {
  mOpen.reserve(numPoints);
}

void CPFPointSearchList::Clear() {
  mNodes.assign(mNumPoints, CPFPointSearchNode());
  mOpen.clear();
}

CPFPointSearchNode* CPFPointSearchList::SearchNode(int index) { return &mNodes[index]; }

void CPFPointSearchList::Push(CPFPointSearchNode* node) {
  mOpen.push_back(node);
  PushHeap(mOpen.data(), mOpen.data() + mOpen.size());
}

CPFPointSearchNode* CPFPointSearchList::Pop() {
  CPFPointSearchNode* const node = mOpen[0];
  PopHeap(mOpen.data(), mOpen.data() + mOpen.size());
  mOpen.pop_back();
  return node;
}

void CPFPointSearchList::Update(CPFPointSearchNode* node) {
  for (int i = 0; i < mOpen.size(); ++i) {
    if (mOpen[i]->mIndex == node->mIndex) {
      PushHeap(mOpen.data(), mOpen.data() + i + 1);
    }
  }
}

uint CPFPointSearchList::GetDataSize() {
  return sizeof(int) + mNodes.size() * sizeof(CPFPointSearchNode) + mOpen.size() * sizeof(CPFPointSearchNode*);
}

} // namespace NPathFindPoint
