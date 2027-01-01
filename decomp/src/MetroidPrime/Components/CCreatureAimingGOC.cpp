#include "MetroidPrime/Components/CCreatureAimingGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CAnimTypes.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NCover.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonAimTargetingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureAiming.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "libm.h"
#include "rstl/optional_object.hpp"

static const NScriptMsg::EScriptEvent skSE_StartedAiming = {0x47191358};
static const NScriptMsg::EScriptEvent skSE_StoppedAiming = {0x1477b863};
static const NScriptMsg::EScriptLink skSL_AimTransform = {0x58d712a4};
static const CVector3f skDefaultAimDirection(0.f, 0.f, 1.f);
static const rstl::string skHoldAimGrid(rstl::string_l("UserState.HoldAimGrid"));

template < typename T >
static inline rstl::rc_ptr< T > Shared(rstl::auto_ptr< T > made) {
  return rstl::rc_ptr< T >(made.owns() ? made.release() : nullptr);
}

inline CChar* CCreatureAimingGOC::FindCharacter(const CStateManager& mgr) const {
  const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr);
  return animation != nullptr ? &const_cast< CAnimationControllerGOC* >(animation)->GetAnimationController().GetChar()
                              : nullptr;
}

inline void CCreatureAimingGOC::ResetAim() {
  mState = kAS_None;
  mYaw = 0.f;
  mPitch = 0.f;
  mTimeAimingAtTarget = 0.f;
  mTimeNotAimingAtTarget = 0.f;
  mAimDirection = CVector3f(0.f, 0.f, 1.f);
  mGetAimPositionOverride = TGetAimPositionOverrideCallback();
  mBeforeThinkSlot.SetActive(false);
}

inline void CCreatureAimingGOC::UpdateAimAngles() {
  mYaw = float(atan2(-mAimDirection.GetX(), mAimDirection.GetZ()));
  mPitch = float(asin(mAimDirection.GetY()));
}

COMPONENT_CASTS_SOURCE(CCreatureAimingGOC, 0x87cf06df)

COMPONENT_TYPE_SOURCE(CCreatureAimingGOC, 0x87cf06df)

void CCreatureAimingGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xf319510c:
    OnAction_SetAimTargeting(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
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
  }
}

void CCreatureAimingGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
}

void CCreatureAimingGOC::OnAction_SetAimTargeting(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    ChangeAimTargeting(payload.mValue);
  }
}

CCreatureAimingGOC::CCreatureAimingGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mBeforeThinkSlot(this, &CCreatureAimingGOC::BeforeThink)
, mAnimationControllerId(kInvalidUniqueId)
, mCreatureTargetingId(kInvalidUniqueId)
, mLinkedObjectId(kInvalidUniqueId)
, mAimAnimation(-1)
, mYawVariable(-1)
, mPitchVariable(-1)
, mHoldAimGridState(-1)
, mAimNode(-1)
, mReferenceNode(-1)
, mState(kAS_None)
, mAimDirection(0.f, 0.f, 1.f)
, mYaw(0.f)
, mPitch(0.f)
, mTimeAimingAtTarget(0.f)
, mTimeNotAimingAtTarget(0.f)
, mCurrentAimTargeting(-1)
, mGetAimPositionOverride()
, mGetAimSpeedOverride()
, mGetAimLeadTimeOverride()
, mAimLeading(true) {
  const SLdrCreatureAiming& properties = Properties< SLdrCreatureAiming >();
  mAimTargeting.reserve(properties.x90_.size());
  for (const rstl::rc_ptr< SLdrIAimTargeting > targeting : Properties< SLdrCreatureAiming >().x90_) {
    mAimTargeting.push_back(Shared(IAimTargeting::BuildFromScriptData(targeting)));
  }
  if (0 < mAimTargeting.size()) {
    mCurrentAimTargeting = 0;
  }
}

