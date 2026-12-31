#include "MetroidPrime/CGameObjectList.hpp"

#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"

static inline bool IsGone(const CGameObjectComponent& component) {
  return component.GetLoadState() == CGameObjectComponent::kLS_InGraveyard;
}

static inline bool IsThere(const CGameObjectComponent& component) {
  return (component.GetLoadState() & 6) == CGameObjectComponent::kLS_EntityLoaded;
}

CGameObjectList::CGameObjectList(NGameObjectList::EQualification qualification)
: mFirst(kNone), mCount(0), mCanChange(qualification == NGameObjectList::kQ_CanChange) {
  for (SObjectListEntry& entry : mObjects) {
    entry = SObjectListEntry();
  }
}

bool CGameObjectList::GetObjectsCanChangeQualification() const { return mCanChange; }

int CGameObjectList::Size() const { return mCount; }

bool CGameObjectList::Empty() { return mCount == 0; }

inline void CGameObjectList::Link(CGameObjectComponent& component) {
  uint after = mFirst;
  if (after != kNone) {
    mObjects[after].mPrev = component.GetUniqueId().Value();
  }
  mFirst = component.GetUniqueId().Value();
  SObjectListEntry& entry = mObjects[component.GetUniqueId().Value()];
  entry.mObject = &component;
  entry.mNext = after;
  entry.mPrev = kNone;
  ++mCount;
}

// Nothing happens if another object has the place by now.
inline void CGameObjectList::Unlink(CGameObjectComponent& component) {
  uint place = component.GetUniqueId().Value();
  SObjectListEntry& entry = mObjects[place];
  if (entry.mObject == nullptr || entry.mObject->GetUniqueId() != component.GetUniqueId()) {
    return;
  }
  if (mFirst == place) {
    mFirst = entry.mNext;
    if (entry.mNext != kNone) {
      mObjects[entry.mNext].mPrev = kNone;
    }
  } else {
    mObjects[entry.mPrev].mNext = entry.mNext;
    if (entry.mNext != kNone) {
      mObjects[entry.mNext].mPrev = entry.mPrev;
    }
  }
  --mCount;
  entry = SObjectListEntry();
}

bool CGameObjectList::AddObject(CGameObjectComponent& component, bool onlyIfNew) {
  if (onlyIfNew && mObjects[component.GetUniqueId().Value()].mObject == &component) {
    return false;
  }
  if (IsGone(component)) {
    return false;
  }
  Link(component);
  return true;
}

bool CGameObjectList::IsQualified(const CGameObjectComponent& component) const { return !IsGone(component); }

void CGameObjectList::RemoveObject(CGameObjectComponent& component) { Unlink(component); }

void CGameObjectList::UpdateObjectInList(CGameObjectComponent& component, NGameObjectList::EUpdate update) {
  if (IsGone(component)) {
    if (update == NGameObjectList::kU_AlsoRemove) {
      Unlink(component);
    }
  } else if (mObjects[component.GetUniqueId().Value()].mObject != &component) {
    Link(component);
  }
}

void CGameObjectList::Clear() {
  for (uint place = mFirst; place != kNone;) {
    uint next = mObjects[place].mNext;
    mObjects[place] = SObjectListEntry();
    place = next;
  }
  mFirst = kNone;
  mCount = 0;
}

uint CGameObjectList::GetFirstObjectIndex() const { return mFirst; }

uint CGameObjectList::GetNextObjectIndex(uint index) const { return index != kNone ? mObjects[index].mNext : kNone; }

CGameObjectComponent* CGameObjectList::ObjectById(TUniqueId id) {
  CGameObjectComponent* object = id != kInvalidUniqueId ? mObjects[id.Value()].mObject : nullptr;
  return object != nullptr && object->GetUniqueId() == id && IsThere(*object) ? object : nullptr;
}

const CGameObjectComponent* CGameObjectList::GetObjectById(TUniqueId id) const {
  const CGameObjectComponent* object = id != kInvalidUniqueId ? mObjects[id.Value()].mObject : nullptr;
  return object != nullptr && object->GetUniqueId() == id && IsThere(*object) ? object : nullptr;
}

CGameObjectComponent* CGameObjectList::ObjectByIdEvenIfInLimbo(TUniqueId id) {
  CGameObjectComponent* object = id != kInvalidUniqueId ? mObjects[id.Value()].mObject : nullptr;
  return object != nullptr && object->GetUniqueId() == id ? object : nullptr;
}

const CGameObjectComponent* CGameObjectList::GetObjectByIdEvenIfInLimbo(TUniqueId id) const {
  const CGameObjectComponent* object = id != kInvalidUniqueId ? mObjects[id.Value()].mObject : nullptr;
  return object != nullptr && object->GetUniqueId() == id ? object : nullptr;
}

CGameObjectComponent* CGameObjectList::ObjectByIndex(uint index) {
  CGameObjectComponent* object = mObjects[index].mObject;
  return object != nullptr && IsThere(*object) ? object : nullptr;
}

const CGameObjectComponent* CGameObjectList::GetObjectByIndex(uint index) const {
  const CGameObjectComponent* object = mObjects[index].mObject;
  return object != nullptr && IsThere(*object) ? object : nullptr;
}

CGameObjectComponent* CGameObjectList::ObjectByIndexEvenIfInLimbo(uint index) { return mObjects[index].mObject; }

const CGameObjectComponent* CGameObjectList::GetObjectByIndexEvenIfInLimbo(uint index) const {
  return mObjects[index].mObject;
}
