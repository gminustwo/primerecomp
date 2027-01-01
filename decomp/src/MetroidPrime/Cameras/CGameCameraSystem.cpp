#include "MetroidPrime/Cameras/CGameCameraSystem.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraHintManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NGameArea.hpp"

namespace {

typedef rstl::optional_object< TSLdrVector< SLdrFSMVariableOverride > > TOverrides;

inline bool IsNewCamera(NCameraData::ENotifyCameraState state) {
  return state == NCameraData::kNCS_Created || state == NCameraData::kNCS_Active;
}

inline CScriptMsg MakeRequest(NScriptMsg::EScriptAction action, TUniqueId sender, TUniqueId hint) {
  return CScriptMsg::Create(action, sender, hint, rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent);
}

} // namespace

CGameCameraSystem::CGameCameraSystem(SGOComponentInfo& info, const CObjectId& stateMachine, CRandom16& random,
                                     const CObjectId& area, const THints& hints, const TUniqueId& creator,
                                     NPlayerState::EPlayerIndex player, bool isDefault)
: CEntityGOC(info, SGameObjectInfo(CTransform4f::skIdentity, CVector3f::skOneVector))
, mHints(hints)
, mCreatorId(creator)
, mPlayer(player)
, mActiveCamera(NCameraData::kCSC_Default)
, mRequestedCamera(NCameraData::kCSC_Default)
, mSlots(kMaxCameras)
, mActive(false)
, mIsDefault(isDefault) {
  if (stateMachine != gkInvalidAssetId && area != gkInvalidAssetId) {
    mController.reset(NEW CFSMController(stateMachine, random, area, 0));
  }
}

CGameCameraSystem::~CGameCameraSystem() {}

// What the game uses until an area brings its own: it does nothing.
CGameCameraSystem* CGameCameraSystem::CreateDummyDefaultCameraSystem(CStateManager& mgr) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  const THints hints(kMaxCameras, kInvalidUniqueId);
  CRandom16 random(0);
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  SGOComponentInfo info(id, kInvalidEditorId, NGameArea::GetGlobalAreaAssetId(mgr.GetType()),
                        SGOComponentInfo::kAOC_No,
                        static_cast< rstl::vector< SConnection, SScriptAllocator >&& >(connections),
                        static_cast< SScriptLinkList&& >(links), rstl::auto_ptr< const SGOComponentProperties >());
  CGameCameraSystem* const system = NEW CGameCameraSystem(
      info, gkInvalidAssetId, random, gkInvalidAssetId, hints, kInvalidUniqueId, NPlayerState::kPI_First, true);
  mgr.ObjectManager().AddGlobalEntity(mgr, *system);
  return system;
}

void CGameCameraSystem::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CEntityGOC::EntityLoaded(mgr, info);
  if (mController.get() == nullptr) {
    return;
  }

  typedef TFunctorR< void, CStateManager&, NCameraData::ENotifyCameraState, const TUniqueId > TCallback;
  if (CCameraHintGOC* const hint = CCameraHintGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(mHints[NCameraData::kCSC_Default]))) {
    mSlots[NCameraData::kCSC_Default] = hint->ConnectToCameraStateNotifications(
        TCallback(this, &CGameCameraSystem::DefaultCameraNotificationCallback));
  }
  if (CCameraHintGOC* const hint = CCameraHintGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(mHints[NCameraData::kCSC_Alternate1]))) {
    mSlots[NCameraData::kCSC_Alternate1] = hint->ConnectToCameraStateNotifications(
        TCallback(this, &CGameCameraSystem::AlternateCam1NotificationCallback));
  }
  if (CCameraHintGOC* const hint = CCameraHintGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(mHints[NCameraData::kCSC_Alternate2]))) {
    mSlots[NCameraData::kCSC_Alternate2] = hint->ConnectToCameraStateNotifications(
        TCallback(this, &CGameCameraSystem::AlternateCam2NotificationCallback));
  }
  if (CCameraHintGOC* const hint = CCameraHintGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(mHints[NCameraData::kCSC_Alternate3]))) {
    mSlots[NCameraData::kCSC_Alternate3] = hint->ConnectToCameraStateNotifications(
        TCallback(this, &CGameCameraSystem::AlternateCam3NotificationCallback));
  }

  mController->Variables().ConnectToStateMachine(mController->StateMachine());
  SetupStateMachine(mController->StateMachine());
  mController->InitializeStateMachine(mgr, CFSMController::kSF_No);
}

void CGameCameraSystem::DefaultCameraNotificationCallback(CStateManager& mgr, NCameraData::ENotifyCameraState state,
                                                          const TUniqueId) {
  SetActiveCameraHint(NCameraData::kCSC_Default, state);
  if (!mActive && state == NCameraData::kNCS_Active && mIsDefault && mController.get() != nullptr) {
    mActive = true;
    mController->ResetAndStartStateMachine(mgr, TOverrides());
  }
}