void CCreatureAimingGOC::BeforeThink(CStateManager& mgr, float dt) {
  CChar* const character = FindCharacter(mgr);
  if (character == nullptr || !character->GetPose().GetStateBit(mHoldAimGridState)) {
    UpdateAimDirection(mgr, dt);
    UpdateLinkedAimTransform(mgr);
    UpdateAimGrid(mgr);
    if (mState == kAS_Stopping && IsAimingInDefaultDirection()) {
      StopAimAnimation(mgr);
      mState = kAS_None;
      mBeforeThinkSlot.SetActive(false);
    }
  }
  if (mState == kAS_Aiming) {
    const CVector3f desired = CalculateDesiredAimDirectionLocal(mgr);
    if (CVector3f::GetAngleDiff(mAimDirection, desired) < 2.5f * (3.1415927f / 180.f)) {
      mTimeAimingAtTarget += dt;
      mTimeNotAimingAtTarget = 0.f;
    } else {
      mTimeNotAimingAtTarget += dt;
      if (0.25f < mTimeNotAimingAtTarget) {
        mTimeAimingAtTarget = 0.f;
      }
    }
  }
}

CCreatureAimingGOC::~CCreatureAimingGOC() {}

void CCreatureAimingGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  CacheOptionalComponents();
  mLinkedObjectId = FindLinkedObject(mgr.GetObjectManager(), skSL_AimTransform);
  if (CChar* const character = FindCharacter(mgr)) {
    if (!Properties< SLdrCreatureAiming >().x30_.empty()) {
      const rstl::optional_object< int > animation = character->GetInfo()->GetAnimIdByNameHash(
          string_hashed_case_l(Properties< SLdrCreatureAiming >().x30_.data()).GetHash());
      if (animation.valid()) {
        mAimAnimation = *animation;
      }
    }
    mYawVariable = character->GetNodeIdByName(string_hashed_case_l(Properties< SLdrCreatureAiming >().x48_.data()),
                                              NAnim::kAS_Any);
    mPitchVariable = character->GetNodeIdByName(string_hashed_case_l(Properties< SLdrCreatureAiming >().x60_.data()),
                                                NAnim::kAS_Any);
    mHoldAimGridState = character->GetNodeId(skHoldAimGrid, NAnim::kAS_Any);
    if (!Properties< SLdrCreatureAiming >().x78_.empty()) {
      mAimNode = character->GetNodeId(Properties< SLdrCreatureAiming >().x78_, NAnim::kAS_Any);
    }
    if (!Properties< SLdrCreatureAiming >().x8_.empty()) {
      mReferenceNode = character->GetNodeId(Properties< SLdrCreatureAiming >().x8_, NAnim::kAS_Any);
    }
  }
  ConnectFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
}

bool CCreatureAimingGOC::CacheRequiredComponents() {
  mCreatureTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  return mCreatureTargetingId != kInvalidUniqueId;
}

void CCreatureAimingGOC::CacheOptionalComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
}

const CAnimationControllerGOC* CCreatureAimingGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

void CCreatureAimingGOC::ConnectFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureAimingGOC::ConnectFSM}, CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureAimingGOC::Reset});
  }
}

void CCreatureAimingGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  if (const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr)) {
    CAnimationUserEventRouter& router = const_cast< CAnimationControllerGOC* >(animation)->UserEventRouter();
    router.AddHandler(0x4e51, {this, &CCreatureAimingGOC::HandleUpdateAimGrid});
    router.AddHandler(0x4e50, {this, &CCreatureAimingGOC::HandleSnapAimGrid});
    router.AddHandler(0x4e4f, {this, &CCreatureAimingGOC::HandleDisableAimLeading});
  }
}

void CCreatureAimingGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  UpdateBeforeThinkHandle();
}

void CCreatureAimingGOC::UpdateBeforeThinkHandle() {
  mBeforeThinkSlot.SetActive(IsReallyActive() && IsAiming());
}

void CCreatureAimingGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateBeforeThinkHandle();
}

NGeneration::EResetResult CCreatureAimingGOC::ResetForGeneration(CStateManager& mgr,
                                                                 const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return NGeneration::EResetResult(0);
  }
  CacheOptionalComponents();
  mLinkedObjectId = FindLinkedObject(mgr.GetObjectManager(), skSL_AimTransform);
  ResetAim();
  return NGeneration::EResetResult(0);
}

void CCreatureAimingGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ResetAim();
}

