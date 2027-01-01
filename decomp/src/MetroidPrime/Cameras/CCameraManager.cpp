#include "MetroidPrime/Cameras/CCameraManager.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraHintManager.hpp"
#include "MetroidPrime/Cameras/CCameraShakerManager.hpp"
#include "MetroidPrime/Cameras/CCameraSystemHintManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Cameras/CDefaultAudioListenerUpdate.hpp"
#include "MetroidPrime/Cameras/CDefaultCameraWaterState.hpp"
#include "MetroidPrime/Cameras/CDefaultHUDCameraShakerService.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/CGameCameraSystem.hpp"
#include "MetroidPrime/Cameras/CInterpolationCamera.hpp"
#include "MetroidPrime/Cameras/SCameraState.hpp"
#include "MetroidPrime/Components/CCameraAdditiveFOVGOC.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/CCameraPointOfInterestGOC.hpp"
#include "MetroidPrime/Components/CCameraPredictivePitchHintGOC.hpp"
#include "MetroidPrime/Components/CCameraPredictiveYawHintGOC.hpp"
#include "MetroidPrime/Components/CCustomInterpolationGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"
#include "Reprimed.hpp"

using namespace NCameraInterpolation;

typedef rstl::optional_object< TUniqueId > TOptionalId;

// What the menus are told; the names are guesses.
static const CDataEnumValue kOtherCinematicStarted(0x266f7f72);
static const CDataEnumValue kNormalCinematicStarted(0x19dca810);

