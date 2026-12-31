#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimTime.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CCreatureAnimFSMAccessors.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CPlayerDeathFallGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NActorUtils.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimationController.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSetAllowRenderPayload.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderCharacterModel.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

using NAnimationController::EAnimationFacing;

static const uint kFSMControllerType = 0x8f6c4769;        // CFSMControllerGOC
static const uint kDynamicActorCollisionType = 0x21c57d2b; // CDynamicActorCollisionGOC
static const uint kResetObjectType = 0x7db10f4c;           // CResetObjectGOC
static const uint kCreatureMovementType = 0xa60a6693;      // CCreatureMovementGOC
static const uint kCreatureTargetingType = 0x2095a979;     // CCreatureTargetingGOC
static const uint kAnimationMountRiderType = 0x5453c979;   // CAnimationMountRiderGOC

// The names of these are guesses.
static const NScriptMsg::EScriptEvent skRenderingStarted = {0x0cb4ab75};
static const NScriptMsg::EScriptEvent skRenderingStopped = {0x607cfe4e};
static const NScriptMsg::EScriptEvent skNoEvent = {0};
static const NScriptMsg::EScriptEvent skScriptEvent0 = {0xa55785df}; // one for each type of event
static const NScriptMsg::EScriptEvent skScriptEvent1 = {0xd4abb936};
static const NScriptMsg::EScriptEvent skScriptEvent2 = {0xda49ea70};

// By the state machine's value.
static const CAnimationMovementHandler::TMovementFlags skMovementConstraints[] = {
    CAnimationMovementHandler::skMovementFlagsNone,
    CAnimationMovementHandler::skMovementFlagsStopTranslation,
    CAnimationMovementHandler::skMovementFlagsStopRotation,
    CAnimationMovementHandler::skMovementFlagsStopTranslationAndRotation,
};

static const float skMaxPlaybackRateModifier = 10.f;

COMPONENT_CASTS_SOURCE(CAnimationControllerGOC, 0xbca078f7)

COMPONENT_TYPE_SOURCE(CAnimationControllerGOC, 0xbca078f7)

COMPONENT_INTERFACE_SOURCE(CAnimationControllerGOC, 0xbca078f7)

void CAnimationControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x480389d7:
    OnAction_SetPlaybackRateModifier(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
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
  case 0x62db83f5:
    OnAction_SetAllowRender(mgr, msg, PayloadOf< SLdrSetAllowRenderPayload >(msg));
    break;
  case 0x8a747945:
    OnAction_SetTurnSpeed(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x8f498444:
    OnAction_UnfreezePlayback(mgr, msg);
    break;
  case 0xcab0b766:
    OnAction_FreezePlayback(mgr, msg);
    break;
  case 0xfed6f110:
    OnAction_RestoreDefaultTurnSpeed(mgr, msg);
    break;
  }
}

void CAnimationControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  mThinkSlot.Disconnect();
  mAfterThinkSlot.Disconnect();
  mPostPhysicsUpdateSlot.Disconnect();
  mUpdateRenderStateSlot.Disconnect();
  mMovementSlot.reset();
  mUserEventSlot.reset();
  mScriptEventSlot.reset();
  mPlayerDeathFallSlot.reset();
  mProxy->GetController().StateMachineInstance().ShutdownFSM(mgr);
  mRenderMethod->Shutdown(mgr, *this);
}

void CAnimationControllerGOC::OnAction_SetAllowRender(CStateManager&, const CScriptMsg&,
                                                      const SLdrSetAllowRenderPayload& payload) {
  mWantedShouldRender = payload.x8_ ? kSRF_Yes : kSRF_No;
}

void CAnimationControllerGOC::OnAction_SetTurnSpeed(CStateManager&, const CScriptMsg&,
                                                    const SLdrRealActionPayload& payload) {
  AnimationController().SetTurnSpeed(CRelAngle::FromDegrees(payload.mValue).AsDegrees());
}

void CAnimationControllerGOC::OnAction_RestoreDefaultTurnSpeed(CStateManager&, const CScriptMsg&) {
  RestoreDefaultTurnSpeed();
}