void CCreatureAimingGOC::ChangeAimTargeting(const CDataEnumValue& name) {
  for (rstl::vector< rstl::rc_ptr< IAimTargeting > >::iterator it = mAimTargeting.begin(); it != mAimTargeting.end();
       ++it) {
    if ((*it)->GetCommonData().x0_ == name) {
      mCurrentAimTargeting = int(it - mAimTargeting.begin());
      break;
    }
  }
}

CTransform4f CCreatureAimingGOC::GetCurrentAimTransformWR(const CStateManager& mgr) const {
  if (!IsAiming()) {
    return EntityGOC()->Placement().mTransform;
  }
  if (mAimNode != -1) {
    if (const CChar* const character = FindCharacter(mgr)) {
      return character->GetTransform(mAimNode).AsOrthonormalized();
    }
  }
  const CTransform4f reference = GetAimReferenceTransformWR(mgr);
  const CVector3f position = reference.GetTranslation();
  return CTransform4f::LookAt(position, reference.Rotate(mAimDirection) + reference.GetTranslation(),
                              CVector3f::skUpVector, 1.9073486e-06f);
}

bool CCreatureAimingGOC::IsAiming() const {
  return mState != 0;
}

CTransform4f CCreatureAimingGOC::GetAimReferenceTransformWR(const CStateManager& mgr) const {
  if (mReferenceNode != -1) {
    if (const CChar* const character = FindCharacter(mgr)) {
      CTransform4f xf = character->GetTransform(mReferenceNode).AsOrthonormalized();
      xf.SetTranslation(xf * Properties< SLdrCreatureAiming >().x20_);
      return xf;
    }
  }
  const rstl::optional_object< CTransform4f > cover = NCover::GetFiringFromCoverTransformForEntity(mgr, *EntityGOC());
  if (cover.valid()) {
    return *cover;
  }
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  xf.SetTranslation(EntityGOC()->Placement().mTransform * Properties< SLdrCreatureAiming >().x20_);
  return xf;
}

CTransform4f CCreatureAimingGOC::GetDesiredAimTransformWR(const CStateManager& mgr) const {
  if (!IsAiming()) {
    return EntityGOC()->Placement().mTransform;
  }
  const CTransform4f reference = GetAimReferenceTransformWR(mgr);
  const CVector3f position = reference.GetTranslation();
  const CVector3f direction = CalculateDesiredAimDirectionLocal(mgr);
  return CTransform4f::LookAt(position, reference.Rotate(direction) + reference.GetTranslation(), CVector3f::skUpVector,
                              1.9073486e-06f);
}

CVector3f CCreatureAimingGOC::CalculateDesiredAimDirectionLocal(const CStateManager& mgr) const {
  CVector3f direction = CVector3f::skForwardVector;
  if (mState == kAS_Aiming) {
    if (const CEntityGOC* const target = GetCreatureTargetingGOC(mgr)->GetTargetEntityGOC(mgr)) {
      const CVector3f position = GetAimTargetPosition(mgr, *target);
      const CVector3f local = GetAimReferenceTransformWR(mgr).GetInverse() * position;
      if (local.IsNormalizable()) {
        direction = local.AsNormalized();
      }
    }
  }
  return direction;
}

bool CCreatureAimingGOC::IsAimingAtTarget() const {
  return 0.f < mTimeAimingAtTarget && close_enough(mTimeNotAimingAtTarget, 0.f);
}

bool CCreatureAimingGOC::IsAimingAtTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsAimingAtTarget();
}

float CCreatureAimingGOC::GetTimeAimingAtTarget() const {
  return close_enough(mTimeNotAimingAtTarget, 0.f) ? mTimeAimingAtTarget : 0.f;
}

void CCreatureAimingGOC::ConnectGetAimPositionOverrideFunctor(
    const TFunctorR< const CVector3f, const CStateManager& >& callback) {
  mGetAimPositionOverride = callback;
}

void CCreatureAimingGOC::DisconnectGetAimPositionOverrideFunctor() {
  mGetAimPositionOverride = TGetAimPositionOverrideCallback();
}

void CCreatureAimingGOC::ConnectGetAimSpeedOverrideFunctor(
    const TFunctorR< const CRelAngle, const CStateManager& >& callback) {
  mGetAimSpeedOverride = callback;
}