static inline CCameraHintGOC* CameraHint(CStateManager& mgr, TUniqueId id) {
  return CCameraHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

static inline void NotifyCameraHint(CStateManager& mgr, TUniqueId id, NCameraData::ENotifyCameraState state) {
  CCameraHintGOC* const hint = CameraHint(mgr, id);
  if (hint != nullptr) {
    hint->NotifyCameraState(mgr, state);
  }
}

// Room for so many, twice as much as before and more until it is enough.
static inline void ReserveDoubling(rstl::vector< TUniqueId >& ids, ulong count) {
  if (ulong(ids.capacity()) < count) {
    ulong capacity = ids.capacity() == 0 ? 1 : ids.capacity() * 2;
    while (capacity < count) {
      capacity *= 2;
    }
    ids.reserve(capacity);
  }
}

CCameraManager::CCameraManager()
: mGameCameraId(kInvalidUniqueId)
, mGameCameraSystemId(kInvalidUniqueId)
, mCameraPathSourceId(kInvalidUniqueId)
, mRequestedCinematicId(kInvalidUniqueId)
, mScriptCinematicId(kInvalidUniqueId)
, mSkippedCinematicId(kInvalidUniqueId)
, mCinematicTime(0.f)
, mSkippableTime(0.f)
, mCinematicSkipConfirmTime(0.f)
, mCinematicSkipped(false)
, mCameraDelta(CVector3f::skZeroVector)
, mAdditiveFOV(CRelAngle::FromRadians(0.f))
, mDefaultCamera(nullptr)
, mDefaultCameraSystem(nullptr)
, mInterpolationCamera(nullptr)
, mCinematicCamera(nullptr)
, mHintManager(NEW CCameraHintManager(rstl::string_l("Camera Hint Manager")))
, mSystemHintManager(NEW CCameraSystemHintManager(rstl::string_l("Camera System Hint Manager")))
, mShakerManager(NEW CCameraShakerManager())
, mAudioListenerUpdate(NEW CDefaultAudioListenerUpdate)
, mWaterState(NEW CDefaultCameraWaterState)
, mTeleportFilterAlpha(0.f)
, mAudioListenerId(kInvalidUniqueId)
, mPlayerIndex(NPlayerState::EPlayerIndex(-1))
, mHUDCameraShakerManager(NEW CDefaultHUDCameraShakerService) {}

CCameraManager::~CCameraManager() {}

void CCameraManager::CreateCameras(CStateManager& mgr) {
  mgr.SetCameraPositionForAcousticBoundsFade(CVector3f::skZeroVector);
  SetDefaultCamera(mgr, NCameraData::construct_default_camera(mgr));
  SetDefaultCameraSystem(mgr, CGameCameraSystem::CreateDummyDefaultCameraSystem(mgr));
  mInterpolationCamera = nullptr;
  mCinematicCamera = nullptr;
  if (mgr.GetType() == NStateManager::kSMT_Game) {
    mInstanceStateSlot = mgr.Signals().mEndFrame.Connect(
        TFunctorR< void, CStateManager&, CGameInstanceState& >(this, &CCameraManager::UpdateGameInstanceState));
  }
}

void CCameraManager::SetDefaultCamera(CStateManager& mgr, CGameCamera* camera) {
  TUniqueId old = kInvalidUniqueId;
  if (mDefaultCamera != nullptr) {
    old = mDefaultCamera->GetUniqueId();
    mgr.ObjectManager().DeleteComponentRequest(old);
  }
  mDefaultCamera = camera;
  if (mGameCameraId == old || mGameCameraId == kInvalidUniqueId) {
    mGameCameraId = mDefaultCamera->GetUniqueId();
  }
}

void CCameraManager::SetDefaultCameraSystem(CStateManager& mgr, CGameCameraSystem* system) {
  TUniqueId old = kInvalidUniqueId;
  if (mDefaultCameraSystem != nullptr) {
    old = mDefaultCameraSystem->GetUniqueId();
    mgr.ObjectManager().DeleteComponentRequest(old);
  }
  mDefaultCameraSystem = system;
  if (mGameCameraSystemId == old || mGameCameraSystemId == kInvalidUniqueId) {
    mGameCameraSystemId = mDefaultCameraSystem->GetUniqueId();
  }
}

void CCameraManager::UpdateGameInstanceState(CStateManager& mgr, CGameInstanceState& state) {
  CGameInstanceState::SGameCameraState& camera = state.GameCameraState(mgr);
  const CGameCamera& current = *GetCurrentCamera(mgr);
  camera.mTransform = current.GetPlacement().mTransform;
  camera.mVerticalFov = current.GetVerticalFOV().AsDegrees();
  camera.mInCinematic = IsInCinematicCamera();
}

void CCameraManager::ResetCameraTargets(CStateManager& mgr) {
  for (rstl::vector< TUniqueId >::iterator it = mCameraTargets.begin(); it != mCameraTargets.end(); ++it) {
    ICameraTargetGOC* const target = ICameraTargetGOC::CastInterface(mgr.ObjectManager().ComponentById(*it));
    if (target != nullptr) {
      target->Reset(mgr);
    }
  }
}

void CCameraManager::UpdateCameraTargets(CStateManager& mgr, float dt) {
  for (rstl::vector< TUniqueId >::iterator it = mCameraTargets.begin(); it != mCameraTargets.end(); ++it) {
    ICameraTargetGOC* const target = ICameraTargetGOC::CastInterface(mgr.ObjectManager().ComponentById(*it));
    if (target != nullptr) {
      target->Update(mgr, dt);
    }
  }
}

void CCameraManager::UpdateCameras(float dt, CStateManager& mgr) {
  UpdateCameraSystem(mgr, dt, *GameCameraSystem(mgr));
  if (mCinematicCamera == nullptr) {
    UpdateCamera(mgr, dt, GameCamera(mgr));
  } else {
    if (!mCinematicCamera->GetState().mFinished) {
      UpdateCamera(mgr, dt, *mCinematicCamera);
    }
    if (mCinematicCamera->GetState().mFinished) {
      NotifyCameraHint(mgr, mCinematicCamera->GetCameraHintId(), NCameraData::kNCS_CinematicFinished);
    }
    mCinematicTime += dt;
    if (mCinematicCamera->IsSkippable()) {
      mSkippableTime += dt;
    } else {
      mSkippableTime = 0.f;
    }
  }
  if (mInterpolationCamera != nullptr) {
    UpdateCamera(mgr, dt, *mInterpolationCamera);
    if (mInterpolationCamera->UpdateCompletionStatus(mgr)) {
      EndInterpolation(mgr);
    }
  }
}

void CCameraManager::UpdateCameraSystem(CStateManager& mgr, float dt, CGameCameraSystem& system) {
  system.Think(mgr, dt);
}

CGameCameraSystem* CCameraManager::GameCameraSystem(CStateManager& mgr) {
  return CGameCameraSystem::CastToPtr(mgr.ObjectManager().ComponentById(mGameCameraSystemId));
}

bool CCameraManager::IsInCinematicCamera() const { return mCinematicCamera != nullptr; }

void CCameraManager::UpdateCamera(CStateManager& mgr, float dt, CGameCamera& camera) {
  camera.Think(mgr, dt);
  if (!camera.GetState().mNeedsReset || mCinematicCamera != nullptr) {
    return;
  }
  const TUniqueId current = mInterpolationCamera != nullptr ? mInterpolationCamera->GetUniqueId() : mGameCameraId;
  if (current == camera.GetUniqueId() ||
      (mInterpolationCamera != nullptr && camera.GetUniqueId() == mInterpolationCamera->GetDestinationCameraId())) {
    HandleInterpolationToNewCamera(mgr, *GetCurrentCamera(mgr), camera, TOptionalId());
  }
}

CGameCamera& CCameraManager::GameCamera(CStateManager& mgr) {
  return *CGameCamera::CastToPtr(mgr.ObjectManager().ComponentById(mGameCameraId));
}

bool CCameraManager::IsInInterpolationCamera() const { return mInterpolationCamera != nullptr; }

void CCameraManager::EndInterpolation(CStateManager& mgr) {
  const TUniqueId destinationId = mInterpolationCamera->GetDestinationCameraId();
  NotifyCameraHint(mgr, mInterpolationCamera->GetFromHintId(), NCameraData::kNCS_InterpolationEnded);
  const CGameCamera* const destination = CGameCamera::CastToPtr(mgr.ObjectManager().ComponentById(destinationId));
  bool arrived = false;
  if (destination != nullptr) {
    if (!destination->IsReallyActive()) {
      if (destination->GetInterpolationFrom().IsValid()) {
        const SInterpolationData data(destination->GetInterpolationFrom());
        StartInterpolation(mgr, *mInterpolationCamera, mInterpolationCamera->GetState(), *mDefaultCamera, data);
        return;
      }
    } else if (mInterpolationCamera->GetInterpolationResult() == CInterpolationCamera::kIR_Finished) {
      arrived = true;
      NotifyCameraHint(mgr, destination->GetCameraHintId(), NCameraData::kNCS_InterpolationFinished);
    }
  }
  if (!arrived && mInterpolationCamera->HasTeleportFilter()) {
    StartTeleportFilterEffect();
  }
  RemoveInterpolationCamera(mgr);
}

TUniqueId CCameraManager::GetCurrentCameraId() const {
  if (mInterpolationCamera != nullptr) {
    return mInterpolationCamera->GetUniqueId();
  }
  return mCinematicCamera != nullptr ? mCinematicCamera->GetUniqueId() : mGameCameraId;
}

TUniqueId CCameraManager::GetGameCameraId() const { return mGameCameraId; }

CGameCamera* CCameraManager::CurrentCamera(CStateManager& mgr) const {
  return static_cast< CGameCamera* >(mgr.ObjectManager().ComponentById(GetCurrentCameraId()));
}

const CGameCamera* CCameraManager::GetCurrentCamera(const CStateManager& mgr) const {
  return static_cast< const CGameCamera* >(mgr.GetObjectManager().GetComponentById(GetCurrentCameraId()));
}

const CGameCamera* CCameraManager::GetCurrentCameraEvenDebug(const CStateManager& mgr) const {
  return static_cast< const CGameCamera* >(mgr.GetObjectManager().GetComponentById(GetCurrentCameraId()));
}

CGameCamera* CCameraManager::CurrentCameraEvenDebug(const CStateManager& mgr) const {
  return const_cast< CGameCamera* >(
      static_cast< const CGameCamera* >(mgr.GetObjectManager().GetComponentById(GetCurrentCameraId())));
}

const CGameCamera* CCameraManager::GetCurrentNonCinematicCamera(const CStateManager& mgr) const {
  if (mInterpolationCamera != nullptr) {
    return mInterpolationCamera;
  }
  return CGameCamera::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mGameCameraId));
}