void CAnimationControllerGOC::OnAction_FreezePlayback(CStateManager&, const CScriptMsg&) {
  if (IsReallyActive()) {
    mPlaybackFrozen = true;
  }
}

void CAnimationControllerGOC::OnAction_UnfreezePlayback(CStateManager&, const CScriptMsg&) {
  if (IsReallyActive()) {
    mPlaybackFrozen = false;
  }
}

void CAnimationControllerGOC::OnAction_SetPlaybackRateModifier(CStateManager&, const CScriptMsg&,
                                                               const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    SetPlaybackRateModifier(payload.mValue);
  }
}

// Null if the properties have none.
static inline CRenderMethodAnim* build_render_method(const SLdrAnimationController& properties) {
  const rstl::auto_ptr< CRenderCharacterModel > method = CRenderCharacterModel::BuildFromScriptData(properties.x8_);
  return method.owns() ? method.release() : nullptr;
}

CAnimationControllerGOC::CAnimationControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAnimationControllerGOC::Think)
, mAfterThinkSlot(*this, &CAnimationControllerGOC::AfterThink)
, mPostPhysicsUpdateSlot(*this, &CAnimationControllerGOC::PostPhysicsUpdate)
, mUpdateRenderStateSlot(*this, &CAnimationControllerGOC::UpdateRenderState)
, mRenderMethod(build_render_method(Properties< SLdrAnimationController >()))
, mUserEventRouter(*this)
, mAnimationFacingCallback()
, mAnimationRemapper()
, mFreezeBlend(0.f)
, mPlaybackRateModifier(1.f)
, mTimeSinceIgnoringDilation(-1.f)
, mCurrentShouldRender(kSRF_Yes)
, mWantedShouldRender(kSRF_Yes)
, mPlaybackFrozen(false)
, mRestoreSkinOnReset(false)
, mCallbacksUnsorted(false)
, mIgnoreTimeDilation(false) {}

// How much of the difference to the level's time to take, half a second after ignoring it. The name is a guess.
static inline float dilation_blend(float time) { return CMath::FastMin(CMath::FastMax(0.f, time + time), 1.f); }

void CAnimationControllerGOC::Think(CStateManager& mgr, float dt) {
  SortPrioritizedFunctorLists();

  const SLdrAnimationController& properties = Properties< SLdrAnimationController >();
  const bool cinematic = properties.x3c_ && NActorUtils::should_freeze_for_cinematic(*EntityGOC(), mgr);
  const SLdrAnimationController& times = Properties< SLdrAnimationController >();
  if (cinematic || mPlaybackFrozen) {
    if (cinematic || times.x34_ <= 0.f) {
      mFreezeBlend = 1.f;
    } else {
      mFreezeBlend += dt * FastReciprocalF(times.x34_);
    }
  } else if (times.x38_ <= 0.f) {
    mFreezeBlend = 0.f;
  } else {
    mFreezeBlend -= dt * FastReciprocalF(times.x38_);
  }
  mFreezeBlend = CMath::FastMin(CMath::FastMax(0.f, mFreezeBlend), 1.f);

  if (GetCurrentPlaybackRate() >= float(CAnimTime::skRatePrecisionInv)) {
    float step = dt;
    if (mIgnoreTimeDilation) {
      step = mgr.TimeDilation()->GetTimeStep();
    } else if (mTimeSinceIgnoringDilation >= 0.f) {
      const float ownStep = mgr.TimeDilation()->GetTimeStep();
      mTimeSinceIgnoringDilation += ownStep;
      const float blend = dilation_blend(mTimeSinceIgnoringDilation);
      step = ownStep + (dt - ownStep) * blend;
      if (blend == 1.f) {
        mTimeSinceIgnoringDilation = -1.f;
      }
    }
    mProxy->Update(mgr, step, dt, (1.f - mFreezeBlend) * mPlaybackRateModifier);
    NotifyAnimationFSMUpdated(mgr, dt);
    mRenderMethod->AnimationThink(mgr, step * mMovementHandler.GetPlaybackScale());
    mMovementHandler.Update(mgr, mProxy->GetController().GetChar(), dt);
  }
}

