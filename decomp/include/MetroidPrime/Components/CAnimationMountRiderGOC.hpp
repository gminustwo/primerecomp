#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAnimationController;

class CAnimationMountRiderGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnimationMountRiderGOC);

  CAnimationMountRiderGOC(SGOComponentInfo& info);
  ~CAnimationMountRiderGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static CAnimationMountRiderGOC* CreateAnimationMountRiderGOC(CStateManager& mgr, CEntityGOC& entity);
  void AddRider(CStateManager& mgr, CAnimationMountRiderGOC& rider);
  bool HasRiderId(TUniqueId id) const;
  void SetMountId(CStateManager& mgr, TUniqueId id);
  // Gives the place after it, which now holds the next one.
  TUniqueId* RemoveRider(CStateManager& mgr, CAnimationMountRiderGOC& rider);
  void ClearRiders(CStateManager& mgr);
  // Tells the mount's listeners too, and so on.
  void NotifyRiderDied(CStateManager& mgr, CAnimationMountRiderGOC& rider) const;
  // Who connects owns the slot.
  rstl::single_ptr< ISlot > AttachAddedRiderCallback(const TFunctorR< void, CStateManager&, const TUniqueId >& callback);
  rstl::single_ptr< ISlot >
  AttachRemovedRiderCallback(const TFunctorR< void, CStateManager&, const TUniqueId >& callback);
  rstl::single_ptr< ISlot > AttachRiderDiedCallback(const TFunctorR< void, CStateManager&, const TUniqueId >& callback);
  // Gets the old mount and the new one.
  rstl::single_ptr< ISlot > AttachMountChangedCallback(
      const TFunctorR< void, CStateManager&, const TUniqueId, const TUniqueId >& callback);

  // Whoever is on it, and on them.
  void GetRiderIdHierarchy(const CStateManager& mgr, rstl::reserved_vector< TUniqueId, 6 >& riders) const;
  // Only those whose own animation is mounted.
  void GetAnimRiderIdHierarchy(const CStateManager& mgr, rstl::reserved_vector< TUniqueId, 6 >& riders) const;

  // The game inlines these; the names are guesses.
  inline const rstl::reserved_vector< TUniqueId, 6 >& GetRiderIds() const { return mRiderIds; }
  inline TUniqueId GetMountId() const { return mMountId; }
  inline CAnimationController* AnimationController() const { return mAnimationController; }
  inline void SetAnimationController(CAnimationController* controller) { mAnimationController = controller; }

private:
  CAnimationController* mAnimationController;
  rstl::reserved_vector< TUniqueId, 6 > mRiderIds;
  TUniqueId mMountId;
  TUniqueId mLastMountId;
  TSignalR< void, CStateManager&, const TUniqueId > mAddedRider;
  TSignalR< void, CStateManager&, const TUniqueId > mRemovedRider;
  TSignalR< void, CStateManager&, const TUniqueId > mRiderDied;
  TSignalR< void, CStateManager&, const TUniqueId, const TUniqueId > mMountChanged;
  char x110_[0x30]; // never used
};
CHECK_SIZEOF(CAnimationMountRiderGOC, 0x140);