const CGameCamera& CCameraManager::GetGameCamera(const CStateManager& mgr) const {
  return *CGameCamera::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mGameCameraId));
}

void CCameraManager::SetCameraPaths(TUniqueId source, const NCameraData::TCameraPaths& paths) {
  mCameraPaths = paths;
  mCameraPathSourceId = source;
}

void CCameraManager::ClearCameraPaths() {
  mCameraPaths.clear();
  mCameraPathSourceId = kInvalidUniqueId;
}

TUniqueId CCameraManager::GetCameraPathSourceId() const { return mCameraPathSourceId; }

TUniqueId CCameraManager::GetCameraPathId(NCameraData::ECameraPathType type) const {
  if (int(type) < 0) {
    return kInvalidUniqueId;
  }
  return int(type) < mCameraPaths.size() ? mCameraPaths[type] : kInvalidUniqueId;
}

void CCameraManager::UpdateAudioListener(float dt, CStateManager& mgr) {
  const bool atCinematic = mCinematicCamera != nullptr && mCinematicCamera->IsAudioListener();
  const CVector3f before = GetAudioListenerTransform().GetTranslation();
  const CTransform4f xf = mAudioListenerUpdate->Update(mgr);
  const CVector3f delta = xf.GetTranslation() - before;
  CVector3f velocity(0.f, 0.f, 0.f);
  // A jump makes no wind.
  const bool moved = delta.IsNormalizable();
  if (!atCinematic && moved && delta.MagSquared() < 1.f) {
    velocity = delta * (1.f / dt);
  }
  mgr.UpdateListenerData(xf, velocity);
}

void CCameraManager::SetAudioListener(TUniqueId id, const CStateManager& mgr) {
  if (CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id)) != nullptr) {
    mAudioListenerId = id;
  }
}

void CCameraManager::ClearAudioListener(TUniqueId id) {
  if (mAudioListenerId == id) {
    mAudioListenerId = kInvalidUniqueId;
  }
}

void CCameraManager::SetAudioListenerUpdate(rstl::single_ptr< IAudioListenerUpdate > update) {
  mAudioListenerUpdate = rstl::move(update);
}

void CCameraManager::UpdateCameraPositionForAcousticBoundsFade(CStateManager& mgr) {
  mgr.SetCameraPositionForAcousticBoundsFade(GetCurrentCamera(mgr)->GetPlacement().mTranslation);
}

void CCameraManager::SetCameraWaterStateObject(rstl::single_ptr< ICameraWaterState > state) {
  mWaterState = rstl::move(state);
}

rstl::single_ptr< ISlot > CCameraManager::ConnectInsideFluidStateChangedCallback(
    const TFunctorR< void, CStateManager&, const bool >& callback) {
  return mWaterState->ConnectInsideFluidStateChangedCallback(callback);
}

bool CCameraManager::IsInsideFluid() const { return mWaterState->IsInsideFluid(); }

void CCameraManager::IncrementInsideFluidCount() { mWaterState->IncrementInsideFluidCount(); }

void CCameraManager::DecrementInsideFluidCount() { mWaterState->DecrementInsideFluidCount(); }

void CCameraManager::UpdateCameraFluidState(CStateManager& mgr) { mWaterState->Update(mgr); }

void CCameraManager::UpdateAdditiveFOV(CStateManager& mgr, float dt) {
  mAdditiveFOV = CRelAngle::FromRadians(0.f);
  for (rstl::vector< TUniqueId >::iterator it = mAdditiveFOVs.begin(); it != mAdditiveFOVs.end();) {
    CCameraAdditiveFOVGOC* const fov = CCameraAdditiveFOVGOC::CastToPtr(mgr.ObjectManager().ComponentById(*it));
    if (fov == nullptr) {
      it = mAdditiveFOVs.erase(it);
      continue;
    }
    fov->Update(dt);
    if (fov->IsDisabled()) {
      it = mAdditiveFOVs.erase(it);
    } else {
      mAdditiveFOV = CRelAngle::FromRadians(fov->GetFOV().AsRadians() + mAdditiveFOV.AsRadians());
      ++it;
    }
  }
}

void CCameraManager::UpdateFilters(float, CStateManager&) {}

void CCameraManager::Update(CStateManager& mgr, float dt) {
  const CVector3f before = GetCurrentCamera(mgr)->GetPlacement().mTransform.GetTranslation();
  mHintManager->UpdateHints(dt, mgr);
  mSystemHintManager->UpdateHints(dt, mgr);
  UpdateCameraTargets(mgr, dt);
  UpdateCameras(dt, mgr);
  UpdateAudioListener(dt, mgr);
  UpdateCameraPositionForAcousticBoundsFade(mgr);
  mShakerManager->Update(mgr, dt);
  mHUDCameraShakerManager->Update(mgr, dt);
  UpdateFilters(dt, mgr);
  UpdateAdditiveFOV(mgr, dt);
  UpdateCameraDelta(mgr, before);
}