void CAnimationControllerGOC::AfterThink(CStateManager& mgr, float) {
  mProxy->GetController().GetChar().BuildPose();

  const CEntityGOC& entity = *EntityGOC();
  EShouldRenderFlags render = mWantedShouldRender;
  const CCameraManager* cameras = mgr.GetDisplayManager()->GetCameraManager();
  if (render == kSRF_Yes && cameras->IsInCinematicCamera()) {
    const CDataEnumBitField& shown = cameras->GetCinematicCamera()->GetFactions();
    if (!shown.AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), entity))) {
      const CCreatureTargetingGOC* targeting =
          FindComponent< CCreatureTargetingGOC >(mgr, entity, kCreatureTargetingType);
      render = targeting != nullptr &&
                       NFaction::AmbientAI(mgr).AnyMatchingSetBits(
                           NFaction::GetFactions(mgr.GetObjectManager(), entity)) &&
                       targeting->HasFactionResponseToTarget(mgr, NFaction::EResponse(4))
                   ? kSRF_Yes
                   : kSRF_No;
    }
  }
  ApplyNewShouldRenderSettingIfNeeded(mgr, render);
}

void CAnimationControllerGOC::PostPhysicsUpdate(CStateManager& mgr, float dt) {
  float step = dt;
  if (mIgnoreTimeDilation) {
    step = mgr.TimeDilation()->GetTimeStep();
  } else if (mTimeSinceIgnoringDilation >= 0.f) {
    const float blend = dilation_blend(mTimeSinceIgnoringDilation);
    const float ownStep = mgr.TimeDilation()->GetTimeStep();
    step = ownStep + blend * (dt - ownStep);
    if (blend == 1.f) {
      mTimeSinceIgnoringDilation = -1.f;
    }
  }
  CChar& character = mProxy->GetController().GetChar();
  mProceduralAnimManager.Update(EntityGOC()->Placement().mTransform, character, UpdateProceduralAnimation(mgr, step),
                                step);
}

void CAnimationControllerGOC::UpdateRenderState(const CStateManager& mgr) { mRenderMethod->UpdateRenderState(mgr); }

CAnimationControllerGOC::~CAnimationControllerGOC() {}

void CAnimationControllerGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  if (mRenderMethod) {
    mRenderMethod->SetActive(IsReallyActive());
    mRenderMethod->Create(mgr, *this, Properties< SLdrAnimationController >().mModelLightingData,
                          NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::ERenderTargetScene(0)));
    if (mRenderMethod->GetCharacter() != nullptr) {
      return;
    }
  }
  mgr.ObjectManager().DeleteEntityRequest(*this);
}

void CAnimationControllerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CEntityGOC& entity = *EntityGOC();
  mRenderMethod->EntityLoaded(mgr, *this, Properties< SLdrAnimationController >().mModelLightingData);
  const SLdrModelLightingData& lighting = Properties< SLdrAnimationController >().mModelLightingData;
  mRenderMethod->SetColorEffect(IRenderMethod::kCE_Effect3, CColor4f::ScaleRGB(lighting.x0_, lighting.x10_));

  CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kFSMControllerType);
  if (controller == nullptr) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  controller->EnableFSMControllerUpdate(false);
  IPhysicsGOC* const physics = FindComponent< CDynamicActorCollisionGOC >(mgr, entity, kDynamicActorCollisionType);
  const TUniqueId mountRiderId =
      entity.GetFirstComponentByInterfaceType(mgr.ObjectManager(), EComponentInterfaceType(kAnimationMountRiderType));
  const rstl::ncrc_ptr< IActorAnimFSMAccessors > accessors(NEW CCreatureAnimFSMAccessors(mountRiderId));
  mProxy.reset(NEW CAnimationControllerProxy(
      entity, *mRenderMethod->Character(), physics, &controller->Controller(), accessors,
      CAnimationController::EAnimationChannel(0), Properties< SLdrAnimationController >().x30_,
      mRenderMethod->GetScriptedPlaybackRate()));
  if (mAnimationRemapper) {
    mProxy->GetController().SetParameterDataRemapFunctor(mAnimationRemapper);
  }
  if (CAnimationMountRiderGOC* mountRider =
          CAnimationMountRiderGOC::CastToPtr(mgr.ObjectManager().ComponentById(mountRiderId))) {
    mountRider->SetAnimationController(&mProxy->GetController());
  }
  AddAnimationUserEventHandlers();
}

