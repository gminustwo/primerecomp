#include "MetroidPrime/CSortedListManager.hpp"

#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CNearList.hpp"
#include "rstl/TSignal.hpp"

namespace SL {

static inline float GetPoint(ESortedLists list, const CAABox& box) {
  return reinterpret_cast< const float* >(&box)[list];
}

static inline uint IndexOf(const CGameObjectComponent& component) { return component.GetUniqueId().Value(); }

static inline CAABox BoxAround(const CVector3f& a, const CVector3f& b) {
  return CAABox(CVector3f::ByElementMin(a, b), CVector3f::ByElementMax(a, b));
}

SNode::SNode()
: mComponent(nullptr)
, mBox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f))
, mSelfIndices{kNoObject, kNoObject, kNoObject, kNoObject, kNoObject, kNoObject}
, mNext(kNoObject)
, mPopulated(false) {}

SNode::SNode(CGameObjectComponent* component, const CAABox& box)
: mComponent(component)
, mBox(box)
, mSelfIndices{kNoObject, kNoObject, kNoObject, kNoObject, kNoObject, kNoObject}
, mNext(kNoObject)
, mPopulated(true) {}

CSortedListManager::CSortedListManager() : mRoundRobinId(0) { Reset(); }

void CSortedListManager::Reset() {
  for (uint i = 0; i < kMaxObjects; ++i) {
    mNodes[i] = SNode();
  }
  const SSortedList empty;
  for (int i = 0; i < kNumLists; ++i) {
    mSortedLists[i] = empty;
  }
}

void CSortedListManager::IncrementRoundRobinUniqueId() { mRoundRobinId = (mRoundRobinId + 16) & 0xfffd; }

bool CSortedListManager::ActorInLists(const CGameObjectComponent* component) const {
  return component != nullptr && mNodes[IndexOf(*component)].mPopulated;
}

int CSortedListManager::FindInListLower(ESortedLists list, float value) const {
  const SSortedList& sorted = mSortedLists[list];
  int low = 0;
  int high = int(sorted.mSize) - 1;
  while (low < high) {
    const int middle = (low + high + 1) / 2;
    if (mNodes[sorted.mIds[middle]].GetPoint(list) < value) {
      low = middle;
    } else {
      high = middle - 1;
    }
  }
  return low;
}

int CSortedListManager::FindInListUpper(ESortedLists list, float value) const {
  const SSortedList& sorted = mSortedLists[list];
  int low = 0;
  int high = int(sorted.mSize) - 1;
  while (low < high) {
    const int middle = (low + high) / 2;
    if (mNodes[sorted.mIds[middle]].GetPoint(list) > value) {
      high = middle;
    } else {
      low = middle + 1;
    }
  }
  return low;
}

void CSortedListManager::InsertInList(ESortedLists list, SNode& node) {
  SSortedList& sorted = mSortedLists[list];
  int count = int(sorted.mSize);
  int first = 0;
  while (count > 0) {
    const int half = count / 2;
    const int middle = first + half;
    if (mNodes[sorted.mIds[middle]].GetPoint(list) < node.GetPoint(list)) {
      first = middle + 1;
      count = count - half - 1;
    } else {
      count = half;
    }
  }
  for (int i = int(sorted.mSize); i > first; --i) {
    mNodes[sorted.mIds[i - 1]].mSelfIndices[list] = uint(i);
    sorted.mIds[i] = sorted.mIds[i - 1];
  }
  sorted.mIds[first] = IndexOf(*node.mComponent);
  ++sorted.mSize;
  node.mSelfIndices[list] = uint(first);
}

void CSortedListManager::RemoveFromList(ESortedLists list, uint index) {
  SSortedList& sorted = mSortedLists[list];
  for (uint i = index; i < sorted.mSize - 1; ++i) {
    mNodes[sorted.mIds[i + 1]].mSelfIndices[list] = i;
    sorted.mIds[i] = sorted.mIds[i + 1];
  }
  --sorted.mSize;
}