void CCameraManager::UpdateCameraDelta(const CStateManager& mgr, const CVector3f& previous) {
  mCameraDelta = GetCurrentCamera(mgr)->GetPlacement().mTransform.GetTranslation() - previous;
}

void CCameraManager::ProcessInput(CStateManager& mgr, const CFinalInput& input) {
  if (mCinematicCamera != nullptr) {
    ProcessInputForCamera(mgr, input, *mCinematicCamera);
    CheckForCinematicSkip(mgr, input);
  } else {
    ProcessInputForCamera(mgr, input, GameCamera(mgr));
  }
  if (mInterpolationCamera != nullptr) {
    ProcessInputForCamera(mgr, input, *mInterpolationCamera);
  }
}

void CCameraManager::ProcessInputForCamera(CStateManager& mgr, const CFinalInput& input, CGameCamera& camera) {
  if (int(camera.GetPlayerIndex()) == -1 || int(camera.GetPlayerIndex()) == input.GetControllerIndex()) {
    camera.ProcessInput(mgr, input);
  }
}

void CCameraManager::CheckForCinematicSkip(CStateManager& mgr, const CFinalInput& input) {
  const CCinematicCamera* const cinematic = mCinematicCamera;
  if (cinematic == nullptr || mSkippedCinematicId != kInvalidUniqueId) {
    return;
  }
  const CStateManagerGameData::CCinematicSkipOptions& options = mgr.GameData()->GetCinematicSkipOptions();
  if (!(mSkippableTime >= options.mMinTime)) {
    return;
  }
  const SLdrCinematicCameraSettings& settings = cinematic->GetSettings();
  bool skippable = settings.x6d_ || (settings.x6c_ && (RProductionFlags::gCinemaSkipIgnorePreviouslySeenFlag ||
                                                       cinematic->IsPreviouslyViewed()));
  if (cinematic->GetState().mFinished) {
    skippable = skippable && mRequestedCinematicId != kInvalidUniqueId;
  }
  if (!skippable) {
    return;
  }
  const bool asked = mCinematicSkipConfirmTime > 0.f;
  if (int(GameCamera(mgr).GetPlayerIndex()) == -1) {
    return;
  }
  const CCommandFrame& commands = mgr.GetCommandFrame(GameCamera(mgr).GetPlayerIndex());
#ifdef REPRIMED
  const bool always = reprimed_skip_cinematics();
#else
  const bool always = false;
#endif
  if (!always && !commands.GetDigitalPressedInput(NControlCommands::GetDataEnumValueForCommand(NControlCommands::ECommand(1)),
                                                  input, CCommandFrame::kFM_Filtered)) {
    return;
  }
  if (asked || !options.mAskFirst) {
    mSkippedCinematicId = cinematic->GetCinematicId();
    if (mgr.GameData()->GetCinematicSkipOptions().mTellInstanceState) {
      mgr.GameInstanceState()->TransitionRequests().CreateCinematicSkip();
    }
  } else {
    CGameObjectComponent* const object =
        mgr.ObjectManager().ComponentById(mgr.GameData()->GetCinematicSkipObjectId());
    if (object != nullptr) {
      object->QueueScriptMsgs(mgr.GameData()->GetCinematicSkipOptions().mAskEvent, mgr);
      mCinematicSkipConfirmTime = options.mConfirmTime;
    }
  }
}

void CCameraManager::RequestCinematicCamera(const CStateManager&, TUniqueId id) {
  if (id != kInvalidUniqueId && id != mScriptCinematicId) {
    mRequestedCinematicId = id;
  }
}

void CCameraManager::CancelCinematicCamera(TUniqueId id) {
  if (mScriptCinematicId == id) {
    mCinematicCamera->Finish();
  } else if (mRequestedCinematicId == id) {
    mRequestedCinematicId = kInvalidUniqueId;
  }
}

void CCameraManager::UpdateCinematicSkip(CStateManager& mgr, float dt) {
  CGameObjectComponent* const object = mgr.ObjectManager().ComponentById(mgr.GameData()->GetCinematicSkipObjectId());
  if (mSkippedCinematicId != kInvalidUniqueId) {
    const bool waits = mgr.GameData()->GetCinematicSkipOptions().mTellInstanceState;
    const bool covered = mgr.GetGameInstanceState()->GetTransitionState().IsScreenCovered();
    if (!waits || covered) {
      StopCurrentCameraShakes();
      mAdditiveFOVs.clear();
      mAdditiveFOV = CRelAngle::FromRadians(0.f);
      mRequestedCinematicId = kInvalidUniqueId;
      mCinematicSkipped = true;
      NotifyCameraHint(mgr, mCinematicCamera->GetCameraHintId(), NCameraData::kNCS_CinematicSkipped);
      if (object != nullptr) {
        const NScriptMsg::EScriptEvent event = mgr.GameData()->GetCinematicSkipOptions().mSkippedEvent;
        if (event.mValue != NScriptMsg::skNoEvent.mValue) {
          object->QueueScriptMsgs(event, mgr);
        }
      }
    }
  }
  if (mCinematicSkipConfirmTime > 0.f) {
    mCinematicSkipConfirmTime -= dt;
    if (object != nullptr && mCinematicSkipConfirmTime <= 0.f) {
      const NScriptMsg::EScriptEvent event = mgr.GameData()->GetCinematicSkipOptions().mNotConfirmedEvent;
      if (event.mValue != NScriptMsg::skNoEvent.mValue) {
        object->QueueScriptMsgs(event, mgr);
      }
    }
  }
}

