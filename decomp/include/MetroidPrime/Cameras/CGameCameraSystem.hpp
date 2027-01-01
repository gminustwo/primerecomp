#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/Player/EPlayerIndex.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Up to four camera hints and a state machine that goes from one to another.
class CGameCameraSystem : public CEntityGOC {
public:
  enum { kMaxCameras = 4 };
  typedef rstl::reserved_vector< TUniqueId, kMaxCameras > THints;

  static CGameCameraSystem* CastToPtr(CGameObjectComponent& component);
  static CGameCameraSystem* CastToPtr(CGameObjectComponent* component);
  static const CGameCameraSystem* CastToConstPtr(const CGameObjectComponent& component);
  static const CGameCameraSystem* CastToConstPtr(const CGameObjectComponent* component);

  CGameCameraSystem(SGOComponentInfo& info, const CObjectId& stateMachine, CRandom16& random, const CObjectId& area,
                    const THints& hints, const TUniqueId& creator, NPlayerState::EPlayerIndex player,
                    bool isDefault);
  ~CGameCameraSystem() override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;

  static CGameCameraSystem* CreateDummyDefaultCameraSystem(CStateManager& mgr);

  void Think(CStateManager& mgr, float dt);
  void Start(CStateManager& mgr);
  void Stop(CStateManager& mgr);
  void Cleanup(CStateManager& mgr);
  void OnNewCameraCreated(CStateManager& mgr, const TUniqueId& hint, const TUniqueId& camera);
  void SetActiveCameraHint(NCameraData::ECameraSystemCamera camera, NCameraData::ENotifyCameraState state);
  bool ContainsCameraHint(const TUniqueId& id) const;
  bool IsCameraSystemActive(const CStateManager& mgr) const;
  bool IsActiveCameraInHintList(const CStateManager& mgr) const;

  // The game inlines this; the name is a guess.
  inline TUniqueId GetCreatorId() const { return mCreatorId; }

private:
  void SetupStateMachine(CFiniteStateMachineInstance& machine);
  void DefaultCameraNotificationCallback(CStateManager& mgr, NCameraData::ENotifyCameraState state,
                                         const TUniqueId id);
  void AlternateCam1NotificationCallback(CStateManager& mgr, NCameraData::ENotifyCameraState state,
                                         const TUniqueId id);
  void AlternateCam2NotificationCallback(CStateManager& mgr, NCameraData::ENotifyCameraState state,
                                         const TUniqueId id);
  void AlternateCam3NotificationCallback(CStateManager& mgr, NCameraData::ENotifyCameraState state,
                                         const TUniqueId id);

  // What the state machine asks
  bool IsActiveCamera(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsPlayerControlled(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsInLockOn(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasValidLockOnTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanPlayerFreeLook(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasFreeLookInput(CStateManager& mgr, const CFSMProperties& properties) const;
  bool WantsToRecenter(CStateManager& mgr, const CFSMProperties& properties) const;
  bool WantsToDeactivate(CStateManager& mgr, const CFSMProperties& properties) const;

  // What it does
  void SetActiveCamera(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ResetActiveCamera(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void MessageTestState(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);

  inline const TUniqueId& GetActiveHint() const { return mHints[mActiveCamera]; }

  // The names of the fields are guesses.
  rstl::single_ptr< CFSMController > mController;
  THints mHints;
  TUniqueId mCreatorId; // the hint
  NPlayerState::EPlayerIndex mPlayer;
  NCameraData::ECameraSystemCamera mActiveCamera;
  NCameraData::ECameraSystemCamera mRequestedCamera;
  rstl::reserved_vector< rstl::single_ptr< ISlot >, kMaxCameras > mSlots;
  bool mActive;
  bool mIsDefault;

  friend struct SGameCameraSystemLayout;
};
CHECK_SIZEOF(CGameCameraSystem, 0x340);

struct SGameCameraSystemLayout {
  CHECK_OFFSETOF(CGameCameraSystem, mHints, 0x2e8);
  CHECK_OFFSETOF(CGameCameraSystem, mActiveCamera, 0x304);
  CHECK_OFFSETOF(CGameCameraSystem, mSlots, 0x310);
  CHECK_OFFSETOF(CGameCameraSystem, mActive, 0x338);
};