void CSortedListManager::MoveInList(ESortedLists list, uint index) {
  SSortedList& sorted = mSortedLists[list];
  while (index != 0 &&
         mNodes[sorted.mIds[index - 1]].GetPoint(list) > mNodes[sorted.mIds[index]].GetPoint(list)) {
    mNodes[sorted.mIds[index - 1]].mSelfIndices[list] = index;
    mNodes[sorted.mIds[index]].mSelfIndices[list] = index - 1;
    const uint id = sorted.mIds[index - 1];
    sorted.mIds[index - 1] = sorted.mIds[index];
    sorted.mIds[index] = id;
    --index;
  }
  while (index < sorted.mSize - 1 &&
         mNodes[sorted.mIds[index]].GetPoint(list) > mNodes[sorted.mIds[index + 1]].GetPoint(list)) {
    mNodes[sorted.mIds[index + 1]].mSelfIndices[list] = index;
    mNodes[sorted.mIds[index]].mSelfIndices[list] = index + 1;
    const uint id = sorted.mIds[index + 1];
    sorted.mIds[index + 1] = sorted.mIds[index];
    sorted.mIds[index] = id;
    ++index;
  }
}

void CSortedListManager::Insert(CGameObjectComponent* component, const CAABox& bounds) {
  if (mNodes[IndexOf(*component)].mPopulated) {
    Move(component, bounds);
    return;
  }
  SNode node(component, bounds);
  InsertInList(kSL_MinX, node);
  InsertInList(kSL_MaxX, node);
  mNodes[IndexOf(*component)] = node;
}

void CSortedListManager::Move(const CGameObjectComponent* component, const CAABox& bounds) {
  SNode& node = mNodes[IndexOf(*component)];
  node.mBox = bounds;
  MoveInList(kSL_MinX, node.mSelfIndices[kSL_MinX]);
  MoveInList(kSL_MaxX, node.mSelfIndices[kSL_MaxX]);
}

void CSortedListManager::Remove(CGameObjectComponent& component) { RemoveObject(&component); }

void CSortedListManager::RemoveObject(const CGameObjectComponent* component) {
  SNode& node = mNodes[IndexOf(*component)];
  if (node.mPopulated) {
    RemoveFromList(kSL_MinX, node.mSelfIndices[kSL_MinX]);
    RemoveFromList(kSL_MaxX, node.mSelfIndices[kSL_MaxX]);
    node.mPopulated = false;
  }
}

void CSortedListManager::AddToLinkedList(uint id, uint& head, uint& tail) const {
  if (head == kNoObject) {
    mNodes[id].mNext = kNoObject;
    head = id;
    tail = id;
  } else if (mNodes[id].mNext == kNoObject && tail != id) {
    mNodes[id].mNext = head;
    head = id;
  }
}