void CAnimationControllerGOC::AddAnimationUserEventHandlers() {
  typedef CAnimationUserEventRouter::THandler THandler;
  mUserEventRouter.AddHandler(20160, THandler(this, &CAnimationControllerGOC::HandleEnableVisibilityState));
  mUserEventRouter.AddHandler(20161, THandler(this, &CAnimationControllerGOC::HandleEnableVisibilityState));
  mUserEventRouter.AddHandler(20162, THandler(this, &CAnimationControllerGOC::HandleEnableVisibilityState));
  mUserEventRouter.AddHandler(20163, THandler(this, &CAnimationControllerGOC::HandleEnableVisibilityState));
  mUserEventRouter.AddHandler(20164, THandler(this, &CAnimationControllerGOC::HandleEnableVisibilityState));
  mUserEventRouter.AddHandler(20170, THandler(this, &CAnimationControllerGOC::HandleDisableVisibilityState));
  mUserEventRouter.AddHandler(20171, THandler(this, &CAnimationControllerGOC::HandleDisableVisibilityState));
  mUserEventRouter.AddHandler(20172, THandler(this, &CAnimationControllerGOC::HandleDisableVisibilityState));
  mUserEventRouter.AddHandler(20173, THandler(this, &CAnimationControllerGOC::HandleDisableVisibilityState));
  mUserEventRouter.AddHandler(20174, THandler(this, &CAnimationControllerGOC::HandleDisableVisibilityState));
  mUserEventRouter.AddHandler(20180, THandler(this, &CAnimationControllerGOC::HandleUseAltParameterDatabase));
  mUserEventRouter.AddHandler(20181, THandler(this, &CAnimationControllerGOC::HandleUseAltParameterDatabase));
  mUserEventRouter.AddHandler(20182, THandler(this, &CAnimationControllerGOC::HandleUseAltParameterDatabase));
  mUserEventRouter.AddHandler(20183, THandler(this, &CAnimationControllerGOC::HandleUseAltParameterDatabase));
  mUserEventRouter.AddHandler(20184, THandler(this, &CAnimationControllerGOC::HandleUseAltParameterDatabase));
  mUserEventRouter.AddHandler(20250, THandler(this, &CAnimationControllerGOC::HandleRestoreDefaultSkin));
  mUserEventRouter.AddHandler(20251, THandler(this, &CAnimationControllerGOC::HandleChangeSkin));
  mUserEventRouter.AddHandler(20260, THandler(this, &CAnimationControllerGOC::HandleSelectSubCharacter));
  mUserEventRouter.AddHandler(20270, THandler(this, &CAnimationControllerGOC::HandleIgnoreTimeDilation));
}

void CAnimationControllerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  SortPrioritizedFunctorLists();
}

void CAnimationControllerGOC::SortPrioritizedFunctorLists() {
  if (mCallbacksUnsorted) {
    rstl::sort(mRotationCallbacks.begin(), mRotationCallbacks.end());
    rstl::sort(mDisplacementCallbacks.begin(), mDisplacementCallbacks.end());
    rstl::sort(mProceduralAnimationCallbacks.begin(), mProceduralAnimationCallbacks.end());
    mCallbacksUnsorted = false;
  }
}

void CAnimationControllerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  const bool active = IsReallyActive();
  SetFunctorsActive(active);
  if (!active) {
    mProxy->GetController().StateMachineInstance().ResetFSM(mgr);
  }
}

void CAnimationControllerGOC::SetFunctorsActive(bool active) {
  mThinkSlot.SetActive(active);
  mAfterThinkSlot.SetActive(active);
  mUpdateRenderStateSlot.SetActive(active);
  mRenderMethod->SetActive(active);
  SetActiveAnimationMovementHandle(active);
  SetActiveAnimationEventHandles(active);
}

