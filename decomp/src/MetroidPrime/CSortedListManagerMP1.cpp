#include "MetroidPrime/CSortedListManagerMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "rstl/algorithm.hpp"

namespace SLMP1 {

static inline float GetPoint(ESortedLists list, const CAABox& box) {
  return reinterpret_cast< const float* >(&box)[list];
}

static inline uint IndexOf(const CActorMP1& actor) { return actor.GetUniqueId().Value(); }

SNode::SNode()
: mComponent(nullptr)
, mBox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f))
, mNext(kNoObject)
, mPopulated(false) {}

SNode::SNode(CActorMP1* actor, const CAABox& box)
: mComponent(actor)
, mBox(box)
, mSelfIndices{kNoObject, kNoObject, kNoObject, kNoObject, kNoObject, kNoObject}
, mNext(kNoObject)
, mPopulated(true) {}

CSortedListManagerMP1::CSortedListManagerMP1() { Reset(); }

void CSortedListManagerMP1::Reset() {
  const SNode none;
  for (uint i = 0; i < kMaxObjects; ++i) {
    mNodes[i] = none;
  }
  const SSortedList empty;
  for (int i = 0; i < kNumLists; ++i) {
    mSortedLists[i] = empty;
  }
}

bool CSortedListManagerMP1::ActorInLists(const CActorMP1* actor) const {
  return actor != nullptr && mNodes[IndexOf(*actor)].mPopulated;
}

uint CSortedListManagerMP1::FindInListLower(ESortedLists list, float value) const {
  const SSortedList& sorted = mSortedLists[list];
  ulong first = 0;
  for (ulong count = sorted.mSize; count != 0;) {
    const ulong half = count / 2;
    if (mNodes[sorted.mIds[first + half]].GetPoint(list) < value) {
      first += half + 1;
      count -= half + 1;
    } else {
      count = half;
    }
  }
  return uint(first);
}

uint CSortedListManagerMP1::FindInListUpper(ESortedLists list, float value) const {
  const SSortedList& sorted = mSortedLists[list];
  ulong first = 0;
  for (ulong count = sorted.mSize; count != 0;) {
    const ulong half = count / 2;
    if (mNodes[sorted.mIds[first + half]].GetPoint(list) > value) {
      count = half;
    } else {
      first += half + 1;
      count -= half + 1;
    }
  }
  return uint(first);
}

void CSortedListManagerMP1::InsertInList(ESortedLists list, SNode& node) {
  SSortedList& sorted = mSortedLists[list];
  const uint first = FindInListLower(list, node.GetPoint(list));
  for (ulong i = sorted.mSize; i > first; --i) {
    mNodes[sorted.mIds[i - 1]].mSelfIndices[list] = uint(i);
    sorted.mIds[i] = sorted.mIds[i - 1];
  }
  sorted.mIds[first] = IndexOf(*node.mComponent);
  ++sorted.mSize;
  node.mSelfIndices[list] = first;
}

void CSortedListManagerMP1::RemoveFromList(ESortedLists list, uint index) {
  SSortedList& sorted = mSortedLists[list];
  for (ulong i = index; i < sorted.mSize - 1; ++i) {
    mNodes[sorted.mIds[i + 1]].mSelfIndices[list] = uint(i);
    sorted.mIds[i] = sorted.mIds[i + 1];
  }
  --sorted.mSize;
}

void CSortedListManagerMP1::MoveInList(ESortedLists list, uint index) {
  SSortedList& sorted = mSortedLists[list];
  while (true) {
    uint to;
    if (index != 0 &&
        mNodes[sorted.mIds[index - 1]].GetPoint(list) > mNodes[sorted.mIds[index]].GetPoint(list)) {
      to = index - 1;
    } else if (index < sorted.mSize - 1 &&
               mNodes[sorted.mIds[index + 1]].GetPoint(list) < mNodes[sorted.mIds[index]].GetPoint(list)) {
      to = index + 1;
    } else {
      return;
    }
    mNodes[sorted.mIds[to]].mSelfIndices[list] = index;
    mNodes[sorted.mIds[index]].mSelfIndices[list] = to;
    const uint id = sorted.mIds[to];
    sorted.mIds[to] = sorted.mIds[index];
    sorted.mIds[index] = id;
    index = to;
  }
}