void CCreatureAimingGOC::DisconnectGetAimSpeedOverrideFunctor() {
  mGetAimSpeedOverride = TGetAimSpeedOverrideCallback();
}

void CCreatureAimingGOC::ConnectGetAimLeadTimeOverrideFunctor(
    const TFunctorR< const float, const CStateManager& >& callback) {
  mGetAimLeadTimeOverride = callback;
}

void CCreatureAimingGOC::DisconnectGetAimLeadTimeOverrideFunctor() {
  mGetAimLeadTimeOverride = TGetAimLeadTimeOverrideCallback();
}

const CCreatureTargetingGOC* CCreatureAimingGOC::GetCreatureTargetingGOC(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureTargetingId));
}

void CCreatureAimingGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsAimingAtTarget"), {this, &CCreatureAimingGOC::IsAimingAtTarget}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("StartAiming"), {this, &CCreatureAimingGOC::StartAiming}},
      {FSM_NAME("StopAiming"), {this, &CCreatureAimingGOC::StopAiming}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureAimingGOC::StartAiming(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  StartAiming(mgr);
}

void CCreatureAimingGOC::StartAiming(CStateManager& mgr) {
  if (mState != kAS_Aiming) {
    if (mState == kAS_None) {
      StartAimAnimation(mgr);
    }
    mState = kAS_Aiming;
    UpdateBeforeThinkHandle();
    QueueScriptMsgs(skSE_StartedAiming, mgr);
  }
}

void CCreatureAimingGOC::StopAiming(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  StopAiming(mgr);
}

void CCreatureAimingGOC::StopAiming(CStateManager& mgr) {
  if (mState == kAS_Aiming) {
    if (IsAimingInDefaultDirection()) {
      StopAimAnimation(mgr);
      mState = kAS_None;
      mBeforeThinkSlot.SetActive(false);
    } else {
      mState = kAS_Stopping;
    }
    mTimeAimingAtTarget = 0.f;
    QueueScriptMsgs(skSE_StoppedAiming, mgr);
  }
}

void CCreatureAimingGOC::HandleUpdateAimGrid(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetValue() == 1) {
    StartAiming(mgr);
  } else {
    StopAiming(mgr);
  }
}

void CCreatureAimingGOC::HandleSnapAimGrid(CStateManager& mgr, const CAnimUserNotify& notify) {
  const CVector3f desired = CalculateDesiredAimDirectionLocal(mgr);
  if (!close_enough(mAimDirection, desired, 0.0001f)) {
    mAimDirection = desired;
    UpdateAimAngles();
    UpdateAimGrid(mgr);
  }
}

void CCreatureAimingGOC::HandleDisableAimLeading(CStateManager& mgr, const CAnimUserNotify& notify) {
  mAimLeading = notify.GetValue() != 1;
}

bool CCreatureAimingGOC::IsAimingInDefaultDirection() const {
  return close_enough(mAimDirection, skDefaultAimDirection, 0.0001f);
}

const CRelAngle CCreatureAimingGOC::GetAimSpeed(const CStateManager& mgr) const {
  if (mGetAimSpeedOverride) {
    return mGetAimSpeedOverride(mgr);
  }
  return CRelAngle::FromDegrees(Properties< SLdrCreatureAiming >().xb8_);
}

const float CCreatureAimingGOC::GetAimLeadTime(const CStateManager& mgr) const {
  if (mGetAimLeadTimeOverride) {
    return mGetAimLeadTimeOverride(mgr);
  }
  return Properties< SLdrCreatureAiming >().mAimLeadTime;
}

rstl::rc_ptr< IAimTargeting > CCreatureAimingGOC::GetCurrentAimTargeting() const {
  if (mCurrentAimTargeting < 0) {
    return rstl::rc_ptr< IAimTargeting >();
  }
  return mAimTargeting[mCurrentAimTargeting];
}

void CCreatureAimingGOC::StartAimAnimation(CStateManager& mgr) {
  if (mAimAnimation != -1) {
    if (CChar* const character = FindCharacter(mgr)) {
      character->PlayAnim(CAnimPlaybackParms(mAimAnimation, true));
    }
  }
}

void CCreatureAimingGOC::StopAimAnimation(CStateManager& mgr) {
  if (mAimAnimation != -1) {
    if (CChar* const character = FindCharacter(mgr)) {
      character->StopAnim(CAnimStopParms(mAimAnimation, true, false));
    }
  }
}