void CCameraManager::StopCurrentCameraShakes() {
  mShakerManager->Reset();
  mHUDCameraShakerManager->StopCurrentShakers();
}

void CCameraManager::UpdateCinematicCameraRequest(CStateManager& mgr) {
  if (mRequestedCinematicId != kInvalidUniqueId && mRequestedCinematicId != mScriptCinematicId) {
    StartCinematicCamera(mRequestedCinematicId, mgr);
    mRequestedCinematicId = kInvalidUniqueId;
  } else if (mCinematicCamera != nullptr) {
    if (mCinematicCamera->GetState().mNeedsReset) {
      mCinematicCamera->Reset(mgr);
      SendCameraNotificationStates(mgr, mScriptCinematicId, mScriptCinematicId);
    } else if (mCinematicSkipped) {
      StopCinematicCamera(mgr, kAI_No);
    } else if (mCinematicCamera->GetState().mFinished) {
      StopCinematicCamera(mgr, kAI_Yes);
    }
  }
}

void CCameraManager::StartCinematicCamera(TUniqueId id, CStateManager& mgr) {
  CCameraHintGOC* const hint = CameraHint(mgr, id);
  if (hint == nullptr) {
    return;
  }
  CCinematicCamera* const cinematic =
      CCinematicCamera::CastToPtr(mgr.ObjectManager().ComponentById(hint->CreateCameraFromHint(mgr)));
  if (cinematic == nullptr) {
    return;
  }
  const CGameCamera* const from = GetCurrentCamera(mgr);
  const TUniqueId fromHint =
      mInterpolationCamera != nullptr ? mInterpolationCamera->GetDestinationHintId() : from->GetCameraHintId();
  const bool first = mCinematicCamera == nullptr;
  if (first) {
    SetupCinematicCamera(*cinematic, mgr);
  } else {
    const TUniqueId cinematicId = cinematic->GetCinematicId();
    if (mSkippedCinematicId == kInvalidUniqueId) {
      if (cinematicId != mCinematicCamera->GetCinematicId() || !cinematic->IsSkippable()) {
        mSkippableTime = 0.f;
      }
    } else if (mSkippedCinematicId != cinematicId) {
      mSkippableTime = 0.f;
      mCinematicSkipped = false;
      mSkippedCinematicId = kInvalidUniqueId;
    }
  }
  SetScriptCinematicCameraId(mgr, id);
  HandleInterpolationToNewCamera(mgr, *from, *cinematic, TOptionalId());
  mCinematicCamera = cinematic;
  if (first) {
    mgr.AreaManager()->ForEachArea_CinematicStarted(mgr);
  }
  SendCameraNotificationStates(mgr, fromHint, cinematic->GetCameraHintId());
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::kUPE_FilteredEvent;
  event.mFilter.mValue = cinematic->GetSettings().x6e_ ? kOtherCinematicStarted : kNormalCinematicStarted;
  mgr.EmitUIProxyEvent(event);
  if (CCinematicCamera::CastToConstPtr(*from) != nullptr) {
    CCameraHintGOC* const fromHintComponent = CameraHint(mgr, from->GetCameraHintId());
    if (fromHintComponent != nullptr) {
      fromHintComponent->DeleteGameCamera(mgr);
    } else {
      mgr.ObjectManager().DeleteEntityRequest(*from);
    }
  }
}

void CCameraManager::SendCameraNotificationStates(CStateManager& mgr, TUniqueId from, TUniqueId to) {
  CCameraHintGOC* const toHint = CameraHint(mgr, to);
  if (toHint != nullptr) {
    toHint->NotifyCameraState(mgr, NCameraData::kNCS_Active);
    if (mInterpolationCamera == nullptr) {
      toHint->NotifyCameraState(mgr, NCameraData::kNCS_InterpolationFinished);
    }
  }
  if (from != to) {
    CCameraHintGOC* const fromHint = CameraHint(mgr, from);
    if (fromHint != nullptr) {
      fromHint->NotifyCameraState(mgr, NCameraData::kNCS_Inactive);
      if (mInterpolationCamera == nullptr) {
        fromHint->NotifyCameraState(mgr, NCameraData::kNCS_InterpolationEnded);
      }
    }
  }
}

void CCameraManager::StopCinematicCamera(CStateManager& mgr, EAllowInterpolation interpolate) {
  if (mCinematicCamera == nullptr) {
    return;
  }
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::kUPE_FilteredEvent;
  event.mFilter.mValue = kNormalCinematicStarted;
  mgr.EmitUIProxyEvent(event);
  SetScriptCinematicCameraId(mgr, kInvalidUniqueId);
  CGameCamera& to = GameCamera(mgr);
  if (interpolate == kAI_Yes && mSkippedCinematicId == kInvalidUniqueId) {
    HandleInterpolationToNewCamera(mgr, *mCinematicCamera, to, TOptionalId());
  } else {
    to.Reset(mgr);
  }
  CCinematicCamera* const cinematic = mCinematicCamera;
  mCinematicCamera = nullptr;
  mSkippedCinematicId = kInvalidUniqueId;
  mCinematicSkipped = false;
  mCinematicSkipSlot.reset(nullptr);
  mCinematicTime = 0.f;
  mgr.GameData()->ClearCinematicSkipObject();
  SendCameraNotificationStates(mgr, cinematic->GetCameraHintId(), to.GetCameraHintId());
  cinematic->Cleanup(mgr);
  CCameraHintGOC* const hint = CameraHint(mgr, cinematic->GetCameraHintId());
  if (hint != nullptr) {
    hint->DeleteGameCamera(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*cinematic);
  }
}