uint CSortedListManager::CalculateIntersections(ESortedLists list, uint firstMin, uint lastMin, uint firstMax,
                                                uint lastMax, const CAABox& box) const {
  static const int skOtherAxis1[3] = {1, 0, 0};
  static const int skOtherAxis2[3] = {2, 2, 1};
  const ESortedLists listMax = ESortedLists(list + 3);
  const SSortedList& sortedMin = mSortedLists[list];
  const SSortedList& sortedMax = mSortedLists[listMax];
  uint head = kNoObject;
  uint tail = kNoObject;
  for (uint i = firstMin; i <= lastMin; ++i) {
    const uint id = sortedMin.mIds[i];
    if (mNodes[id].mComponent->IsThere()) {
      AddToLinkedList(id, head, tail);
    }
  }
  for (uint i = firstMax; i <= lastMax; ++i) {
    const uint id = sortedMax.mIds[i];
    if (mNodes[id].mComponent->IsThere()) {
      AddToLinkedList(id, head, tail);
    }
  }
  // Those that begin before the box and end after it: from the side with fewer to look at.
  if (firstMin < sortedMax.mSize - lastMax) {
    for (uint i = 0; i < firstMin; ++i) {
      const uint id = sortedMin.mIds[i];
      if (mNodes[id].mComponent->IsThere() && mNodes[id].GetPoint(listMax) > GetPoint(listMax, box)) {
        AddToLinkedList(id, head, tail);
      }
    }
  } else {
    for (uint i = lastMax; i < sortedMax.mSize; ++i) {
      const uint id = sortedMax.mIds[i];
      if (mNodes[id].mComponent->IsThere() && mNodes[id].GetPoint(list) < GetPoint(list, box)) {
        AddToLinkedList(id, head, tail);
      }
    }
  }
  const ESortedLists min1 = ESortedLists(skOtherAxis1[list]);
  const ESortedLists max1 = ESortedLists(min1 + 3);
  const ESortedLists min2 = ESortedLists(skOtherAxis2[list]);
  const ESortedLists max2 = ESortedLists(min2 + 3);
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

void CSortedListManager::ClearIntersectionArray(uint head) const {
  while (head != kNoObject) {
    head = TakeNext(head);
  }
}

// The game asks whether it is the component's turn, but does the same either way. Weak, so that callers still pass it.
[[gnu::weak]] uint CSortedListManager::ConstructIntersectionArray(const CGameObjectComponent* component, const CAABox& box) const {
  if (mSortedLists[kSL_MinX].mSize == 0) {
    return kNoObject;
  }
  const uint firstMin = FindInListLower(kSL_MinX, box.GetMinPoint().GetX());
  const uint lastMin = FindInListUpper(kSL_MinX, box.GetMaxPoint().GetX());
  const uint firstMax = FindInListLower(kSL_MaxX, box.GetMinPoint().GetX());
  const uint lastMax = FindInListUpper(kSL_MaxX, box.GetMaxPoint().GetX());
  return CalculateIntersections(kSL_MinX, firstMin, lastMin, firstMax, lastMax, box);
}

void CSortedListManager::BuildNearList(CNearList& out, const CAABox& box, const CGameObjectComponent* except) const {
  for (uint id = ConstructIntersectionArray(nullptr, box); id != kNoObject; id = TakeNext(id)) {
    if (mNodes[id].mComponent != except) {
      out.Add(mNodes[id].mComponent->GetUniqueId());
    }
  }
}

void CSortedListManager::BuildNearListForTouch(CNearList& out, const CGameObjectComponent& component,
                                               const CAABox& box) const {
  for (uint id = ConstructIntersectionArray(&component, box); id != kNoObject; id = TakeNext(id)) {
    out.Add(mNodes[id].mComponent->GetUniqueId());
  }
}

void CSortedListManager::BuildNearList(CNearList& out, const CGameObjectComponent& except, const CAABox& box) const {
  BuildNearList(out, box, &except);
}

void CSortedListManager::BuildNearList(CNearList& out, const CVector3f& start, const CVector3f& direction, float length,
                                       const CGameObjectComponent* except) const {
  if (length == 0.f) {
    length = 8000.f;
  }
  BuildNearList(out, BoxAround(start, start + direction * length), except);
}

void CSortedListManager::BuildNearList(const CStateManager& mgr, CNearList& out, const CFixedLengthRay& ray, void* data,
                                       const TFilter& filter) const {
  BuildNearList(mgr, out, BoxAround(ray.GetStart(), ray.GetEnd()), data, filter);
}

void CSortedListManager::BuildNearList(const CStateManager& mgr, CNearList& out, const CAABox& box, void* data,
                                       const TFilter& filter) const {
  for (uint id = ConstructIntersectionArray(nullptr, box); id != kNoObject; id = TakeNext(id)) {
    const CGameObjectComponent& component = *mNodes[id].mComponent;
    if (filter(mgr, component, box, data)) {
      out.Add(component.GetUniqueId());
    }
  }
}

void CSortedListManager::CallbackNearList(CStateManager& mgr, const CAABox& box, void* data,
                                          const CGameObjectComponent* except, const TCallback& callback) const {
  for (uint id = ConstructIntersectionArray(nullptr, box); id != kNoObject; id = TakeNext(id)) {
    CGameObjectComponent* const component = mNodes[id].mComponent;
    if (component != except && component->IsThere()) {
      callback(mgr, *component, box, data);
    }
  }
}

} // namespace SL
