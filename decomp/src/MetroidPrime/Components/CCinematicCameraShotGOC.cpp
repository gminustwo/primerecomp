#include "MetroidPrime/Components/CCinematicCameraShotGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/CCinematicActorGOC.hpp"
#include "MetroidPrime/Components/CCinematicGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCinematicCameraShot.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayAnimByNamePayload.hpp"
#include "rstl/algorithm.hpp"

static const NScriptMsg::EScriptAction kPlayShot = {0x1ad64df};
static const NScriptMsg::EScriptAction kRestartShot = {0xddb0a66d};
static const NScriptMsg::EScriptAction kForceComplete = {0xbca2e3cd};

// The names of these are guesses.
static const NScriptMsg::EScriptEvent kCameraActive = {0xa9d82964};
static const NScriptMsg::EScriptEvent kShotOver = {0x8a1bec43};
static const NScriptMsg::EScriptEvent kActorsStarted = {0xa7e67ac2};
static const NScriptMsg::EScriptEvent kShotRequested = {0xbf22da77};
static const NScriptMsg::EScriptLink kCameraHint = {0x3eeaa5e1};
static const NScriptMsg::EScriptLink kNextShot = {0xf8fca7bc};
static const NScriptMsg::EScriptLink kActor = {0x3c7081};

static constexpr EComponentInterfaceType kHintType = EComponentInterfaceType(0x79e2181);
static constexpr EComponentInterfaceType kShotType = EComponentInterfaceType(0x89f426f2);
static constexpr EComponentInterfaceType kActorType = EComponentInterfaceType(0xd298fc35);

COMPONENT_CASTS_SOURCE(CCinematicCameraShotGOC, 0x89f426f2)

NScriptMsg::EScriptAction CCinematicCameraShotGOC::GetPlayShotAction() { return kPlayShot; }

NScriptMsg::EScriptAction CCinematicCameraShotGOC::GetRestartShotAction() { return kRestartShot; }

NScriptMsg::EScriptAction CCinematicCameraShotGOC::GetForceCompleteAction() { return kForceComplete; }

CCinematicCameraShotGOC::CCinematicCameraShotGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CCinematicCameraShotGOC::Think)
, mCinematicId(kInvalidUniqueId)
, mCameraHintId(kInvalidUniqueId)
, mOutroTimer(0.f) {}

CCinematicCameraShotGOC::~CCinematicCameraShotGOC() {}

COMPONENT_TYPE_SOURCE(CCinematicCameraShotGOC, 0x89f426f2)

COMPONENT_INTERFACE_SOURCE(CCinematicCameraShotGOC, 0x89f426f2)

void CCinematicCameraShotGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1ad64df:
    OnAction_PlayShot(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xbca2e3cd:
    OnAction_ForceComplete(mgr, msg);
    break;
  case 0xddb0a66d:
    OnAction_RestartShot(mgr, msg);
    break;
  }
}

void CCinematicCameraShotGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCinematicCameraShotGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CCinematicCameraShotGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mCameraStateSlot.reset(nullptr);
}

void CCinematicCameraShotGOC::OnAction_PlayShot(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCameraHintId == kInvalidUniqueId) {
    PlayShot(mgr, msg.GetOriginator(), CCameraHintGOC::GetOnRequestAction());
  }
}

void CCinematicCameraShotGOC::OnAction_RestartShot(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const NScriptMsg::EScriptAction action = mCameraHintId == kInvalidUniqueId
                                                 ? CCameraHintGOC::GetOnRequestAction()
                                                 : CCameraHintGOC::GetResetRequestAction();
    PlayShot(mgr, msg.GetOriginator(), action);
  }
}

void CCinematicCameraShotGOC::OnAction_ForceComplete(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsg(CScriptMsg::CreateWithOriginator(CCameraHintGOC::GetOffRequestAction(), GetUniqueId(),
                                                    mCameraHintId, msg.GetOriginator(),
                                                    rstl::rc_ptr< const SLdrActionPayload >(),
                                                    NScriptMsg::skNoEvent));
  }
}

void CCinematicCameraShotGOC::Think(CStateManager& mgr, float dt) {
  mOutroTimer -= dt;
  if (mOutroTimer < CGameArchitectureSupport::GetSimulationTimeStep()) {
    mgr.GameInstanceState()->TransitionRequests().OpenTransition(Properties< SLdrCinematicCameraShot >().xc_,
                                                                NGameFlow::kGFM_None);
    mThinkSlot.SetActive(false);
  }
}

void CCinematicCameraShotGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CCameraHintGOC* const hint = CCameraHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(
      FindLinkedComponent(mgr.GetObjectManager(), kCameraHint, kHintType)));
  if (hint != nullptr) {
    mCameraStateSlot = hint->ConnectToCameraStateNotifications(
        TFunctorR< void, CStateManager&, NCameraData::ENotifyCameraState, const TUniqueId >(
            this, &CCinematicCameraShotGOC::CameraStateCallback));
  }
}

void CCinematicCameraShotGOC::CameraStateCallback(CStateManager& mgr, NCameraData::ENotifyCameraState state,
                                                  const TUniqueId cameraId) {
  if (!IsReallyActive()) {
    return;
  }
  switch (state) {
  case NCameraData::kNCS_Created:
    NotifyCameraCreated(mgr, cameraId);
    break;
  case NCameraData::kNCS_Inactive:
    NotifyCameraInactive(mgr);
    break;
  case NCameraData::kNCS_Active:
    NotifyCameraActive(mgr, cameraId);
    break;
  case NCameraData::kNCS_CinematicFinished:
    NotifyCinematicCompleted(mgr);
    break;
  case NCameraData::kNCS_CinematicSkipped:
    NotifyCinematicSkipped(mgr);
    break;
  default:
    break;
  }
}

bool CCinematicCameraShotGOC::TryGetRemainingCinematicTime(const CStateManager& mgr, float& time) const {
  const CCameraManager* const manager = mgr.DisplayManager()->GetCameraManager();
  return manager->IsInCinematicCamera() && manager->GetCinematicCamera()->GetCameraHintId() == mCameraHintId &&
         manager->GetCinematicCamera()->TryGetRemainingTime(time);
}

void CCinematicCameraShotGOC::PlayShot(CStateManager& mgr, NScriptMsg::SOriginator originator,
                                       NScriptMsg::EScriptAction action) {
  const TUniqueId hintId = FindLinkedComponent(mgr.GetObjectManager(), kCameraHint, kHintType);
  if (hintId != kInvalidUniqueId) {
    QueueScriptMsg(CScriptMsg::CreateWithOriginator(action, GetUniqueId(), hintId, originator,
                                                    rstl::rc_ptr< const SLdrActionPayload >(),
                                                    NScriptMsg::skNoEvent));
    QueueScriptMsgs(kShotRequested, mgr);
    mCameraHintId = hintId;
    const CCinematicGOC* const cinematic =
        CCinematicGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(originator.mId));
    mCinematicId = cinematic != nullptr ? cinematic->GetUniqueId() : kInvalidUniqueId;
  }
}

void CCinematicCameraShotGOC::NotifyCameraCreated(CStateManager& mgr, TUniqueId cameraId) {
  CCinematicCamera* const camera = CCinematicCamera::CastToPtr(mgr.ObjectManager().ComponentById(cameraId));
  if (camera != nullptr) {
    rstl::vector< TUniqueId > actorIds;
    GetCinematicActorIds(mgr, actorIds);
    camera->SetCinematicData(
        mCinematicId, GetUniqueId(), actorIds,
        CCinematicCamera::ESnapCinematicActorPosition(int(Properties< SLdrCinematicCameraShot >().x10_)));
  }
}

// The cinematic's and its own, each once.
void CCinematicCameraShotGOC::GetCinematicActorIds(const CStateManager& mgr, rstl::vector< TUniqueId >& ids) const {
  ids.clear();
  const CCinematicGOC* const cinematic =
      CCinematicGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCinematicId));
  if (cinematic != nullptr) {
    cinematic->GetCinematicActorIds(mgr, ids);
  }
  rstl::vector< TUniqueId > own;
  FindLinkedComponents(mgr.GetObjectManager(), kActor, kActorType, own);
  ids.reserve(ids.size() + own.size());
  for (const TUniqueId id : own) {
    if (rstl::find(ids.begin(), ids.end(), id) == ids.end()) {
      ids.push_back(id);
    }
  }
}