void CCameraManager::SetScriptCinematicCameraId(CStateManager& mgr, TUniqueId id) {
  if (mScriptCinematicId != id && mScriptCinematicId != kInvalidUniqueId) {
    CCameraHintGOC* const hint = CameraHint(mgr, mScriptCinematicId);
    if (hint != nullptr) {
      hint->SetPreviouslyViewed(mgr);
    }
  }
  mScriptCinematicId = id;
}

void CCameraManager::SetupCinematicCamera(const CCinematicCamera&, CStateManager& mgr) {
  StopCurrentCameraShakes();
  mAdditiveFOVs.clear();
  mAdditiveFOV = CRelAngle::FromRadians(0.f);
  mCinematicTime = 0.f;
  mSkippableTime = 0.f;
  mSkippedCinematicId = kInvalidUniqueId;
  mCinematicSkipSlot = mgr.Signals().mBeginFrame.Connect(
      TFunctorR< void, CStateManager&, const float >(this, &CCameraManager::UpdateCinematicSkip));
}

void CCameraManager::HandleInterpolationToNewCamera(CStateManager& mgr, const CGameCamera& from, CGameCamera& to,
                                                    TOptionalId customId) {
  const TUniqueId toHint = to.GetCameraHintId();
  TUniqueId fromHint = from.GetCameraHintId();
  const CInterpolationCamera* const interpolation = mInterpolationCamera;
  if (interpolation != nullptr) {
    const CGameCamera* const destination =
        CGameCamera::CastToPtr(mgr.ObjectManager().ComponentById(interpolation->GetDestinationCameraId()));
    if (destination != nullptr) {
      fromHint = destination->GetCameraHintId();
    }
  }
  SInterpolationData data = fromHint == toHint ? SInterpolationData::CreateResetSelfInterpolation()
                                               : SInterpolationData::CreateStandardInterpolation();
  const TUniqueId custom = customId.valid() ? *customId : check_for_custom_interpolation(mgr, fromHint, toHint);
  const CCustomInterpolationGOC* const component =
      CCustomInterpolationGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(custom));
  if (component != nullptr) {
    data = component->GetInterpolationData();
  } else if (CCinematicCamera::CastToConstPtr(&to) != nullptr || mHintManager->WasHintAddedThisFrame(toHint)) {
    data = to.GetInterpolationTo();
  } else {
    data = from.GetInterpolationFrom();
  }
  const SCameraState state = from.GetState();
  bool needed = false;
  if (data.IsValid()) {
    if ((data.mFlags & kIF_NoReset) == 0) {
      if ((data.mFlags & kIF_Reset) != 0) {
        to.Reset(mgr);
      } else {
        to.ResetFrom(mgr, from);
      }
    }
    needed = is_interpolation_needed(from, to, data.mFlags);
  } else if ((data.mFlags & kIF_NoReset) == 0) {
    to.Reset(mgr);
  }
  if (interpolation != nullptr) {
    CancelInterpolation(mgr);
  }
  if (needed) {
    StartInterpolation(mgr, from, state, to, data);
  }
}

TUniqueId CCameraManager::GetCinematicCameraId() const {
  return mCinematicCamera != nullptr ? mCinematicCamera->GetUniqueId() : kInvalidUniqueId;
}

bool CCameraManager::IsInDefaultCamera() const {
  return mCinematicCamera == nullptr && mGameCameraId == mDefaultCamera->GetUniqueId();
}

bool CCameraManager::IsInDefaultCameraSystem() const {
  return mGameCameraSystemId == mDefaultCameraSystem->GetUniqueId();
}

TUniqueId CCameraManager::GetGameCameraSystemId() const { return mGameCameraSystemId; }

void CCameraManager::CancelInterpolation(CStateManager& mgr) {
  if (mInterpolationCamera != nullptr) {
    NotifyCameraHint(mgr, mInterpolationCamera->GetFromHintId(), NCameraData::kNCS_InterpolationEnded);
    RemoveInterpolationCamera(mgr);
  }
}

void CCameraManager::RemoveInterpolationCamera(CStateManager& mgr) {
  if (mInterpolationCamera != nullptr) {
    mgr.ObjectManager().DeleteEntityRequest(*mInterpolationCamera);
    mInterpolationCamera = nullptr;
  }
}

void CCameraManager::StartInterpolation(CStateManager& mgr, const CGameCamera& from, const SCameraState& state,
                                        const CGameCamera& to, const SInterpolationData& data) {
  RemoveInterpolationCamera(mgr);
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  SGOComponentInfo info(id, kInvalidEditorId, NGameArea::GetGlobalAreaAssetId(mgr.GetType()),
                        SGOComponentInfo::kAOC_Yes, rstl::move(connections), rstl::move(links),
                        rstl::auto_ptr< const SGOComponentProperties >());
  SCameraState start(state);
  start.mNeedsReset = false;
  start.mFreelookDone = false;
  start.mFreelook = false;
  start.mFinished = false;
  mInterpolationCamera = NEW CInterpolationCamera(info, from, start, to, data);
  mgr.ObjectManager().AddGlobalEntity(mgr, *mInterpolationCamera);
  mInterpolationCamera->ResetFrom(mgr, from);
  if (mInterpolationCamera->ShouldEarlyOut(mgr)) {
    CancelInterpolation(mgr);
  }
}

void CCameraManager::StartTeleportFilterEffect() { mTeleportFilterAlpha = 0.95f; }