CVector3f CCreatureAimingGOC::GetAimTargetPosition(const CStateManager& mgr, const CEntityGOC& target) const {
  if (mGetAimPositionOverride) {
    return mGetAimPositionOverride(mgr);
  }
  const rstl::optional_object< CTransform4f > cover = NCover::GetFiringFromCoverTransformForEntity(mgr, target);
  if (cover.valid()) {
    return cover->GetTranslation();
  }
  const float leadTime = mAimLeading ? GetAimLeadTime(mgr) : 0.f;
  const rstl::rc_ptr< IAimTargeting > targeting = GetCurrentAimTargeting();
  if (targeting) {
    return targeting->CalculateAimTargetData(mgr, *EntityGOC(), target, -1, leadTime).mPosition;
  }
  return NEntityUtils::CalculateAimTargetPosition(mgr, target, -1, leadTime);
}

void CCreatureAimingGOC::UpdateAimDirection(CStateManager& mgr, float dt) {
  const CVector3f desired = CalculateDesiredAimDirectionLocal(mgr);
  if (close_enough(mAimDirection, desired, 0.0001f)) {
    return;
  }
  const float speed = GetAimSpeed(mgr).AsRadians();
  if (!(Properties< SLdrCreatureAiming >().xbc_ >= 180.f && Properties< SLdrCreatureAiming >().xc0_ >= 180.f)) {
    const float yaw = float(atan2(-desired.GetX(), desired.GetZ())) - mYaw;
    const float pitch = float(asin(desired.GetY())) - mPitch;
    const SLdrCreatureAiming& properties = Properties< SLdrCreatureAiming >();
    float yawSign = yaw >= 0.f ? 1.f : -1.f;
    float pitchSign = pitch >= 0.f ? 1.f : -1.f;
    // The other way around is shorter, unless a limit is in the way.
    if (properties.xbc_ >= 180.f) {
      yawSign = __builtin_fabsf(yaw * 57.295776f) > 180.f ? -yawSign : yawSign;
    }
    if (properties.xc0_ >= 180.f) {
      pitchSign = __builtin_fabsf(pitch * 57.295776f) > 180.f ? -pitchSign : pitchSign;
    }
    const float step = speed * dt;
    mYaw += CMath::FastMin(step, __builtin_fabsf(yaw)) * yawSign;
    mPitch += CMath::FastMin(step, __builtin_fabsf(pitch)) * pitchSign;
    mYaw = CMath::Clamp(properties.xbc_ * -0.017453292f, mYaw, properties.xbc_ * 0.017453292f);
    mPitch = CMath::Clamp(properties.xc0_ * -0.017453292f, mPitch, properties.xc0_ * 0.017453292f);
    mAimDirection = CVector3f(-CMath::FastSinR(mYaw), CMath::FastSinR(mPitch), CMath::FastCosR(mYaw));
  } else {
    mAimDirection =
        CQuaternion::SafeShortestRotationArcClamped(mAimDirection, desired, CRelAngle::FromRadians(speed * dt))
            .BuildTransform() *
        mAimDirection;
    mAimDirection.NormalizeOrZero();
    UpdateAimAngles();
  }
}

void CCreatureAimingGOC::UpdateLinkedAimTransform(CStateManager& mgr) {
  CGameObjectComponent* const linked = mgr.ObjectManager().ComponentById(mLinkedObjectId);
  if (linked != nullptr && linked->EntityGOC() != nullptr) {
    linked->EntityGOC()->SetTransform(GetCurrentAimTransformWR(mgr));
  }
}

void CCreatureAimingGOC::UpdateAimGrid(CStateManager& mgr) {
  if (CChar* const character = FindCharacter(mgr)) {
    if (mYawVariable != -1) {
      character->SetReal32Value(mYawVariable, mYaw * 57.295776f);
    }
    if (mPitchVariable != -1) {
      character->SetReal32Value(mPitchVariable, mPitch * 57.295776f);
    }
  }
}

COMPONENT_CONSTRUCT(CCreatureAimingGOC)
COMPONENT_SIZE(CCreatureAimingGOC)