void CCinematicCameraShotGOC::NotifyCameraActive(CStateManager& mgr, TUniqueId cameraId) {
  CCinematicGOC* const cinematic = CCinematicGOC::CastToPtr(mgr.ObjectManager().ComponentById(mCinematicId));
  if (cinematic != nullptr) {
    cinematic->NotifyShotActive(mgr, GetUniqueId());
  }
  QueueScriptMsgs(kCameraActive, mgr);
  if (Properties< SLdrCinematicCameraShot >().x11_) {
    const CCinematicCamera* const camera = CCinematicCamera::CastToPtr(mgr.ObjectManager().ComponentById(cameraId));
    if (camera != nullptr) {
      // The actors' animations have the name of the camera's up to the last underscore.
      rstl::string name;
      if (camera->TryGetAnimName(name)) {
        const ulong end = name.rfind('_');
        if (end != rstl::string::npos) {
          name = rstl::string(name.data(), end);
        }
        rstl::vector< TUniqueId > actorIds;
        GetCinematicActorIds(mgr, actorIds);
        SLdrPlayAnimByNamePayload values;
        values.x8_ = name;
        values.x20_ = true;
        typedef rstl::rc_ptr_private::rc_ptr_emplace_control_block< SLdrPlayAnimByNamePayload > TBlock;
        TBlock* const block = NEW TBlock(1, rstl::move(values));
        const rstl::rc_ptr< SLdrPlayAnimByNamePayload > payload(block->get_object(), block);
        CGameArea* const area = EntityGOC()->GetArea();
        for (const TUniqueId id : actorIds) {
          area->QueueScriptMsg(CScriptMsg::Create(CCinematicActorGOC::GetPlayAnimByNameAction(), GetUniqueId(), id,
                                                  AsPayload(payload), NScriptMsg::skNoEvent));
        }
      }
    }
    QueueScriptMsgs(kActorsStarted, mgr);
  }
  CGameInstanceState& state = *mgr.GameInstanceState();
  if (state.GetTransitionState().IsAvailable()) {
    const SLdrCinematicCameraShot& data = Properties< SLdrCinematicCameraShot >();
    if (data.x13_) {
      state.TransitionRequests().SwapCurrentTransition(data.x8_, true);
    } else if (data.x12_ && state.GetTransitionState().IsInTransition()) {
      state.TransitionRequests().CloseCurrentTransition(true);
    }
    if (Properties< SLdrCinematicCameraShot >().x14_ && TryGetRemainingCinematicTime(mgr, mOutroTimer)) {
      mOutroTimer -=
          state.GetTransitionState().GetTransitionOnTime(Properties< SLdrCinematicCameraShot >().xc_);
      mThinkSlot.SetActive(true);
    }
  }
}

void CCinematicCameraShotGOC::NotifyCameraInactive(CStateManager& mgr) {
  if (mCameraHintId != kInvalidUniqueId) {
    ShotOver(mgr);
  }
  CCinematicGOC* const cinematic = CCinematicGOC::CastToPtr(mgr.ObjectManager().ComponentById(mCinematicId));
  if (cinematic != nullptr) {
    cinematic->NotifyShotInactive(mgr, GetUniqueId());
  }
  mCinematicId = kInvalidUniqueId;
}

void CCinematicCameraShotGOC::ShotOver(CStateManager& mgr) {
  QueueScriptMsgs(kShotOver, mgr);
  CCinematicGOC* const cinematic = CCinematicGOC::CastToPtr(mgr.ObjectManager().ComponentById(mCinematicId));
  if (cinematic != nullptr) {
    cinematic->NotifyShotOver(mgr, GetUniqueId());
  }
  mCameraHintId = kInvalidUniqueId;
}

void CCinematicCameraShotGOC::NotifyCinematicCompleted(CStateManager& mgr) {
  const TUniqueId nextId =
      FindLinkedComponent_if(mgr.GetObjectManager(), kNextShot, kShotType, NGOCUtils::CIsActiveGOCPredicate());
  if (nextId == kInvalidUniqueId) {
    ShotOver(mgr);
  } else {
    QueueScriptMsg(CScriptMsg::CreateWithOriginator(kPlayShot, GetUniqueId(), nextId,
                                                    NScriptMsg::SOriginator(mCinematicId),
                                                    rstl::rc_ptr< const SLdrActionPayload >(),
                                                    NScriptMsg::skNoEvent));
  }
  ClearOutroTimer();
}

void CCinematicCameraShotGOC::ClearOutroTimer() {
  mOutroTimer = 0.f;
  mThinkSlot.SetActive(false);
}

void CCinematicCameraShotGOC::NotifyCinematicSkipped(CStateManager& mgr) {
  ShotOver(mgr);
  ClearOutroTimer();
}

COMPONENT_CONSTRUCT(CCinematicCameraShotGOC)
COMPONENT_SIZE(CCinematicCameraShotGOC)