void CGameCameraSystem::AlternateCam1NotificationCallback(CStateManager&, NCameraData::ENotifyCameraState state,
                                                          const TUniqueId) {
  SetActiveCameraHint(NCameraData::kCSC_Alternate1, state);
}

void CGameCameraSystem::AlternateCam2NotificationCallback(CStateManager&, NCameraData::ENotifyCameraState state,
                                                          const TUniqueId) {
  SetActiveCameraHint(NCameraData::kCSC_Alternate2, state);
}

void CGameCameraSystem::AlternateCam3NotificationCallback(CStateManager&, NCameraData::ENotifyCameraState state,
                                                          const TUniqueId) {
  SetActiveCameraHint(NCameraData::kCSC_Alternate3, state);
}

void CGameCameraSystem::SetupStateMachine(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsActiveCamera"), SFSMTriggerConnection::TCallback(this, &CGameCameraSystem::IsActiveCamera)},
      {FSM_NAME("IsPlayerControlled"), SFSMTriggerConnection::TCallback(this, &CGameCameraSystem::IsPlayerControlled)},
      {FSM_NAME("IsInLockOn"), SFSMTriggerConnection::TCallback(this, &CGameCameraSystem::IsInLockOn)},
      {FSM_NAME("HasValidLockOnTarget"), SFSMTriggerConnection::TCallback(this, &CGameCameraSystem::HasValidLockOnTarget)},
      {FSM_NAME("CanPlayerFreeLook"), SFSMTriggerConnection::TCallback(this, &CGameCameraSystem::CanPlayerFreeLook)},
      {FSM_NAME("HasFreeLookInput"), SFSMTriggerConnection::TCallback(this, &CGameCameraSystem::HasFreeLookInput)},
      {FSM_NAME("WantsToRecenter"), SFSMTriggerConnection::TCallback(this, &CGameCameraSystem::WantsToRecenter)},
      {FSM_NAME("WantsToDeactivate"), SFSMTriggerConnection::TCallback(this, &CGameCameraSystem::WantsToDeactivate)},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));

  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("SetActiveCamera"), SFSMFunctionConnection::TCallback(this, &CGameCameraSystem::SetActiveCamera)},
      {FSM_NAME("ResetActiveCamera"), SFSMFunctionConnection::TCallback(this, &CGameCameraSystem::ResetActiveCamera)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));

  const SFSMStateConnection states[] = {
      {FSM_NAME("MessageTestState"), SFSMStateConnection::TCallback(this, &CGameCameraSystem::MessageTestState)},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CGameCameraSystem::ContainsCameraHint(const TUniqueId& id) const {
  return mHints[0] == id || mHints[1] == id || mHints[2] == id || mHints[3] == id;
}

void CGameCameraSystem::Think(CStateManager& mgr, float dt) {
  if (IsCameraSystemActive(mgr) || !IsActiveCameraInHintList(mgr)) {
    mController->Think(mgr, dt);
  }
}

bool CGameCameraSystem::IsCameraSystemActive(const CStateManager& mgr) const {
  if (!mActive) {
    return false;
  }
  const TUniqueId current = mgr.DisplayManager()->GetCameraManager()->HintManager().GetCurrentHintId();
  return current == GetActiveHint() || current == kInvalidUniqueId;
}

bool CGameCameraSystem::IsActiveCameraInHintList(const CStateManager& mgr) const {
  return mIsDefault || mgr.DisplayManager()->GetCameraManager()->HintManager().IsHintInActiveList(GetActiveHint());
}

void CGameCameraSystem::Start(CStateManager& mgr) {
  if (mController.get() != nullptr) {
    mActive = true;
    mController->ResetAndStartStateMachine(mgr, TOverrides());
  }
}

void CGameCameraSystem::Stop(CStateManager& mgr) {
  if (mController.get() != nullptr) {
    mActive = false;
    mController->ResetStateMachine(mgr, TOverrides());
  }
}

void CGameCameraSystem::Cleanup(CStateManager& mgr) {
  Stop(mgr);

  CGameArea* const area = EntityGOC()->GetArea();
  CCameraHintManager& hints = mgr.DisplayManager()->CameraManager()->HintManager();
  if (hints.IsHintInActiveList(GetActiveHint())) {
    area->QueueScriptMsg(MakeRequest(CCameraHintGOC::GetOffRequestAction(), GetUniqueId(), GetActiveHint()));
  }
  if (mActiveCamera != mRequestedCamera && hints.IsHintInActiveList(mHints[mRequestedCamera])) {
    area->QueueScriptMsg(
        MakeRequest(CCameraHintGOC::GetOffRequestAction(), GetUniqueId(), mHints[mRequestedCamera]));
  }
}

void CGameCameraSystem::OnNewCameraCreated(CStateManager& mgr, const TUniqueId& hint, const TUniqueId&) {
  if (ContainsCameraHint(hint)) {
    if (!mActive && mController.get() != nullptr) {
      if (GetActiveHint() != hint) {
        mController->ResetAndStartStateMachine(mgr, TOverrides());
      }
      mActive = true;
    }
  } else {
    mActive = false;
  }
}

bool CGameCameraSystem::IsActiveCamera(CStateManager&, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithPASEnum* const data =
          SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties)) {
    const int camera = data->mParameter.GetValue();
    return mActiveCamera == camera || mRequestedCamera == camera;
  }
  return false;
}