NGeneration::EResetResult CAnimationControllerGOC::ResetForGeneration(CStateManager& mgr,
                                                                      const NGeneration::SGenerateOptions&) {
  mRenderMethod->EntityLoaded(mgr, *this, Properties< SLdrAnimationController >().mModelLightingData);
  const SLdrModelLightingData& lighting = Properties< SLdrAnimationController >().mModelLightingData;
  mRenderMethod->SetColorEffect(IRenderMethod::kCE_Effect3, CColor4f::ScaleRGB(lighting.x0_, lighting.x10_));
  SortPrioritizedFunctorLists();
  Reset(mgr, NResetObject::SResetContext(0));
  return NGeneration::EResetResult(0);
}

void CAnimationControllerGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext&) {
  mMovementHandler.SetFlags(CAnimationMovementHandler::TMovementFlags(0));
  mProxy->GetController().SetSide(NAnimationController::kAF_PositiveX);
  mProxy->GetController().SetJustReset();
  mProxy->GetController().GetChar().ClearAllEffects();
  mProxy->GetController().GetChar().StopAllLoopedSounds();
  RestoreDefaultTurnSpeed();
  mAnimationFacingCallback = TAnimationFacingCallback();
  if (mRenderMethod) {
    mRenderMethod->InitializeAnimationStates();
  }
  if (mRestoreSkinOnReset) {
    RestoreDefaultSkin();
    mRestoreSkinOnReset = false;
  }
  mFreezeBlend = 0.f;
  mPlaybackRateModifier = 1.f;
  mPlaybackFrozen = false;
  mProxy->GetController().LocomotionState().FullReset();
  ApplyNewShouldRenderSettingIfNeeded(mgr, kSRF_Yes);
}

void CAnimationControllerGOC::SetActiveAnimationMovementHandle(bool active) {
  if (active) {
    mMovementSlot = mMovementHandler.Signal().Connect(TFunctorR< void, CStateManager&, const float >(
        this, &CAnimationControllerGOC::ModifyAnimationMovementTranslation));
  } else {
    mMovementSlot.reset();
  }
}

void CAnimationControllerGOC::SetActiveAnimationEventHandles(bool active) {
  if (active) {
    mUserEventSlot = mRenderMethod->ConnectUserEvent(TFunctorR< void, CStateManager&, const CAnimUserNotify& >(
        this, &CAnimationControllerGOC::RouteAnimationUserEvent));
    mScriptEventSlot = mRenderMethod->ConnectScriptEvent(TFunctorR< void, CStateManager&, const CAnimScriptNotify& >(
        this, &CAnimationControllerGOC::HandleScriptEvent));
  } else {
    mUserEventSlot.reset();
    mScriptEventSlot.reset();
  }
}

CAnimationController& CAnimationControllerGOC::AnimationController() { return mProxy->GetController(); }

void CAnimationControllerGOC::RestoreDefaultTurnSpeed() {
  AnimationController().SetTurnSpeed(
      CRelAngle::FromDegrees(Properties< SLdrAnimationController >().x30_).AsDegrees());
}

void CAnimationControllerGOC::SetPlaybackRateModifier(float modifier) {
  if (modifier >= 0.f && modifier <= skMaxPlaybackRateModifier) {
    mPlaybackRateModifier = CMath::FastMin(CMath::FastMax(0.f, modifier), skMaxPlaybackRateModifier);
  }
}

void CAnimationControllerGOC::RestoreDefaultSkin() {
  if (CRenderCharacterModel* model = mRenderMethod->AsRenderCharacterModel()) {
    model->RestoreDefaultModel();
    mRestoreSkinOnReset = false;
  }
}

void CAnimationControllerGOC::ApplyNewShouldRenderSettingIfNeeded(CStateManager& mgr, EShouldRenderFlags render) {
  if (mCurrentShouldRender != render) {
    if (CChar* character = mRenderMethod->Character()) {
      character->EnableAudioEvents(render == kSRF_Yes);
      character->EnableParticleEvents(render == kSRF_Yes);
      if (render != kSRF_Yes && mCurrentShouldRender == kSRF_Yes) {
        character->ClearAllEffects();
      }
    }
    mRenderMethod->SetShouldRender(render == kSRF_Yes);
    mCurrentShouldRender = render;
    NotifyShouldRenderChanged(mgr, render);
  }
}