void CCameraManager::StartGameCamera(TUniqueId id, CStateManager& mgr) {
  CGameCamera* const camera = CGameCamera::CastToPtr(mgr.ObjectManager().ComponentById(id));
  if (camera == nullptr) {
    return;
  }
  CGameCamera* const old = mInterpolationCamera != nullptr ? mInterpolationCamera : &GameCamera(mgr);
  GameCameraSystem(mgr)->OnNewCameraCreated(mgr, camera->GetCameraHintId(), old->GetCameraHintId());
  const TUniqueId oldHint =
      mInterpolationCamera != nullptr ? mInterpolationCamera->GetDestinationHintId() : old->GetCameraHintId();
  old->Cleanup(mgr);
  if (mCinematicCamera == nullptr) {
    HandleInterpolationToNewCamera(mgr, *old, *camera, TOptionalId());
    SendCameraNotificationStates(mgr, oldHint, camera->GetCameraHintId());
  } else {
    camera->Reset(mgr);
  }
  mGameCameraId = camera->GetUniqueId();
}

void CCameraManager::StartGameCameraSystem(TUniqueId id, CStateManager& mgr) {
  CGameCameraSystem* const system = CGameCameraSystem::CastToPtr(mgr.ObjectManager().ComponentById(id));
  if (system != nullptr) {
    GameCameraSystem(mgr)->Cleanup(mgr);
    system->Start(mgr);
    mGameCameraSystemId = system->GetUniqueId();
  }
}

void CCameraManager::InitializeState(CStateManager& mgr) {
  RemoveInterpolationCamera(mgr);
  mSystemHintManager->CGameHintManager::Reset(mgr);
  mHintManager->CGameHintManager::Reset(mgr);
  StopCurrentCameraShakes();
  mAdditiveFOVs.clear();
  mAdditiveFOV = CRelAngle::FromRadians(0.f);
  ClearCameraPaths();
  SetScriptCinematicCameraId(mgr, kInvalidUniqueId);
  GameCamera(mgr).Reset(mgr);
  mTeleportFilterAlpha = 0.f;
  mAudioListenerId = kInvalidUniqueId;
  UpdateCameraPositionForAcousticBoundsFade(mgr);
}

void CCameraManager::SetupForInitialFrame(CStateManager& mgr) {
  StopCurrentCameraShakes();
  ResetCameraTargets(mgr);
  mHintManager->UpdateHints(0.f, mgr);
  UpdateCinematicCameraRequest(mgr);
  if (mCinematicCamera == nullptr) {
    CancelInterpolation(mgr);
    CurrentCamera(mgr)->Reset(mgr);
    mDefaultCameraSystem->Start(mgr);
  }
  UpdateCameraPositionForAcousticBoundsFade(mgr);
}

void CCameraManager::ResetForRespawn(CStateManager& mgr) {
  if (int(mgr.GetInitPhase()) == 10 && mCinematicCamera == nullptr) {
    SetupForInitialFrame(mgr);
  }
}

void CCameraManager::ResetCurrentCameraAndInterpolate(CStateManager& mgr, TOptionalId custom) {
  CGameCamera& camera = *CurrentCamera(mgr);
  HandleInterpolationToNewCamera(mgr, camera, camera, custom);
}

void CCameraManager::NotifyCurrentHintInvalidated() { mGameCameraId = mDefaultCamera->GetUniqueId(); }

void CCameraManager::NotifyCurrentSystemHintInvalidated() {
  mGameCameraSystemId = mDefaultCameraSystem->GetUniqueId();
}

TUniqueId CCameraManager::GetDefaultCameraId() const { return mDefaultCamera->GetUniqueId(); }

TUniqueId CCameraManager::GetGameCameraCreatorId(const CStateManager& mgr) const {
  return GetGameCamera(mgr).GetCameraHintId();
}

TUniqueId CCameraManager::GetDefaultCameraSystemId() const { return mDefaultCameraSystem->GetUniqueId(); }

TUniqueId CCameraManager::GetGameCameraSystemCreatorId(const CStateManager& mgr) const {
  return GetGameCameraSystem(mgr)->GetCreatorId();
}

const CGameCameraSystem* CCameraManager::GetGameCameraSystem(const CStateManager& mgr) const {
  return CGameCameraSystem::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mGameCameraSystemId));
}

bool CCameraManager::IsActiveCameraTarget(TUniqueId id) {
  return rstl::find(mCameraTargets.begin(), mCameraTargets.end(), id) != mCameraTargets.end();
}

void CCameraManager::AddCameraTarget(TUniqueId id) {
  if (!IsActiveCameraTarget(id)) {
    ReserveDoubling(mCameraTargets, mCameraTargets.size() + 1);
    mCameraTargets.push_back(id);
  }
}

void CCameraManager::RemoveCameraTarget(TUniqueId id) {
  const rstl::vector< TUniqueId >::iterator it = rstl::find(mCameraTargets.begin(), mCameraTargets.end(), id);
  if (it != mCameraTargets.end()) {
    mCameraTargets.erase(it);
  }
}

const rstl::vector< TUniqueId >& CCameraManager::GetCameraTargetList() const { return mCameraTargets; }

void CCameraManager::AddScreenShake(CStateManager& mgr, const CVector3f& position,
                                    NCameraData::EScreenShakeDirection direction, float amplitude, float duration) {
  if (mShakerManager.get() != nullptr) {
    mShakerManager->AddScreenShake(mgr, position, direction, amplitude, duration);
  }
}

void CCameraManager::AddScreenShake(CStateManager& mgr, const CVector3f& position, const CVector3f& amplitude) {
  if (mShakerManager.get() != nullptr) {
    mShakerManager->AddScreenShake(mgr, position, amplitude);
  }
}

