#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CActorMP1;
class CMaterialFilterMP1;
class CVector3f;

namespace SLMP1 {

// The order is that of a box's six numbers.
enum ESortedLists { kSL_MinX, kSL_MinY, kSL_MinZ, kSL_MaxX, kSL_MaxY, kSL_MaxZ };

static const int kNumLists = 6;
static const uint kMaxObjects = 65534;
static const uint kNoObject = 0xffff;

struct SNode {
  SNode();
  SNode(CActorMP1* actor, const CAABox& box);

  inline float GetPoint(ESortedLists list) const { return reinterpret_cast< const float* >(&mBox)[list]; }

  CActorMP1* mComponent;
  CAABox mBox;
  uint mSelfIndices[kNumLists]; // its place in each list
  mutable uint mNext;           // the one after it among those a box touches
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
  ulong mSize;
};

// The actors by where their bounds begin and end on each axis, as in the GameCube game.
class CSortedListManagerMP1 {
public:
  CSortedListManagerMP1();
  void Reset();

  bool ActorInLists(const CActorMP1* actor) const;
  uint FindInListLower(ESortedLists list, float value) const;
  uint FindInListUpper(ESortedLists list, float value) const;
  void InsertInList(ESortedLists list, SNode& node);
  void RemoveFromList(ESortedLists list, uint index);
  void MoveInList(ESortedLists list, uint index);
  void Insert(CActorMP1* actor, const CAABox& box);
  void Move(const CActorMP1* actor, const CAABox& box);
  void Remove(const CActorMP1* actor);

  // The nodes that a box touches are linked through mNext; the result is the first one.
  void AddToLinkedList(uint id, uint& head, uint& tail) const;
  uint CalculateIntersections(ESortedLists min, ESortedLists max, uint firstMin, uint lastMin, uint firstMax, uint lastMax,
                              ESortedLists min1, ESortedLists max1, ESortedLists min2, ESortedLists max2,
                              const CAABox& box) const;
  void ClearIntersectionArray(uint head) const;
  uint ConstructIntersectionArray(const CAABox& box) const;

  void BuildNearList(rstl::reserved_vector< TUniqueId, 1024 >& out, const CAABox& box,
                     const CMaterialFilterMP1& filter, const CActorMP1* actor) const;
  void BuildNearList(rstl::reserved_vector< TUniqueId, 1024 >& out, const CActorMP1& actor,
                     const CAABox& box) const;
  void BuildNearList(rstl::reserved_vector< TUniqueId, 1024 >& out, const CVector3f& pos,
                     const CVector3f& dir, float length, const CMaterialFilterMP1& filter,
                     const CActorMP1* actor) const;

private:
  inline uint TakeNext(uint id) const {
    const uint next = mNodes[id].mNext;
    mNodes[id].mNext = kNoObject;
    return next;
  }

  SNode mNodes[kMaxObjects];
  SSortedList mSortedLists[kNumLists];
};
CHECK_SIZEOF(CSortedListManagerMP1, 0x57ff80);

} // namespace SLMP1