void CAnimationControllerGOC::ConnectAnimationRotation(const TRotationCallback& callback,
                                                       EAnimationRotationPriority priority) {
  rstl::reserve_by_doubling(mRotationCallbacks, ulong(long(mRotationCallbacks.size()) + 1), 1);
  mRotationCallbacks.push_back(CSortedFunctor< TRotationCallback >(priority, callback));
  mCallbacksUnsorted = true;
}

void CAnimationControllerGOC::ConnectAnimationDisplacement(const TDisplacementCallback& callback,
                                                           EAnimationDisplacementPriority priority) {
  rstl::reserve_by_doubling(mDisplacementCallbacks, ulong(long(mDisplacementCallbacks.size()) + 1), 1);
  mDisplacementCallbacks.push_back(CSortedFunctor< TDisplacementCallback >(priority, callback));
  mCallbacksUnsorted = true;
}

void CAnimationControllerGOC::ConnectUpdateProceduralAnimation(const TProceduralAnimationCallback& callback,
                                                               EUpdateProceduralAnimationPriority priority) {
  rstl::reserve_by_doubling(mProceduralAnimationCallbacks, ulong(long(mProceduralAnimationCallbacks.size()) + 1), 1);
  mProceduralAnimationCallbacks.push_back(CSortedFunctor< TProceduralAnimationCallback >(priority, callback));
  mCallbacksUnsorted = true;
}

void CAnimationControllerGOC::ConnectAnimationFSMUpdateCompleted(const TFSMUpdateCompletedCallback& callback) {
  rstl::reserve_by_doubling(mFSMUpdateCompletedCallbacks, ulong(long(mFSMUpdateCompletedCallbacks.size()) + 1), 1);
  mFSMUpdateCompletedCallbacks.push_back(callback);
}

void CAnimationControllerGOC::ConnectGetAnimationFacing(const TAnimationFacingCallback& callback) {
  mAnimationFacingCallback = callback;
}

float CAnimationControllerGOC::GetCurrentPlaybackRate() const {
  return mProxy->GetController().GetBasePlaybackRate() * (1.f - mFreezeBlend) * mPlaybackRateModifier;
}

void CAnimationControllerGOC::NotifyAnimationFSMUpdated(CStateManager& mgr, float dt) {
  for (const TFSMUpdateCompletedCallback& callback : mFSMUpdateCompletedCallbacks) {
    callback(mgr, dt);
  }
}

const CProceduralAnimationInfo CAnimationControllerGOC::UpdateProceduralAnimation(CStateManager& mgr, float dt) {
  for (const CSortedFunctor< TProceduralAnimationCallback >& callback : mProceduralAnimationCallbacks) {
    const CProceduralAnimationInfo info = callback.GetFunctor()(mgr, dt);
    if (info.GetMode() != CProceduralAnimationInfo::kM_None) {
      return info;
    }
  }
  return CProceduralAnimationInfo();
}

// Where a movement goes, seen from the actor: it may stand on its head.
static inline EAnimationFacing facing_of(const CPhysicsObject& object, const CVector3f& movement) {
  static const EAnimationFacing skFacings[2][2] = {
      {NAnimationController::kAF_NegativeX, NAnimationController::kAF_PositiveX},
      {NAnimationController::kAF_NegativeY, NAnimationController::kAF_PositiveY},
  };
  CVector3f direction = movement;
  const CTransform4f xf = object.GetTransform();
  if (CVector3f::Dot(xf.GetColumn(1), CVector3f::skUpVector) < 0.f) {
    direction = -direction;
  }
  direction.SetZ(0.f);
  if (close_enough(direction, CVector3f::skZeroVector, 0.0001f)) {
    return NAnimationController::kAF_PositiveX;
  }
  const int axis = direction.GetLargestMagnitudeDim();
  return skFacings[axis][direction[axis] < 0.f ? 0 : 1];
}

void CAnimationControllerGOC::AnimationFacingDirectionChanged(CStateManager& mgr, const CVector3f& direction) {
  EAnimationFacing facing = NAnimationController::kAF_Unknown;
  if (mAnimationFacingCallback) {
    facing = mAnimationFacingCallback(mgr);
  } else if (const CDynamicActorCollisionGOC* collision =
                 FindComponent< CDynamicActorCollisionGOC >(mgr, *EntityGOC(), kDynamicActorCollisionType)) {
    if (const CPhysicsObject* object = collision->CDynamicActorCollisionGOC::GetPhysicsObject(mgr)) {
      facing = facing_of(*object, direction);
    }
  }
  mProxy->GetController().SetSide(facing);
}