void CSortedListManagerMP1::Insert(CActorMP1* actor, const CAABox& box) {
  if (mNodes[IndexOf(*actor)].mPopulated) {
    Move(actor, box);
    return;
  }
  SNode node(actor, box);
  InsertInList(kSL_MinX, node);
  InsertInList(kSL_MaxX, node);
  InsertInList(kSL_MinY, node);
  InsertInList(kSL_MaxY, node);
  InsertInList(kSL_MinZ, node);
  InsertInList(kSL_MaxZ, node);
  mNodes[IndexOf(*actor)] = node;
}

void CSortedListManagerMP1::Move(const CActorMP1* actor, const CAABox& box) {
  SNode& node = mNodes[IndexOf(*actor)];
  node.mBox = box;
  MoveInList(kSL_MinX, node.mSelfIndices[kSL_MinX]);
  MoveInList(kSL_MaxX, node.mSelfIndices[kSL_MaxX]);
  MoveInList(kSL_MinY, node.mSelfIndices[kSL_MinY]);
  MoveInList(kSL_MaxY, node.mSelfIndices[kSL_MaxY]);
  MoveInList(kSL_MinZ, node.mSelfIndices[kSL_MinZ]);
  MoveInList(kSL_MaxZ, node.mSelfIndices[kSL_MaxZ]);
}

void CSortedListManagerMP1::Remove(const CActorMP1* actor) {
  SNode& node = mNodes[IndexOf(*actor)];
  if (node.mPopulated) {
    RemoveFromList(kSL_MinX, node.mSelfIndices[kSL_MinX]);
    RemoveFromList(kSL_MaxX, node.mSelfIndices[kSL_MaxX]);
    RemoveFromList(kSL_MinY, node.mSelfIndices[kSL_MinY]);
    RemoveFromList(kSL_MaxY, node.mSelfIndices[kSL_MaxY]);
    RemoveFromList(kSL_MinZ, node.mSelfIndices[kSL_MinZ]);
    RemoveFromList(kSL_MaxZ, node.mSelfIndices[kSL_MaxZ]);
    node.mPopulated = false;
  }
}

void CSortedListManagerMP1::AddToLinkedList(uint id, uint& head, uint& tail) const {
  if (head == kNoObject) {
    mNodes[id].mNext = kNoObject;
    head = id;
    tail = id;
  } else if (mNodes[id].mNext == kNoObject && tail != id) {
    mNodes[id].mNext = head;
    head = id;
  }
}

uint CSortedListManagerMP1::CalculateIntersections(ESortedLists min, ESortedLists max, uint firstMin, uint lastMin,
                                                   uint firstMax, uint lastMax, ESortedLists min1, ESortedLists max1,
                                                   ESortedLists min2, ESortedLists max2, const CAABox& box) const {
  const SSortedList& sortedMin = mSortedLists[min];
  const SSortedList& sortedMax = mSortedLists[max];
  uint head = kNoObject;
  uint tail = kNoObject;
  for (uint i = firstMin; i < lastMin; ++i) {
    AddToLinkedList(sortedMin.mIds[i], head, tail);
  }
  for (uint i = firstMax; i < lastMax; ++i) {
    AddToLinkedList(sortedMax.mIds[i], head, tail);
  }
  // Those that begin before the box and end after it: from the side with fewer to look at.
  if (firstMin < sortedMax.mSize - lastMax) {
    for (uint i = 0; i < firstMin; ++i) {
      const uint id = sortedMin.mIds[i];
      if (mNodes[id].GetPoint(max) > GetPoint(max, box)) {
        AddToLinkedList(id, head, tail);
      }
    }
  } else {
    for (uint i = lastMax; i < sortedMax.mSize; ++i) {
      const uint id = sortedMax.mIds[i];
      if (mNodes[id].GetPoint(min) < GetPoint(min, box)) {
        AddToLinkedList(id, head, tail);
      }
    }
  }
  for (uint* id = &head; *id != kNoObject;) {
    const SNode& node = mNodes[*id];
    if (node.GetPoint(min1) > GetPoint(max1, box) || node.GetPoint(max1) < GetPoint(min1, box) ||
        node.GetPoint(min2) > GetPoint(max2, box) || node.GetPoint(max2) < GetPoint(min2, box)) {
      *id = node.mNext;
      node.mNext = kNoObject;
    } else {
      id = &node.mNext;
    }
  }
  return head;
}