IHUDCameraShakerUser& CCameraManager::HUDCameraShakerUser() { return mHUDCameraShakerManager->User(); }

const IHUDCameraShakerUser& CCameraManager::GetHUDCameraShakerUser() const {
  return mHUDCameraShakerManager->GetUser();
}

void CCameraManager::SetHUDCameraShakerManager(rstl::single_ptr< IHUDCameraShakerManager > manager) {
  mHUDCameraShakerManager = rstl::move(manager);
}

void CCameraManager::EnableCameraShakes(bool enable) {
  mShakerManager->EnableCameraShaking(enable);
  HUDCameraShakerUser().EnableHUDCameraShaking(enable);
}

int CCameraManager::AddCameraShaker(CStateManager& mgr, const CCameraShakerData& data, uint accumulator) {
  return mShakerManager->AddCameraShaker(mgr, data, accumulator);
}

void CCameraManager::RemoveCameraShaker(int id) { mShakerManager->RemoveCameraShaker(id); }

CVector3f CCameraManager::GetShakeCurrentAccumulatorTranslation() const {
  return mShakerManager->GetCurrentAccumulatorTranslation();
}

CVector2f CCameraManager::GetShakeCurrentAccumulatorRotation() const {
  return mShakerManager->GetCurrentAccumulatorRotation();
}

void CCameraManager::AddAdditiveFOV(const CCameraAdditiveFOVGOC& fov) {
  if (rstl::find(mAdditiveFOVs.begin(), mAdditiveFOVs.end(), fov.GetUniqueId()) == mAdditiveFOVs.end()) {
    ReserveDoubling(mAdditiveFOVs, mAdditiveFOVs.size() + 1);
    mAdditiveFOVs.push_back(fov.GetUniqueId());
  }
}

const CRelAngle& CCameraManager::GetAdditiveFOV() const { return mAdditiveFOV; }

namespace {
struct SHasId {
  const CGameObjectComponent& mHint;
  inline bool operator()(const CCameraManager::SScriptHint& item) const { return item.mId == mHint.GetUniqueId(); }
};
struct SLowerPriority {
  inline bool operator()(const CCameraManager::SScriptHint& item, float priority) const {
    return item.mPriority < priority;
  }
};
} // namespace

typedef rstl::vector< CCameraManager::SScriptHint > TScriptHints;

static inline void AddScriptHint(TScriptHints& hints, const CGameObjectComponent& hint, float priority) {
  const SHasId hasId = {hint};
  if (rstl::find_if(hints.begin(), hints.end(), hasId) == hints.end()) {
    const TScriptHints::iterator at = rstl::lower_bound(hints.begin(), hints.end(), priority, SLowerPriority());
    const CCameraManager::SScriptHint item = {hint.GetUniqueId(), priority};
    hints.insert_into(at, 1, rstl::const_counting_iterator< CCameraManager::SScriptHint >(&item, 0));
  }
}

static inline void RemoveScriptHint(TScriptHints& hints, const CGameObjectComponent& hint) {
  const SHasId hasId = {hint};
  const TScriptHints::iterator it = rstl::remove_if(hints.begin(), hints.end(), hasId);
  if (it != hints.end()) {
    hints.erase(it); // only the first of what is left over, but there is never more than one
  }
}

template < typename T >
static inline const T* GetScriptHint(const CStateManager& mgr, const TScriptHints& hints) {
  return hints.empty() ? nullptr
                       : static_cast< const T* >(mgr.GetObjectManager().GetComponentById(hints.back().mId));
}

void CCameraManager::AddPredictivePitchHint(const CCameraPredictivePitchHintGOC& hint) {
  AddScriptHint(mPredictivePitchHints, hint, hint.GetData().mPriority);
}

void CCameraManager::RemovePredictivePitchHint(const CCameraPredictivePitchHintGOC& hint) {
  RemoveScriptHint(mPredictivePitchHints, hint);
}

const CCameraPredictivePitchHintGOC* CCameraManager::GetPredictivePitchHint(const CStateManager& mgr) const {
  return GetScriptHint< CCameraPredictivePitchHintGOC >(mgr, mPredictivePitchHints);
}

void CCameraManager::AddPredictiveYawHint(const CCameraPredictiveYawHintGOC& hint) {
  AddScriptHint(mPredictiveYawHints, hint, hint.GetData().mPriority);
}

void CCameraManager::RemovePredictiveYawHint(const CCameraPredictiveYawHintGOC& hint) {
  RemoveScriptHint(mPredictiveYawHints, hint);
}

const CCameraPredictiveYawHintGOC* CCameraManager::GetPredictiveYawHint(const CStateManager& mgr) const {
  return GetScriptHint< CCameraPredictiveYawHintGOC >(mgr, mPredictiveYawHints);
}

void CCameraManager::AddPointOfInterest(const CCameraPointOfInterestGOC& point) {
  AddScriptHint(mPointsOfInterest, point, point.GetData().mPriority);
}

void CCameraManager::RemovePointOfInterest(const CCameraPointOfInterestGOC& point) {
  RemoveScriptHint(mPointsOfInterest, point);
}

const CCameraPointOfInterestGOC* CCameraManager::GetPointOfInterest(const CStateManager& mgr) const {
  return GetScriptHint< CCameraPointOfInterestGOC >(mgr, mPointsOfInterest);
}

bool CCameraManager::AllowPause() const {
  return mCinematicCamera != nullptr ? mCinematicCamera->GetSettings().x71_ : true;
}

const CTransform4f& CCameraManager::GetAudioListenerTransform() const {
  return mAudioListenerUpdate->GetAudioListenerTransform();
}