const CAnimationController& CAnimationControllerGOC::GetAnimationController() const { return mProxy->GetController(); }

const CChar* CAnimationControllerGOC::GetCharacter() const { return mRenderMethod->GetCharacter(); }

CChar* CAnimationControllerGOC::Character() { return mRenderMethod->Character(); }

float CAnimationControllerGOC::GetBasePlaybackRate() const { return mProxy->GetController().GetBasePlaybackRate(); }

void CAnimationControllerGOC::UseAlternateSkin(uint name) {
  if (CRenderCharacterModel* model = mRenderMethod->AsRenderCharacterModel()) {
    model->SelectModelByNameHashCRC(name);
    mRestoreSkinOnReset = true;
  }
}

void CAnimationControllerGOC::HandlePlayerDeathfall(CStateManager&, const CVector3f&) {
  mProxy->GetController().GetChar().ClearAllEffects();
}

void CAnimationControllerGOC::SetAnimationMovementConstraintFlags(CStateManager&, const CFSMProperties& properties,
                                                                  float) {
  if (const SLdrFSMEditorFunctionWithPASEnum* data = SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    mMovementHandler.SetFlags(skMovementConstraints[data->mParameter.GetValue()]);
  }
}

void CAnimationControllerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  EntityGOC()->GetArea()->AfterPhysics().Connect(mPostPhysicsUpdateSlot);
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);

  CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* controller = FindComponent< CFSMControllerGOC >(mgr, entity, kFSMControllerType)) {
    controller->ConnectConnectFSM(
        CFSMControllerGOC::TConnectFSMCallback(this, &CAnimationControllerGOC::ConnectFSM),
        CFSMControllerGOC::EConnectFSMPriority(0));
  }
  if (CResetObjectGOC* reset = FindComponent< CResetObjectGOC >(mgr, entity, kResetObjectType)) {
    reset->ConnectReset(TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >(
        this, &CAnimationControllerGOC::Reset));
  }
  if (CCreatureMovementGOC* movement = FindComponent< CCreatureMovementGOC >(mgr, entity, kCreatureMovementType)) {
    movement->ConnectAnimationFacingDirectionChanged(TFunctorR< void, CStateManager&, const CVector3f& >(
        this, &CAnimationControllerGOC::AnimationFacingDirectionChanged));
  }
  if (CPlayerDeathFallGOC* deathFall = mgr.GameData()->GetPlayerDeathFallGOC(mgr)) {
    mPlayerDeathFallSlot =
        deathFall->ConnectPlayerDeathFallRespawn(TFunctorR< void, CStateManager&, const CVector3f& >(
            this, &CAnimationControllerGOC::HandlePlayerDeathfall));
  }
  SetFunctorsActive(IsReallyActive());
}

void CAnimationControllerGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  mProxy->SetupAnimStateMachine(machine);

  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("SetAnimationMovementConstraintFlags"),
       SFSMFunctionConnection::TCallback(this, &CAnimationControllerGOC::SetAnimationMovementConstraintFlags)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CAnimationControllerGOC::ModifyAnimationMovementTranslation(CStateManager& mgr, float) {
  if (!mMovementHandler.HasAny(
          CAnimationMovementHandler::TMovementFlags(1 << CAnimationMovementHandler::kMF_StopRotation))) {
    CQuaternion rotation = mMovementHandler.GetAdjustedRotationDelta();
    NotifyAnimationRotation(mgr, rotation);
  }
  if (!mMovementHandler.HasAny(
          CAnimationMovementHandler::TMovementFlags(1 << CAnimationMovementHandler::kMF_StopTranslation))) {
    CVector3f displacement = mMovementHandler.GetScaledTranslation();
    NotifyAnimationDisplacement(mgr, displacement);
  }
}