void CSortedListManagerMP1::ClearIntersectionArray(uint head) const {
  while (head != kNoObject) {
    head = TakeNext(head);
  }
}

uint CSortedListManagerMP1::ConstructIntersectionArray(const CAABox& box) const {
  const uint firstMin = FindInListLower(kSL_MinX, box.GetMinPoint().GetX());
  const uint lastMin = FindInListUpper(kSL_MinX, box.GetMaxPoint().GetX());
  const uint firstMax = FindInListLower(kSL_MaxX, box.GetMinPoint().GetX());
  const uint lastMax = FindInListUpper(kSL_MaxX, box.GetMaxPoint().GetX());
  return CalculateIntersections(kSL_MinX, kSL_MaxX, firstMin, lastMin, firstMax, lastMax, kSL_MinY, kSL_MaxY, kSL_MinZ,
                                kSL_MaxZ, box);
}

void CSortedListManagerMP1::BuildNearList(rstl::reserved_vector< TUniqueId, 1024 >& out, const CAABox& box,
                                          const CMaterialFilterMP1& filter, const CActorMP1* actor) const {
  for (uint id = ConstructIntersectionArray(box); id != kNoObject; id = TakeNext(id)) {
    const CActorMP1* const other = mNodes[id].mComponent;
    if (other != actor && filter.Passes(other->GetMaterialList())) {
      out.push_back(other->GetUniqueId());
    }
  }
}

void CSortedListManagerMP1::BuildNearList(rstl::reserved_vector< TUniqueId, 1024 >& out, const CActorMP1& actor,
                                          const CAABox& box) const {
  const CMaterialFilterMP1& filter = actor.GetMaterialFilter();
  for (uint id = ConstructIntersectionArray(box); id != kNoObject; id = TakeNext(id)) {
    const CActorMP1* const other = mNodes[id].mComponent;
    if (other != &actor && filter.Passes(other->GetMaterialList()) &&
        other->GetMaterialFilter().Passes(actor.GetMaterialList())) {
      out.push_back(other->GetUniqueId());
    }
  }
}

void CSortedListManagerMP1::BuildNearList(rstl::reserved_vector< TUniqueId, 1024 >& out, const CVector3f& pos,
                                          const CVector3f& dir, float length, const CMaterialFilterMP1& filter,
                                          const CActorMP1* actor) const {
  if (length == 0.f) {
    length = 8000.f;
  }
  const CVector3f end = pos + dir * length;
  const CAABox box(CVector3f(rstl::min_val(end.GetX(), pos.GetX()), rstl::min_val(end.GetY(), pos.GetY()),
                             rstl::min_val(end.GetZ(), pos.GetZ())),
                   CVector3f(rstl::max_val(end.GetX(), pos.GetX()), rstl::max_val(end.GetY(), pos.GetY()),
                             rstl::max_val(end.GetZ(), pos.GetZ())));
  BuildNearList(out, box, filter, actor);
}

} // namespace SLMP1
