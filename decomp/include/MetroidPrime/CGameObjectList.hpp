#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "types.h"

class CGameObjectComponent;

// All components by the place their id has. Those that are there are also linked in a row.
class CGameObjectList {
public:
  explicit CGameObjectList(NGameObjectList::EQualification qualification);

  bool GetObjectsCanChangeQualification() const;
  int Size() const;
  bool Empty();
  // Whether it was added.
  bool AddObject(CGameObjectComponent& component, bool onlyIfNew);
  bool IsQualified(const CGameObjectComponent& component) const;
  void RemoveObject(CGameObjectComponent& component);
  void UpdateObjectInList(CGameObjectComponent& component, NGameObjectList::EUpdate update);
  void Clear();

  // kNone at the end.
  uint GetFirstObjectIndex() const;
  uint GetNextObjectIndex(uint index) const;

  // Only while it is really there, neither being made nor on its way to the graveyard.
  CGameObjectComponent* ObjectById(TUniqueId id);
  const CGameObjectComponent* GetObjectById(TUniqueId id) const;
  CGameObjectComponent* ObjectByIndex(uint index);
  const CGameObjectComponent* GetObjectByIndex(uint index) const;
  CGameObjectComponent* ObjectByIdEvenIfInLimbo(TUniqueId id);
  const CGameObjectComponent* GetObjectByIdEvenIfInLimbo(TUniqueId id) const;
  CGameObjectComponent* ObjectByIndexEvenIfInLimbo(uint index);
  const CGameObjectComponent* GetObjectByIndexEvenIfInLimbo(uint index) const;

private:
  static constexpr uint kNone = 0xffff;
  static constexpr uint kPlaces = 65534;

  struct SObjectListEntry { // the name is the GameCube game's
    inline SObjectListEntry() : mObject(nullptr), mNext(kNone), mPrev(kNone) {}

    CGameObjectComponent* mObject;
    uint mNext;
    uint mPrev;
  };

  inline void Link(CGameObjectComponent& component);
  inline void Unlink(CGameObjectComponent& component);

  SObjectListEntry mObjects[kPlaces];
  uint mFirst;
  int mCount;
  bool mCanChange;
};
CHECK_SIZEOF(CGameObjectList, 0xffff0);