bool CGameCameraSystem::IsPlayerControlled(CStateManager&, const CFSMProperties&) const { return true; }

bool CGameCameraSystem::IsInLockOn(CStateManager&, const CFSMProperties&) const { return false; }

bool CGameCameraSystem::HasValidLockOnTarget(CStateManager&, const CFSMProperties&) const { return false; }

bool CGameCameraSystem::CanPlayerFreeLook(CStateManager& mgr, const CFSMProperties&) const {
  return mgr.GameData()->GetPlayer() != nullptr && !mgr.DisplayManager()->GetCameraManager()->IsInCinematicCamera();
}

bool CGameCameraSystem::HasFreeLookInput(CStateManager&, const CFSMProperties&) const { return false; }

bool CGameCameraSystem::WantsToRecenter(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
  if (data == nullptr || mActiveCamera != data->mParameter.GetValue()) {
    return false;
  }
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_None), mgr.GetFinalInput(),
      CCommandFrame::kFM_Filtered);
}

bool CGameCameraSystem::WantsToDeactivate(CStateManager& mgr, const CFSMProperties&) const {
  return mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetState().mFreelookDone;
}

void CGameCameraSystem::SetActiveCamera(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (!IsReallyActive()) {
    return;
  }
  CGameArea* const area = EntityGOC()->GetArea();
  const SLdrFSMEditorFunctionWithPASEnum* const data = SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties);
  if (data == nullptr) {
    return;
  }
  mRequestedCamera = NCameraData::ECameraSystemCamera(data->mParameter.GetValue());
  const TUniqueId& requested = mHints[mRequestedCamera];
  const CCameraHintGOC* const hint = CCameraHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(requested));
  if (hint == nullptr) {
    return;
  }

  const bool isDefault = hint->GetData().x3ff_;
  const CCameraHintGOC* const current =
      mgr.DisplayManager()->CameraManager()->HintManager().GetCurrentCameraHint(mgr);
  if (isDefault) {
    // It takes over by itself once no other hint is left.
    if (current != nullptr && ContainsCameraHint(current->GetUniqueId())) {
      area->QueueScriptMsg(MakeRequest(CCameraHintGOC::GetOffRequestAction(), GetUniqueId(), current->GetUniqueId()));
    }
  } else if (current == nullptr) {
    area->QueueScriptMsg(MakeRequest(CCameraHintGOC::GetOnRequestAction(), GetUniqueId(), requested));
  } else if (current->GetUniqueId() != hint->GetUniqueId()) {
    if (ContainsCameraHint(current->GetUniqueId())) {
      area->QueueScriptMsg(MakeRequest(CCameraHintGOC::GetOffRequestAction(), GetUniqueId(), current->GetUniqueId()));
    } else if (mgr.DisplayManager()->CameraManager()->HintManager().IsHintInActiveList(GetActiveHint())) {
      area->QueueScriptMsg(MakeRequest(CCameraHintGOC::GetOffRequestAction(), GetUniqueId(), GetActiveHint()));
    }
    area->QueueScriptMsg(MakeRequest(CCameraHintGOC::GetOnRequestAction(), GetUniqueId(), requested));
  }
}

void CGameCameraSystem::ResetActiveCamera(CStateManager& mgr, const CFSMProperties&, float) {
  if (CCameraHintGOC* const hint = CCameraHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(GetActiveHint()))) {
    hint->QueueScriptMsg(MakeRequest(CCameraHintGOC::GetResetRequestAction(), GetUniqueId(), hint->GetUniqueId()));
  }
}

void CGameCameraSystem::MessageTestState(CStateManager&, EFSMStateMsg, const CFSMProperties&, float) {}

void CGameCameraSystem::SetActiveCameraHint(NCameraData::ECameraSystemCamera camera,
                                            NCameraData::ENotifyCameraState state) {
  if (IsNewCamera(state)) {
    mActiveCamera = camera;
  }
}

COMPONENT_CASTS_SOURCE(CGameCameraSystem, 0x749749f1)
