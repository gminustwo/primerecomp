#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "types.h"

class CFixedLengthRay;
class CGameObjectComponent;
class CNearList;
class CStateManager;
template < typename Ret, typename... Args >
class TFunctorR;

namespace SL {

// The order is that of a box's six numbers.
enum ESortedLists { kSL_MinX, kSL_MinY, kSL_MinZ, kSL_MaxX, kSL_MaxY, kSL_MaxZ };

static const int kNumLists = 6;
static const uint kMaxObjects = 65534;
static const uint kNoObject = 0xffff;

struct SNode {
  SNode();
  SNode(CGameObjectComponent* component, const CAABox& box);

  inline float GetPoint(ESortedLists list) const { return reinterpret_cast< const float* >(&mBox)[list]; }

  CGameObjectComponent* mComponent;
  CAABox mBox;
  uint mSelfIndices[kNumLists]; // its place in each list
  mutable uint mNext;         // the one after it among those a box touches
  bool mPopulated;
};
CHECK_SIZEOF(SNode, 0x40);

struct SSortedList {
  inline SSortedList() : mSize(0) {
    for (uint i = 0; i < kMaxObjects; ++i) {
      mIds[i] = kNoObject;
    }
  }

  uint mIds[kMaxObjects];
  uint mSize;
};

// The touchable objects by where their bounds begin and end. As in the GameCube game, but only the lists for X are kept;
// Y and Z are compared at the end.
class CSortedListManager {
public:
  typedef TFunctorR< bool, const CStateManager&, const CGameObjectComponent&, const CAABox&, void* > TFilter;
  typedef TFunctorR< void, CStateManager&, CGameObjectComponent&, const CAABox&, void* > TCallback;

  CSortedListManager();
  void Reset();
  void IncrementRoundRobinUniqueId();

  bool ActorInLists(const CGameObjectComponent* component) const;
  int FindInListLower(ESortedLists list, float value) const;
  int FindInListUpper(ESortedLists list, float value) const;
  void InsertInList(ESortedLists list, SNode& node);
  void RemoveFromList(ESortedLists list, uint index);
  void MoveInList(ESortedLists list, uint index);
  void Insert(CGameObjectComponent* component, const CAABox& bounds);
  void Move(const CGameObjectComponent* component, const CAABox& bounds);
  void Remove(CGameObjectComponent& component);
  void RemoveObject(const CGameObjectComponent* component);

  // The nodes that a box touches are linked through mNext; the result is the first one.
  void AddToLinkedList(uint id, uint& head, uint& tail) const;
  uint CalculateIntersections(ESortedLists list, uint firstMin, uint lastMin, uint firstMax, uint lastMax,
                              const CAABox& box) const;
  void ClearIntersectionArray(uint head) const;
  uint ConstructIntersectionArray(const CGameObjectComponent* component, const CAABox& box) const;

  // Everything whose bounds meet the box, except one component, which may be null.
  void BuildNearList(CNearList& out, const CAABox& box, const CGameObjectComponent* except) const;
  void BuildNearListForTouch(CNearList& out, const CGameObjectComponent& component, const CAABox& box) const;
  void BuildNearList(CNearList& out, const CGameObjectComponent& except, const CAABox& box) const;
  void BuildNearList(CNearList& out, const CVector3f& start, const CVector3f& direction, float length,
                     const CGameObjectComponent* except) const;
  // Those that the filter takes; data is handed to it.
  void BuildNearList(const CStateManager& mgr, CNearList& out, const CFixedLengthRay& ray, void* data,
                     const TFilter& filter) const;
  void BuildNearList(const CStateManager& mgr, CNearList& out, const CAABox& box, void* data,
                     const TFilter& filter) const;
  void CallbackNearList(CStateManager& mgr, const CAABox& box, void* data, const CGameObjectComponent* except,
                        const TCallback& callback) const;

private:
  inline uint TakeNext(uint id) const {
    const uint next = mNodes[id].mNext;
    mNodes[id].mNext = kNoObject;
    return next;
  }

  SNode mNodes[kMaxObjects];
  SSortedList mSortedLists[kNumLists];
  uint mRoundRobinId; // 16 objects from here on have their turn; the name is a guess
};
CHECK_SIZEOF(CSortedListManager, 0x57ff70);

} // namespace SL