void CAnimationControllerGOC::NotifyAnimationRotation(CStateManager& mgr, CQuaternion& rotation) {
  for (const CSortedFunctor< TRotationCallback >& callback : mRotationCallbacks) {
    callback.GetFunctor()(mgr, rotation);
  }
}

void CAnimationControllerGOC::NotifyAnimationDisplacement(CStateManager& mgr, CVector3f& displacement) {
  for (const CSortedFunctor< TDisplacementCallback >& callback : mDisplacementCallbacks) {
    callback.GetFunctor()(mgr, displacement);
  }
}

void CAnimationControllerGOC::NotifyShouldRenderChanged(CStateManager& mgr, EShouldRenderFlags render) {
  QueueScriptMsgs(render == kSRF_Yes ? skRenderingStarted : skRenderingStopped, mgr);
}

void CAnimationControllerGOC::SetAnimationRemapper(const TAnimationRemapper& remapper) {
  mAnimationRemapper = remapper;
  if (mProxy.get() != nullptr) {
    mProxy->GetController().SetParameterDataRemapFunctor(mAnimationRemapper);
  }
}

void CAnimationControllerGOC::RouteAnimationUserEvent(CStateManager& mgr, const CAnimUserNotify& notify) {
  mUserEventRouter.RouteEvent(mgr, notify);
}

void CAnimationControllerGOC::HandleEnableVisibilityState(CStateManager&, const CAnimUserNotify& notify) {
  mRenderMethod->SetScriptedAnimState(notify.GetType() - 0x4ec0, true);
}

void CAnimationControllerGOC::HandleDisableVisibilityState(CStateManager&, const CAnimUserNotify& notify) {
  mRenderMethod->SetScriptedAnimState(notify.GetType() - 0x4eca, false);
}

void CAnimationControllerGOC::HandleUseAltParameterDatabase(CStateManager&, const CAnimUserNotify& notify) {
  const rstl::string& name = mRenderMethod->GetScriptedParamDatabaseName(notify.GetType() - 0x4ed4);
  if (!name.empty()) {
    mRenderMethod->UseAlternateParameterDatabase(CStringHashedCase(name));
  }
}

void CAnimationControllerGOC::HandleRestoreDefaultSkin(CStateManager&, const CAnimUserNotify&) {
  RestoreDefaultSkin();
}

void CAnimationControllerGOC::HandleChangeSkin(CStateManager&, const CAnimUserNotify& notify) {
  switch (notify.GetValue()) {
  case 0:
  case 1:
    UseAlternateSkin(notify.GetNameCRC());
    break;
  case 2:
    RestoreDefaultSkin();
    break;
  }
}

void CAnimationControllerGOC::HandleSelectSubCharacter(CStateManager&, const CAnimUserNotify& notify) {
  const uint name = notify.GetNameCRC();
  if (CChar* character = mRenderMethod->Character()) {
    character->SelectSubCharacterByCRC32(name);
  }
}

void CAnimationControllerGOC::HandleIgnoreTimeDilation(CStateManager&, const CAnimUserNotify& notify) {
  switch (notify.GetValue()) {
  case 1: // begins
    mIgnoreTimeDilation = true;
    mTimeSinceIgnoringDilation = -1.f;
    break;
  case 2: // ends
    mIgnoreTimeDilation = false;
    mTimeSinceIgnoringDilation = 0.f;
    break;
  }
  mRenderMethod->SetAffectedByTimeDilation(mIgnoreTimeDilation);
}

static inline NScriptMsg::EScriptEvent event_of(uint type) {
  switch (type) {
  case 0:
    return skScriptEvent0;
  case 1:
    return skScriptEvent1;
  case 2:
    return skScriptEvent2;
  default:
    return skNoEvent;
  }
}

void CAnimationControllerGOC::HandleScriptEvent(CStateManager& mgr, const CAnimScriptNotify& notify) {
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  const SConnectionRange connections =
      GetConnectionRange(event_of(notify.GetType()), ETypedefInterfaceType(0xa62a133d));
  for (SConnectionRange::const_iterator it = connections.begin(); it != connections.end(); ++it) {
    if (notify.GetValue() == static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId()) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

COMPONENT_CONSTRUCT(CAnimationControllerGOC)
COMPONENT_SIZE(CAnimationControllerGOC)
