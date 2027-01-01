#pragma once

#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/intrusive_list.hpp"
#include "types.h"

// How a list tells its kind from others: by the component's type, or by its interface for classes that are only one.
template < typename T >
struct TSmallListCast { // the name is a guess
  static inline T* ToPtr(CGameObjectComponent& component) { return T::CastToPtr(component); }
  static inline const T* ToConstPtr(const CGameObjectComponent& component) { return T::CastToConstPtr(component); }
};
template < typename T, uint Interface >
struct TSmallListInterfaceCast { // the name is a guess
  static inline T* ToPtr(CGameObjectComponent& component) {
    return component.GetInterfaceType() == EComponentInterfaceType(Interface) ? static_cast< T* >(&component)
                                                                               : nullptr;
  }
  static inline const T* ToConstPtr(const CGameObjectComponent& component) {
    return component.GetInterfaceType() == EComponentInterfaceType(Interface) ? static_cast< const T* >(&component)
                                                                               : nullptr;
  }
};

template < typename T, rstl::intrusive_list_hook< T, 0, true > T::*Member >
using TSmallListAccessor = rstl::intrusive_member_hook_accessor< T, rstl::intrusive_list_hook< T, 0, true >, Member >;

// The components of one kind, linked through one of their own members.
template < typename Accessor >
class CGameObjectSmallList : public IGameObjectSmallList {
public:
  typedef typename Accessor::value_type T;
  typedef rstl::intrusive_list< Accessor > TObjects;

  inline explicit CGameObjectSmallList(NGameObjectList::EQualification qualification)
  : mCanChange(qualification == NGameObjectList::kQ_CanChange) {}
  ~CGameObjectSmallList() override {}
  bool GetObjectsCanChangeQualification() const override { return mCanChange; }
  ulong Size() const override { return mObjects.size(); }
  bool Empty() const override { return mObjects.empty(); }
  void Clear() override { mObjects.clear(); }
  void AddObject(const CStateManagerObject& objects, CGameObjectComponent& component, bool b) override;
  void RemoveObject(CGameObjectComponent& component) override;
  void UpdateObjectInList(const CStateManagerObject& objects, CGameObjectComponent& component,
                          NGameObjectList::EUpdate update) override;
  bool IsQualified(const CStateManagerObject& objects, const CGameObjectComponent& component) const override {
    return component.GetLoadState() != CGameObjectComponent::kLS_InGraveyard &&
           TSmallListCast< T >::ToConstPtr(component) != nullptr;
  }
  bool IsObjectInList(const CGameObjectComponent* component) const override {
    return mObjects.contains(TSmallListCast< T >::ToConstPtr(*component));
  }
  rstl::single_ptr< ISlot >
  AddObjectDeletedCallback(TFunctorR< void, CGameObjectComponent& > callback) override {
    return mObjectDeleted.Connect(callback);
  }
  virtual bool ShouldAddToBack(const T& object) const { return true; }

  inline const rstl::intrusive_list< Accessor >& GetObjects() const { return mObjects; }

private:
  bool mCanChange;
  rstl::intrusive_list< Accessor > mObjects;
  TSignalR< void, CGameObjectComponent& > mObjectDeleted;
};

template < typename Accessor >
void CGameObjectSmallList< Accessor >::AddObject(const CStateManagerObject& objects, CGameObjectComponent& component,
                                                 bool) {
  T* object = TSmallListCast< T >::ToPtr(component);
  if (object == nullptr) {
    return;
  }
  if (component.GetLoadState() == CGameObjectComponent::kLS_InGraveyard || !IsQualified(objects, component)) {
    RemoveObject(component);
  } else if (!IsObjectInList(object)) {
    if (ShouldAddToBack(*object)) {
      mObjects.push_back(*object);
    } else {
      mObjects.push_front(*object);
    }
  }
}

template < typename Accessor >
void CGameObjectSmallList< Accessor >::RemoveObject(CGameObjectComponent& component) {
  T* object = TSmallListCast< T >::ToPtr(component);
  if (object != nullptr && IsObjectInList(object)) {
    mObjects.remove(*object);
    mObjectDeleted.Send(component);
  }
}

template < typename Accessor >
void CGameObjectSmallList< Accessor >::UpdateObjectInList(const CStateManagerObject& objects,
                                                          CGameObjectComponent& component,
                                                          NGameObjectList::EUpdate update) {
  if (TSmallListCast< T >::ToConstPtr(component) == nullptr) {
    return;
  }
  if (!IsObjectInList(&component)) {
    AddObject(objects, component, true);
  } else if (update == NGameObjectList::kU_AlsoRemove && !IsQualified(objects, component)) {
    RemoveObject(component);
  }
}
