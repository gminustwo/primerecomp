#include "MetroidPrime/Components/CSplineMotionGOC.hpp"

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CGameSplineTimeData.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/CActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CObjectFollowGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CPickupGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NGameSpline.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionReachedTimeEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSetTimeWithOffsetPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSplineMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSplineRebuildActionPayload.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodBase.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector_grow.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0x43464c8};
static const NScriptMsg::EScriptEvent skSE_ReachedStart = {0x36fe6a25};
static const NScriptMsg::EScriptEvent skSE_ReachedTime = {0x596be6ab};
static const NScriptMsg::EScriptEvent skSE_Started = {0x16b0ebf3};
static const NScriptMsg::EScriptEvent skSE_Stopped = {0xb67a74a2};
static const NScriptMsg::EScriptEvent skSE_Direction[] = {{0xcb61bc41}, {0xcf170e3d}}; // forward and backward
static const NScriptMsg::EScriptEvent skSE_DirectionChanged = {0xa5e1e779};
static const NScriptMsg::EScriptEvent skSE_FinalPositionReached = {0xa830fda2};
static const NScriptMsg::EScriptEvent skSE_FinalOrientationReached = {0xf1a3434f};
static const NScriptMsg::EScriptAction skSA_Start = {0x40c2a001};
static const NScriptMsg::EScriptAction skSA_Stop = {0x562fa036};
static const NScriptMsg::EScriptAction skSA_StartAndGotoTime = {0xc4c3fd27};
static const NScriptMsg::EScriptAction skSA_ResetToInitialTimeAndStart = {0x47321e8b};
static const NScriptMsg::EScriptAction skSA_ResetToInitialTimeAndStop = {0x58d427e6};
static const NScriptMsg::EScriptAction skSA_SetDirectionForwards = {0x318cde1e};
static const NScriptMsg::EScriptAction skSA_SetDirectionBackwards = {0xfa0fcf6};
static const NScriptMsg::EScriptLink skSL_PathControl = {0xa71c5a38};
static const NScriptMsg::EScriptLink skSL_Targets[] = {{0xbda570da}, {0xbb19c89b}};
static const NScriptMsg::EScriptLink skSL_Moved = {0x68517f6e};
static const NScriptMsg::EScriptLink skSL_RotationPivot = {0x1633f5bf};
static const NScriptMsg::EScriptLink skSL_SplineOrientation = {0x6381a7a2};
static const NScriptMsg::EScriptLink skSL_ConstrainingVolume = {0x9fdd0768};
static const NScriptMsg::EScriptLink skSL_UpdateAfter = {0x92e2a287};
static const EComponentInterfaceType skPathControl = EComponentInterfaceType(-0xfdbf2dd);
static const EComponentInterfaceType skObjectFollow = EComponentInterfaceType(0x10ea9ec8);
static const EComponentInterfaceType skActorCollision = EComponentInterfaceType(0xfbbdacd);
static const EComponentInterfaceType skPickup = EComponentInterfaceType(0x481ea5af);
static const EComponentInterfaceType skRender = EComponentInterfaceType(0xdf31ec16);
static const ETypedefInterfaceType skTimeCriteria = ETypedefInterfaceType(0xe8fc4979);

static const float skTimeTolerance = 0.00001f;

// Whom a connection's time is for: the values of ELdrScriptedMotionReachedTimeDirection, whose names are guesses.
enum EReachedTimeDirection { kRTD_Any, kRTD_Forward, kRTD_Backward, kRTD_Warped };

static inline CEntityGOC* EntityOf(CStateManagerObject& objects, TUniqueId id) {
  CGameObjectComponent* const component = objects.ComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

// The transform that its model has on top of the object's; null when there can't be one.
static inline rstl::optional_object< CTransform4f >* RenderTransformOf(const CEntityGOC& entity,
                                                                      CStateManagerObject& objects) {
  CRenderGOC* const render =
      static_cast< CRenderGOC* >(objects.ComponentById(entity.GetFirstComponentByInterfaceType(objects, skRender)));
  if (render != nullptr && render->RenderMethod() != nullptr) {
    if (IRenderMethod::SExternallyDrivenAnimationData* const data =
            render->RenderMethod()->ExternallyDrivenAnimationData()) {
      return &data->mTransform;
    }
  }
  return nullptr;
}

static inline const CTransform4f& TransformOrIdentity(const rstl::optional_object< CTransform4f >* xf) {
  return xf != nullptr && xf->valid() ? **xf : CTransform4f::skIdentity;
}

static inline void SetColumn(CTransform4f& xf, int column, const CVector3f& v) {
  xf.Set(0, column, v.GetX());
  xf.Set(1, column, v.GetY());
  xf.Set(2, column, v.GetZ());
}

static inline bool operator==(const SConnectionTarget& a, const SConnectionTarget& b) {
  if (a.mUniqueId == kInvalidUniqueId && b.mUniqueId == a.mUniqueId) {
    return a.mEditorId == b.mEditorId;
  }
  return b.mUniqueId == a.mUniqueId;
}

static inline bool operator==(const SScriptLink& a, const SScriptLink& b) {
  return a.mLink == b.mLink && a.mTarget == b.mTarget;
}

COMPONENT_CASTS_SOURCE(CSplineMotionGOC, 0x2c4f2d31)

void CSplineMotionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xfa0fcf6:
    OnAction_SetDirectionBackwards(mgr, msg);
    break;
  case 0x2f831c10:
    OnAction_ResetToZeroTime(mgr, msg);
    break;
  case 0x318cde1e:
    OnAction_SetDirectionForwards(mgr, msg);
    break;
  case 0x3396c0db:
    OnAction_ResetToInitialTime(mgr, msg);
    break;
  case 0x40c2a001:
    OnAction_Start(mgr, msg);
    break;
  case 0x40c30602:
    OnAction_StopAndSetTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x47321e8b:
    OnAction_ResetToInitialTimeAndStart(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x562fa036:
    OnAction_Stop(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x58d427e6:
    OnAction_ResetToInitialTimeAndStop(mgr, msg);
    break;
  case 0x5f1eebab:
    OnAction_RestartFromCurrent(mgr, msg);
    break;
  case 0x74edf869:
    OnAction_Rebuild(mgr, msg, PayloadOf< SLdrSplineRebuildActionPayload >(msg));
    break;
  case 0x770837be:
    OnAction_SetTimeWithOffset(mgr, msg, PayloadOf< SLdrSetTimeWithOffsetPayload >(msg));
    break;
  case 0xb61a71a3:
    OnAction_ResetToInitialRotation(mgr, msg);
    break;
  case 0xb773531a:
    OnAction_ReverseDirections(mgr, msg);
    break;
  case 0xbda67e0f:
    OnAction_ResetToInitialPosition(mgr, msg);
    break;
  case 0xbe5307e2:
    OnAction_SetDirectionBackwardsAndStart(mgr, msg);
    break;
  case 0xc4c3fd27:
    OnAction_StartAndGotoTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xcb5aaaf0:
    OnAction_SetSplineOrientation(mgr, msg);
    break;
  case 0xe8ad1b6d:
    OnAction_RefireFinalOrientationReachedIfPossible(mgr, msg);
    break;
  case 0xf75f889d:
    OnAction_ReverseDirectionsAndStart(mgr, msg);
    break;
  case 0xf7f521cb:
    OnAction_ResetToInitialScale(mgr, msg);
    break;
  case 0xf89058b5:
    OnAction_ResetToInitialTransform(mgr, msg);
    break;
  case 0xfa78a041:
    OnAction_SetDirectionForwardsAndStart(mgr, msg);
    break;
  case 0xfcc350ea:
    OnAction_NextWaypoint(mgr, msg);
    break;
  }
}

void CSplineMotionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mObjectFollowAfterUpdateSlot.Disconnect();
  mAfterThinkSlot.Disconnect();
  mSplineTransformUpdatedSlot.reset();
  mRebuildPathSlot.reset();
  mEntityCallbacks.clear();
}

void CSplineMotionGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Start(mgr);
  }
}

void CSplineMotionGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Stop(mgr);
  }
}

void CSplineMotionGOC::OnAction_Rebuild(CStateManager& mgr, const CScriptMsg& msg,
                                        const SLdrSplineRebuildActionPayload& payload) {
  if (IsReallyActive()) {
    RebuildTransformObjects(mgr, NSplineMotionGOC::ERebuildOption(int(payload.mSplineRebuildOption)));
    UpdateConstrainingVolumes(mgr);
  }
}

void CSplineMotionGOC::OnAction_StartAndGotoTime(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrRealActionPayload& payload) {
  const float time = payload.mValue;
  if (time < 0.f || time > mDuration || !IsReallyActive()) {
    return;
  }
  mGotoTime = time;
  mMovingForward = mTime <= time;
  Start(mgr);
}

void CSplineMotionGOC::OnAction_StopAndSetTime(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrRealActionPayload& payload) {
  if (payload.mValue < 0.f || payload.mValue > mDuration || !IsReallyActive()) {
    return;
  }
  Stop(mgr);
  SetTimeInternal(mgr, payload.mValue, kSTWTNT_Yes);
  mForceTransformUpdate = true;
  UpdateTransform(mgr, 0.f);
}

void CSplineMotionGOC::OnAction_SetTimeWithOffset(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrSetTimeWithOffsetPayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  SetTimeInternal(mgr, NSplineMotionUtils::ComputeTimeWithOffset(payload, GetInitialTime(), mTime, mDuration),
                  kSTWTNT_Yes);
  mForceTransformUpdate = true;
  UpdateTransform(mgr, 0.f);
}

void CSplineMotionGOC::OnAction_NextWaypoint(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPositionControl.get() == nullptr) {
    return;
  }
  CGameSplineTimeData* const times = mPositionControl->GameSplineTimeData();
  if (times == nullptr) {
    return;
  }
  TUniqueId waypoint = kInvalidUniqueId;
  const float time = times->FindNextWaypointTime(mTime, waypoint, mMovingForward);
  if (waypoint != kInvalidUniqueId && !close_enough(time, mTime, skTimeTolerance)) {
    mGotoTime = -1.f;
    SetTimeInternal(mgr, time, kSTWTNT_Yes);
    times->ResetAtWaypoint(mgr, time, waypoint);
    mForceTransformUpdate = true;
    UpdateTransform(mgr, 0.f);
  }
}

void CSplineMotionGOC::OnAction_ResetToInitialTime(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr, kRTO_InitialTime, NSplineMotionGOC::kRO_KeepInitial);
  }
}

void CSplineMotionGOC::OnAction_ResetToInitialTimeAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr, kRTO_InitialTime, NSplineMotionGOC::kRO_KeepInitial);
    Start(mgr);
  }
}

void CSplineMotionGOC::OnAction_ResetToInitialTimeAndStop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Stop(mgr);
    Reset(mgr, kRTO_InitialTime, NSplineMotionGOC::kRO_KeepInitial);
  }
}

void CSplineMotionGOC::OnAction_ResetToZeroTime(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr, kRTO_ZeroTime, NSplineMotionGOC::kRO_KeepInitial);
  }
}

void CSplineMotionGOC::OnAction_RestartFromCurrent(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr, kRTO_InitialTime, NSplineMotionGOC::kRO_FromCurrent);
    Start(mgr);
  }
}

void CSplineMotionGOC::OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetIsMovingForward(mgr, true);
  }
}

void CSplineMotionGOC::OnAction_SetDirectionForwardsAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetIsMovingForward(mgr, true);
    Start(mgr);
  }
}

void CSplineMotionGOC::OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetIsMovingForward(mgr, false);
  }
}

void CSplineMotionGOC::OnAction_SetDirectionBackwardsAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetIsMovingForward(mgr, false);
    Start(mgr);
  }
}

void CSplineMotionGOC::OnAction_ReverseDirections(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetIsMovingForward(mgr, !mMovingForward);
  }
}

void CSplineMotionGOC::OnAction_ReverseDirectionsAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetIsMovingForward(mgr, !mMovingForward);
    Start(mgr);
  }
}

void CSplineMotionGOC::OnAction_ResetToInitialTransform(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  for (const STransformObject& object : mTransformObjects) {
    if (CEntityGOC* const entity = EntityOf(mgr.ObjectManager(), object.mId)) {
      entity->SetTransform(entity->GetAreaTransform());
      entity->SetScale(entity->GetAreaScale());
    }
  }
}

void CSplineMotionGOC::OnAction_ResetToInitialPosition(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  for (const STransformObject& object : mTransformObjects) {
    if (CEntityGOC* const entity = EntityOf(mgr.ObjectManager(), object.mId)) {
      entity->SetTranslation(entity->GetAreaTransform().GetColumn(3));
    }
  }
}

void CSplineMotionGOC::OnAction_ResetToInitialRotation(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  for (const STransformObject& object : mTransformObjects) {
    if (CEntityGOC* const entity = EntityOf(mgr.ObjectManager(), object.mId)) {
      CTransform4f xf = entity->GetAreaTransform();
      xf.SetTranslation(entity->Placement().mTranslation);
      entity->SetTransform(xf);
    }
  }
}

void CSplineMotionGOC::OnAction_ResetToInitialScale(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  for (const STransformObject& object : mTransformObjects) {
    if (CEntityGOC* const entity = EntityOf(mgr.ObjectManager(), object.mId)) {
      entity->SetScale(entity->GetAreaScale());
    }
  }
}

// The spline goes from the given object, or from whoever sent this, to what it moves.
void CSplineMotionGOC::OnAction_SetSplineOrientation(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() || !Properties< SLdrSplineMotion >().x71_) {
    return;
  }
  const CEntityGOC* reference;
  if (int(Properties< SLdrSplineMotion >().mOrientSplineReferenceEntity) == 1) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mSplineOrientationId);
    if (component == nullptr) {
      return;
    }
    reference = component->EntityGOC();
    if (reference == nullptr) {
      return;
    }
  } else {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
    if (component == nullptr) {
      return;
    }
    reference = CEntityGOC::CastToConstPtr(component);
    if (reference == nullptr) {
      reference = component->EntityGOC();
    }
  }
  const CTransform4f& xf = reference->Placement().mTransform;
  const CVector3f right = xf.GetColumn(0);
  const CVector3f up = xf.GetColumn(1);
  const CVector3f origin = xf.GetColumn(3);
  CVector3f center = CVector3f::skZeroVector;
  float count = 0.f;
  for (const STransformObject& object : mTransformObjects) {
    if (const CEntityGOC* const entity = EntityOf(mgr.ObjectManager(), object.mId)) {
      count += 1.f;
      center += entity->Placement().mTransform.GetColumn(3);
    }
  }
  if (count > 0.f) {
    center *= 1.f / count;
  } else if (Properties< SLdrSplineMotion >().x75_) {
    center = EntityGOC()->Placement().mTransform.GetColumn(3);
  }
  if (Properties< SLdrSplineMotion >().x72_) {
    center.SetY(origin.GetY());
  }
  CVector3f z = center - origin;
  if (!z.IsNormalizable()) {
    return;
  }
  z.Normalize();
  CVector3f x = CVector3f::skZeroVector;
  CVector3f y = CVector3f::skZeroVector;
  if (__builtin_fabsf(CVector3f::Dot(CVector3f::skUpVector, z)) < 0.999f) {
    x = CVector3f::Cross(CVector3f::skUpVector, z);
    x.Normalize();
    y = CVector3f::Cross(z, x);
    y.Normalize();
  } else if (__builtin_fabsf(CVector3f::Dot(up, z)) < 0.999f) {
    x = CVector3f::Cross(up, z);
    x.Normalize();
    y = CVector3f::Cross(z, x);
    y.Normalize();
  } else {
    y = CVector3f::Cross(z, right);
    y.Normalize();
    x = CVector3f::Cross(y, z);
    x.Normalize();
  }
  SetColumn(mSplineOrientation, 2, z);
  SetColumn(mSplineOrientation, 1, y);
  SetColumn(mSplineOrientation, 0, x);
  mInverseSplineOrientation = mSplineOrientation.GetInverse();
}

void CSplineMotionGOC::OnAction_RefireFinalOrientationReachedIfPossible(CStateManager& mgr, const CScriptMsg& msg) {
  for (auto it = mTransformObjects.begin(); it != mTransformObjects.end(); ++it) {
    it->mFinalOrientationPending = true;
  }
}

CSplineMotionGOC::CSplineMotionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CSplineMotionGOC::Think)
, mObjectFollowAfterUpdateSlot(*this, &CSplineMotionGOC::ObjectFollowAfterUpdate)
, mAfterThinkSlot(*this, &CSplineMotionGOC::AfterThink)
, mPositionControl(IPositionSplineControl::BuildFromScriptData(
      InterfaceOf< SLdrIPositionSplineControl >(Properties< SLdrSplineMotion >().x8_)))
, mOrientationControl(IOrientationSplineControl::BuildFromScriptData(
      InterfaceOf< SLdrIOrientationSplineControl >(Properties< SLdrSplineMotion >().x18_)))
, mScaleControl(IScaleSplineControl::BuildFromScriptData(
      InterfaceOf< SLdrIScaleSplineControl >(Properties< SLdrSplineMotion >().x28_)))
, mPathControlId(kInvalidUniqueId)
, mSplineOrientationId(kInvalidUniqueId)
, mTime(Properties< SLdrSplineMotion >().x4c_)
, mGotoTime(-1.f)
, mDuration(1.f)
, mPlaybackRate(1.f)
, mInverseDuration(1.f)
, mAlwaysUpdateTransform(false)
, mMoving(Properties< SLdrSplineMotion >().x69_)
, mMovingForward(int(Properties< SLdrSplineMotion >().mSplineAdvancementDirection) == 1)
, mReachedEnd(false)
, mUseExternalTime(false)
, mSendReachedStart(false)
, mSendReachedEnd(false)
, mForceTransformUpdate(false)
, mSplineOrientation(CTransform4f::skIdentity)
, mInverseSplineOrientation(CTransform4f::skIdentity) {}

void CSplineMotionGOC::Think(CStateManager& mgr, float dt) {
  dt = mPlaybackRate * (Properties< SLdrSplineMotion >().x67_ ? dt : mgr.TimeDilation()->GetTimeStep());
  if (!mUseExternalTime && mMoving) {
    dt = UpdateTime(mgr, dt);
  }
  UpdateTransform(mgr, dt);
}

void CSplineMotionGOC::ObjectFollowAfterUpdate(CStateManager& mgr, const float dt,
                                               const NObjectFollow::EMovedObject moved) {
  if (moved == NObjectFollow::kMO_Yes) {
    RebuildTransformObjects(mgr, NSplineMotionGOC::kRO_FromCurrent);
  }
  Think(mgr, dt);
}

void CSplineMotionGOC::AfterThink(CStateManager& mgr, float dt) {
  if (mSendReachedEnd) {
    mSendReachedEnd = false;
    QueueScriptMsgs(skSE_ReachedEnd, mgr);
  }
  if (mSendReachedStart) {
    mSendReachedStart = false;
    QueueScriptMsgs(skSE_ReachedStart, mgr);
  }
  if (!ShouldUpdateTransform() || !IsReallyActive() || mTransformObjects.empty()) {
    mAfterThinkSlot.SetActive(false);
  }
}

CSplineMotionGOC::~CSplineMotionGOC() {}

NScriptMsg::EScriptAction CSplineMotionGOC::GetResetToInitialTimeAndStartAction() {
  return skSA_ResetToInitialTimeAndStart;
}

NScriptMsg::EScriptAction CSplineMotionGOC::GetResetToInitialTimeAndStopAction() {
  return skSA_ResetToInitialTimeAndStop;
}

NScriptMsg::EScriptAction CSplineMotionGOC::GetSetDirectionAction(bool forward) {
  return forward ? skSA_SetDirectionForwards : skSA_SetDirectionBackwards;
}

NScriptMsg::EScriptAction CSplineMotionGOC::GetStartAction() { return skSA_Start; }

NScriptMsg::EScriptAction CSplineMotionGOC::GetStopAction() { return skSA_Stop; }

CSplineMotionGOC::CSplineMotionContext::CSplineMotionContext(const CSplineMotionGOC& motion, float dt)
: mMotion(motion)
, mTime(motion.mTime)
, mDeltaTime(dt) {}

CSplineMotionGOC::CSplineMotionContext::~CSplineMotionContext() {}

void CSplineMotionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityLoaded_SharedWithGenerationReset(mgr);
}

void CSplineMotionGOC::EntityLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  mPathControlId = FindLinkedComponent(mgr.GetObjectManager(), skSL_PathControl, skPathControl);
  mSplineOrientationId = FindLinkedObject(mgr.GetObjectManager(), skSL_SplineOrientation);
}

void CSplineMotionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateHandles(mgr);
  RebuildTransformObjects(mgr, NSplineMotionGOC::kRO_KeepInitial);
  UpdateConstrainingVolumes(mgr);
  const CSplineMotionContext context(*this, 0.f);
  if (mPositionControl.get() != nullptr) {
    mPositionControl->AreaEntitiesLoaded(mgr, context);
    CalculateDuration(mgr, context, NSplineMotionGOC::kCDO_Unknown0);
    if (Properties< SLdrSplineMotion >().x68_) {
      SnapToNearestSplinePosition(mgr);
    }
    if (CGameSplineTimeData* const times = mPositionControl->GameSplineTimeData()) {
      times->Reset(mTime);
    }
  } else {
    CalculateDuration(mgr, context, NSplineMotionGOC::kCDO_Unknown0);
  }
  if (Properties< SLdrSplineMotion >().x76_) {
    mForceTransformUpdate = true;
    UpdateTransform(mgr, 0.f);
  }
}

void CSplineMotionGOC::UpdateHandles(CStateManager& mgr) {
  mEntityCallbacks.clear();
  if (!IsReallyActive()) {
    mSplineTransformUpdatedSlot.reset();
    mRebuildPathSlot.reset();
    return;
  }
  if (CPathControlGOC* const path = PathControl(mgr)) {
    path->ConstructSplineData(mgr);
    mSplineTransformUpdatedSlot = path->ConnectSplineTransformUpdatedNotification(
        TFunctorR< void, CStateManager& >(this, &CSplineMotionGOC::UpdateTransformCallback));
    mRebuildPathSlot = path->ConnectRebuildPathNotification(
        TFunctorR< void, CStateManager& >(this, &CSplineMotionGOC::RebuildPathSplineCallback));
  }
  int count = 0;
  for (const SScriptLink& link : GetLinks()) {
    if (link.mLink != skSL_Moved) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(link.mTarget);
    while (ids.HasNext()) {
      const TUniqueId id = ids.GetNext();
      CreateSpecialCallbacksForEntity(mgr, id);
      ++count;
    }
  }
  if (count == 0 && Properties< SLdrSplineMotion >().x75_) {
    CreateSpecialCallbacksForEntity(mgr, EntityGOC()->GetUniqueId());
  }
}

void CSplineMotionGOC::RebuildTransformObjects(CStateManager& mgr, NSplineMotionGOC::ERebuildOption option) {
  rstl::growable_reserved_vector< TUniqueId, 32 > ids;
  FindLinkedObjects(mgr.GetObjectManager(), skSL_Moved, ids);
  rstl::vector< STransformObject > old;
  if (option == NSplineMotionGOC::kRO_KeepInitial) {
    old = rstl::move(mTransformObjects);
  }
  const bool linked = Properties< SLdrSplineMotion >().x73_ && ids.size() != 0;
  const bool itself =
      Properties< SLdrSplineMotion >().x74_ || (ids.size() == 0 && Properties< SLdrSplineMotion >().x75_);
  mTransformObjects.clear();
  mTransformObjects.reserve((linked ? ids.size() : 0) + (itself ? 1 : 0));
  if (linked) {
    for (const TUniqueId id : ids) {
      if (CEntityGOC* const entity = EntityOf(mgr.ObjectManager(), id)) {
        mTransformObjects.push_back(RebuildTransformObject(*entity, option, old));
      }
    }
  }
  if (itself) {
    mTransformObjects.push_back(RebuildTransformObject(*EntityGOC(), option, old));
  }
  UpdateThinkHandle();
  UpdateAfterThinkHandle();
}

void CSplineMotionGOC::UpdateConstrainingVolumes(const CStateManager& mgr) {
  FindLinkedObjects_if(mgr.GetObjectManager(), skSL_ConstrainingVolume, NEntityUtils::CIsActiveEntityPredicate(),
                       mConstrainingVolumes);
}

float CSplineMotionGOC::GetInitialTime() const {
  return Properties< SLdrSplineMotion >().x65_ ? mDuration * AsReal(Properties< SLdrSplineMotion >().x50_)
                                               : Properties< SLdrSplineMotion >().x4c_;
}

void CSplineMotionGOC::CalculateDuration(CStateManager& mgr, const ISplineMotionContext& context,
                                         NSplineMotionGOC::ECalculateDurationOption option) {
  if (Properties< SLdrSplineMotion >().x64_) {
    mDuration = 0.f;
    if (mPositionControl.get() != nullptr && mPositionControl->HasUserDefinedMaxTime()) {
      mDuration = mPositionControl->CalculateMaxTime(mgr, context);
    }
    if (mScaleControl.get() != nullptr && mScaleControl->HasUserDefinedMaxTime()) {
      mDuration = CMath::FastMax(mDuration, mScaleControl->CalculateMaxTime());
    }
    if (mOrientationControl.get() != nullptr && mOrientationControl->HasUserDefinedMaxTime()) {
      mDuration = CMath::FastMax(mDuration, mOrientationControl->CalculateMaxTime(mgr, context));
    }
  } else {
    mDuration = Properties< SLdrSplineMotion >().x44_;
  }
  mInverseDuration = mDuration > 0.f ? FastReciprocalF(mDuration) : 1.f;
  if (option == NSplineMotionGOC::kCDO_Unknown0 || (option == NSplineMotionGOC::kCDO_Unknown1 && !mMoving)) {
    if (Properties< SLdrSplineMotion >().x65_ && Properties< SLdrSplineMotion >().x66_) {
      mTime = EntityGOC()->GetArea()->Random().RangeF(AsReal(Properties< SLdrSplineMotion >().x54_),
                                                       Properties< SLdrSplineMotion >().x58_) *
              mDuration;
    } else {
      mTime = GetInitialTime();
    }
  }
}

void CSplineMotionGOC::SnapToNearestSplinePosition(CStateManager& mgr) {
  if (const CPathControlGOC* const path = GetPathControl(mgr)) {
    const float length = path->GetSpline().GetLength();
    if (length > 0.f) {
      mTime = NGameSpline::find_length_matching_position(path->GetSpline(), EntityGOC()->Placement().mTranslation,
                                                         length * 0.5f) /
              path->GetSpline().GetLength() * mDuration;
    } else {
      mTime = 0.f;
    }
  }
}

float CSplineMotionGOC::GetTime() const { return mTime; }

void CSplineMotionGOC::UpdateTransform(CStateManager& mgr, float dt) {
  if (ShouldUpdateTransform() || mForceTransformUpdate) {
    mForceTransformUpdate = false;
    UpdatePosition(mgr, dt);
    UpdateRotation(mgr, dt);
    UpdateScale(mgr, dt);
    HandleConstrainToVolume(mgr);
  } else if (ShouldAlwaysUpdateRotation()) {
    UpdateRotation(mgr, dt);
  }
}

float CSplineMotionGOC::UpdateTime(CStateManager& mgr, float dt) {
  return SetTimeInternal(mgr, mTime + (mMovingForward ? dt : -dt), kSTWTNT_No);
}

bool CSplineMotionGOC::ShouldUpdateTransform() const { return mMoving || mUseExternalTime || mAlwaysUpdateTransform; }

void CSplineMotionGOC::UpdateTransformCallback(CStateManager& mgr) {
  mForceTransformUpdate = true;
  UpdateTransform(mgr, 0.f);
}

void CSplineMotionGOC::RebuildPathSplineCallback(CStateManager& mgr) {
  CalculateDuration(mgr, CSplineMotionContext(*this, 0.f),
                    NSplineMotionGOC::ECalculateDurationOption(
                        int(Properties< SLdrSplineMotion >().mCalculateDurationOption)));
  mForceTransformUpdate = true;
  UpdateTransform(mgr, 0.f);
}

void CSplineMotionGOC::UpdatePosition(CStateManager& mgr, float dt) {
  if (mPositionControl.get() == nullptr) {
    return;
  }
  const CSplineMotionContext context(*this, dt);
  mPositionControl->Update(mgr, context);
  CStateManagerObject& objects = mgr.ObjectManager();
  for (auto it = mTransformObjects.begin(); it != mTransformObjects.end(); ++it) {
    CEntityGOC* const entity = EntityOf(objects, it->mId);
    if (entity == nullptr) {
      continue;
    }
    CTransform4f xf = Properties< SLdrSplineMotion >().x78_ ? TransformOrIdentity(RenderTransformOf(*entity, objects))
                                                            : entity->Placement().mTransform;
    if (Properties< SLdrSplineMotion >().x71_) {
      xf = mSplineOrientation;
    }
    CVector3f position;
    UpdatePositionForObj(mgr, context, xf, *it, position);
    if (!Properties< SLdrSplineMotion >().x78_) {
      entity->SetTranslation(position);
    } else if (rstl::optional_object< CTransform4f >* const render = RenderTransformOf(*entity, objects)) {
      if (render->valid()) {
        (*render)->SetTranslation(position);
      } else {
        *render = CTransform4f::Translate(position);
      }
    }
    HandleFinalPositionReachedEvent(mgr, context, *it, it->mInitialTransform, xf, position);
  }
}

void CSplineMotionGOC::UpdateRotation(CStateManager& mgr, float dt) {
  if (mOrientationControl.get() == nullptr || (dt <= 1.1920929e-07f && Properties< SLdrSplineMotion >().x6f_)) {
    return;
  }
  const CSplineMotionContext context(*this, dt);
  mOrientationControl->Update(mgr, context);
  CStateManagerObject& objects = mgr.ObjectManager();
  for (auto it = mTransformObjects.begin(); it != mTransformObjects.end(); ++it) {
    CEntityGOC* const entity = EntityOf(objects, it->mId);
    if (entity == nullptr) {
      continue;
    }
    CTransform4f initial = it->mInitialTransform;
    CTransform4f xf = Properties< SLdrSplineMotion >().x78_
                          ? TransformOrIdentity(RenderTransformOf(*entity, objects)).AsOrthonormalized()
                          : entity->Placement().mTransform;
    if (Properties< SLdrSplineMotion >().x71_) {
      initial = mInverseSplineOrientation * initial;
      xf = mInverseSplineOrientation * xf;
    }
    CTransform4f result = xf;
    CVector3f offset = CVector3f::skZeroVector;
    CAxisAngle rotation = CAxisAngle::ZeroRotation();
    UpdateRotationForObj(mgr, context, initial, xf, *it, rotation, result, offset);
    it->mPostRotationOffset = offset;
    if (Properties< SLdrSplineMotion >().x71_) {
      result = mSplineOrientation * result;
    }
    if (!Properties< SLdrSplineMotion >().x78_) {
      entity->SetTransform(result);
    } else if (rstl::optional_object< CTransform4f >* const render = RenderTransformOf(*entity, objects)) {
      *render = result;
    }
    HandleFinalOrientationReachedEvent(mgr, context, *it, initial, xf, rotation);
  }
}

void CSplineMotionGOC::UpdateScale(CStateManager& mgr, float dt) {
  if (mScaleControl.get() == nullptr) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  for (const STransformObject& object : mTransformObjects) {
    CEntityGOC* const entity = EntityOf(objects, object.mId);
    if (entity == nullptr) {
      continue;
    }
    CVector3f scale;
    if (Properties< SLdrSplineMotion >().x78_) {
      const CTransform4f xf = TransformOrIdentity(RenderTransformOf(*entity, objects));
      scale = xf.ExtractAxisScale();
    } else {
      scale = entity->Placement().mScale;
    }
    if (Properties< SLdrSplineMotion >().x6d_) {
      scale = CVector3f::skOneVector;
    }
    if (!mScaleControl->CalculateScale(mgr, *this, scale)) {
      continue;
    }
    const CVector3f result =
        NSplineMotionUtils::ApplyObjectScale(Properties< SLdrSplineMotion >().x6d_, object.mInitialScale, scale);
    if (!Properties< SLdrSplineMotion >().x78_) {
      entity->SetScale(result);
    } else if (rstl::optional_object< CTransform4f >* const render = RenderTransformOf(*entity, objects)) {
      if (render->valid()) {
        CTransform4f& xf = **render;
        xf.ExtractAndRemoveAxisScale();
        for (int row = 0; row < 3; ++row) {
          xf.Set(row, 0, result.GetX() * xf.Get(row, 0));
          xf.Set(row, 1, result.GetY() * xf.Get(row, 1));
          xf.Set(row, 2, result.GetZ() * xf.Get(row, 2));
        }
      } else {
        *render = CTransform4f::Scale(result);
      }
    }
  }
}

void CSplineMotionGOC::HandleConstrainToVolume(CStateManager& mgr) {
  if (mConstrainingVolumes.size() <= 0) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  for (auto it = mTransformObjects.begin(); it != mTransformObjects.end(); ++it) {
    CEntityGOC* const entity = EntityOf(objects, it->mId);
    if (entity == nullptr) {
      continue;
    }
    if (!Properties< SLdrSplineMotion >().x78_) {
      CTransform4f xf = entity->Placement().mTransform;
      NTouchableUtils::ConstrainTransformToVolumes(objects, *entity, mConstrainingVolumes,
                                                   TPrimitiveShapeList(), xf);
      entity->SetTransform(xf);
    } else {
      rstl::optional_object< CTransform4f >* const render = RenderTransformOf(*entity, objects);
      if (render != nullptr && render->valid()) {
        CTransform4f xf = **render;
        NTouchableUtils::ConstrainTransformToVolumes(objects, *entity, mConstrainingVolumes,
                                                     TPrimitiveShapeList(), xf);
        *render = xf;
      }
    }
  }
}

bool CSplineMotionGOC::ShouldAlwaysUpdateRotation() const {
  return Properties< SLdrSplineMotion >().x6f_ && Properties< SLdrSplineMotion >().x70_;
}

void CSplineMotionGOC::SetTime(CStateManager& mgr, float time, ESetTimeMovingDirection direction,
                               ESetTimeForceTransformUpdate update) {
  const float old = mTime;
  SetTimeInternal(mgr, time, kSTWTNT_Yes);
  switch (direction) {
  case kSTMD_Forward:
    mMovingForward = true;
    break;
  case kSTMD_Backward:
    mMovingForward = false;
    break;
  case kSTMD_FromChange:
    if (!close_enough(old, mTime, skTimeTolerance)) {
      mMovingForward = old < mTime;
    }
    break;
  case kSTMD_Unchanged:
    break;
  }
  if (update == kSTFTU_Yes) {
    mForceTransformUpdate = true;
    UpdateTransform(mgr, 0.f);
  }
}

float CSplineMotionGOC::SetTimeInternal(CStateManager& mgr, float newTime, ESetTimeWarpedToNewTime warped) {
  const float old = mTime;
  float moved = __builtin_fabsf(newTime - old);
  const float gotoTime = mGotoTime;
  mTime = newTime;
  if (gotoTime != -1.f && (mMovingForward ? gotoTime <= newTime : gotoTime >= newTime)) {
    moved = __builtin_fabsf(gotoTime - old);
    mGotoTime = -1.f;
    mTime = gotoTime;
    Stop(mgr);
  }

  const SConnectionRange connections = GetConnectionRange(skSE_ReachedTime, skTimeCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  if (warped != kSTWTNT_No) {
    for (; it != end; ++it) {
      const auto& criteria = static_cast< const SLdrScriptedMotionReachedTimeEventCriteria& >(*it->mCriteria);
      const float wanted = AsReal(criteria.x8_);
      const int direction = criteria.mScriptedMotionReachedTimeDirection;
      if (!close_enough(old, wanted, skTimeTolerance) && (direction == kRTD_Warped || direction == kRTD_Any) &&
          close_enough(mTime, wanted, skTimeTolerance)) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                         NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
      }
    }
  } else {
    for (; it != end; ++it) {
      const auto& criteria = static_cast< const SLdrScriptedMotionReachedTimeEventCriteria& >(*it->mCriteria);
      const float wanted = AsReal(criteria.x8_);
      if (close_enough(old, wanted, skTimeTolerance)) {
        continue;
      }
      const float first = old < mTime ? old : mTime;
      const float last = old < mTime ? mTime : old;
      const bool reached = (wanted >= first || close_enough(first, wanted, skTimeTolerance)) &&
                           (wanted <= last || close_enough(last, wanted, skTimeTolerance));
      const int direction = criteria.mScriptedMotionReachedTimeDirection;
      const bool rightDirection = mMovingForward ? direction == kRTD_Any || direction == kRTD_Forward
                                                 : direction == kRTD_Any || direction == kRTD_Backward;
      if (reached && rightDirection) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                         NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
      }
    }
  }

  const SLdrSplineMotion& properties = Properties< SLdrSplineMotion >();
  const float time = mTime;
  const float duration = mDuration;
  if (!properties.x6c_ || (time > 0.f && time < duration)) {
    mReachedEnd = false;
  }
  const float clamped = CMath::Clamp(0.f, time, duration);
  if (close_enough(clamped, duration, skTimeTolerance)) {
    if (old < time && mMovingForward) {
      if (!mReachedEnd) {
        mReachedEnd = true;
        mSendReachedEnd = true;
      }
      if (properties.x6a_) {
        mTime = CMath::Clamp(0.f, duration + duration - time, duration);
        mMovingForward = false;
        QueueScriptMsgs(skSE_DirectionChanged, mgr);
        SendDirectionEvent(mgr);
      } else if (properties.x6b_) {
        mTime = CMath::Clamp(0.f, time - duration, duration);
      } else {
        mTime = duration;
        moved = duration - old;
        if (!properties.x6c_) {
          Stop(mgr);
          mForceTransformUpdate = true;
        }
      }
    } else {
      mTime = duration;
      moved = __builtin_fabsf(duration - old);
    }
  } else if (close_enough(clamped, 0.f, skTimeTolerance)) {
    if (time < old && !mMovingForward) {
      if (!mReachedEnd) {
        mReachedEnd = true;
        mSendReachedStart = true;
      }
      if (properties.x6a_) {
        mMovingForward = true;
        mTime = CMath::Clamp(0.f, -time, duration);
        QueueScriptMsgs(skSE_DirectionChanged, mgr);
        SendDirectionEvent(mgr);
      } else if (properties.x6b_) {
        mTime = CMath::Clamp(0.f, time + duration, duration);
      } else {
        mTime = 0.f;
        moved = old;
        if (!properties.x6c_) {
          Stop(mgr);
          mForceTransformUpdate = true;
        }
      }
    } else {
      moved = __builtin_fabsf(old);
      mTime = 0.f;
    }
  }
  mAfterThinkSlot.SetActive(IsReallyActive());
  return moved;
}

float CSplineMotionGOC::GetTimePercentage() const { return mTime * mInverseDuration; }

void CSplineMotionGOC::SetTimePercentage(CStateManager& mgr, float percentage, ESetTimeMovingDirection direction,
                                         ESetTimeForceTransformUpdate update) {
  SetTime(mgr, mDuration * percentage, direction, update);
}

CTransform4f CSplineMotionGOC::GetPredictedTransform(const CStateManager& mgr, float ahead, float dt) const {
  CTransform4f result = EntityGOC()->Placement().mTransform;
  if (!mMoving || mUseExternalTime || !Properties< SLdrSplineMotion >().x75_) {
    return result;
  }
  const STransformObject& object = mTransformObjects[0];
  CSplineMotionContext context(*this, dt);
  context.SetTime(ModifyPredictionTimeForEndConditions(mTime + ahead));
  if (mPositionControl.get() != nullptr) {
    CVector3f position;
    UpdatePositionForObj(mgr, context, result, object, position);
    result.SetTranslation(position);
  }
  if (mOrientationControl.get() != nullptr) {
    CAxisAngle rotation = CAxisAngle::ZeroRotation();
    CVector3f offset;
    UpdateRotationForObj(mgr, context, EntityGOC()->GetAreaTransform(), result, object, rotation, result, offset);
  }
  return result;
}

float CSplineMotionGOC::ModifyPredictionTimeForEndConditions(float time) const {
  if (mDuration <= time) {
    if (Properties< SLdrSplineMotion >().x6a_) {
      return mDuration + mDuration - time;
    }
    return Properties< SLdrSplineMotion >().x6b_ ? time - mDuration : mDuration;
  }
  return time;
}

void CSplineMotionGOC::UpdatePositionForObj(const CStateManager& mgr, const CSplineMotionContext& context,
                                            const CTransform4f& xf, const STransformObject& object,
                                            CVector3f& position) const {
  position = mPositionControl->CalculatePosition(mgr, context, object.mInitialTransform, xf,
                                                 IPositionSplineControl::kRFP_No);
}

void CSplineMotionGOC::UpdateRotationForObj(const CStateManager& mgr, const CSplineMotionContext& context,
                                            const CTransform4f& initialXf, const CTransform4f& xf,
                                            const STransformObject& object, CAxisAngle& rotation, CTransform4f& result,
                                            CVector3f& offset) const {
  const CMatrix3f current = xf.BuildMatrix3f();
  rotation = CAxisAngle::FromMatrix3f(CMatrix3f(current));
  mOrientationControl->CalculateRotation(mgr, context, initialXf, xf, IOrientationSplineControl::kRFR_No, rotation);
  const CMatrix3f turned = NSplineMotionUtils::ApplyObjectRotation(
      Properties< SLdrSplineMotion >().x6f_, Properties< SLdrSplineMotion >().x6e_,
      Properties< SLdrSplineMotion >().x71_, initialXf.BuildMatrix3f(), current, rotation, context.GetDeltaTime());
  CTransform4f to(turned, xf.GetColumn(3));
  if (mPositionControl.get() == nullptr) {
    to.SetTranslation(to.GetColumn(3) - object.mPostRotationOffset);
  }
  CVector3f pivot = Properties< SLdrSplineMotion >().x38_;
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(
          objects.GetComponentById(FindLinkedObject_if(objects, skSL_RotationPivot,
                                                       NEntityUtils::CIsActiveEntityPredicate())))) {
    pivot = entity->Placement().mTranslation - to.GetColumn(3) + pivot;
  }
  if (pivot.GetX() != 0.f || pivot.GetY() != 0.f || pivot.GetZ() != 0.f) {
    offset = NSplineMotionUtils::CalculateTranslationFromRotationPivotOffset(turned, pivot);
    to.AddTranslation(offset);
  }
  if (mPositionControl.get() != nullptr) {
    to.AddTranslation(mPositionControl->CalculatePostRotationOffset(mgr, context, to));
  }
  result = to;
}

void CSplineMotionGOC::HandleFinalPositionReachedEvent(CStateManager& mgr, const ISplineMotionContext& context,
                                                       STransformObject& object, CTransform4f initialXf,
                                                       CTransform4f xf, CVector3f position) {
  if (!HasConnectedEvent(skSE_FinalPositionReached)) {
    return;
  }
  if (mPositionControl->HasUserDefinedMaxTime()) {
    const float time = mTime;
    if (!(time >= mPositionControl->CalculateMaxTime(mgr, context))) {
      object.mFinalPositionPending = true;
      return;
    }
  } else {
    const CVector3f final =
        mPositionControl->CalculatePosition(mgr, context, initialXf, xf, IPositionSplineControl::kRFP_Yes);
    if (!close_enough(position, final, 0.0001f)) {
      object.mFinalPositionPending = true;
      return;
    }
  }
  if (object.mFinalPositionPending) {
    object.mFinalPositionPending = false;
    QueueScriptMsgs(skSE_FinalPositionReached, mgr);
  }
}

void CSplineMotionGOC::HandleFinalOrientationReachedEvent(CStateManager& mgr, const ISplineMotionContext& context,
                                                          STransformObject& object, CTransform4f initialXf,
                                                          CTransform4f xf, const CAxisAngle& rotation) {
  if (!HasConnectedEvent(skSE_FinalOrientationReached)) {
    return;
  }
  const float time = mOrientationControl->CalculateActualTime(mgr, context);
  if (time > 0.f) {
    if (!(mTime >= time)) {
      object.mFinalOrientationPending = true;
      return;
    }
  } else {
    CAxisAngle final = CAxisAngle::FromMatrix3f(xf.BuildMatrix3f());
    mOrientationControl->CalculateRotation(mgr, context, initialXf, xf, IOrientationSplineControl::kRFR_Yes, final);
    if (!close_enough((final - rotation).Magnitude(), 0.f, skTimeTolerance)) {
      object.mFinalOrientationPending = true;
      return;
    }
  }
  if (object.mFinalOrientationPending) {
    object.mFinalOrientationPending = false;
    QueueScriptMsgs(skSE_FinalOrientationReached, mgr);
  }
}

void CSplineMotionGOC::Reset(CStateManager& mgr, EResetTimeOption time, NSplineMotionGOC::ERebuildOption rebuild) {
  RebuildTransformObjects(mgr, rebuild);
  UpdateConstrainingVolumes(mgr);
  SetIsMovingForward(mgr, int(Properties< SLdrSplineMotion >().mSplineAdvancementDirection) == 1);
  mTime = time == kRTO_ZeroTime ? 0.f : GetInitialTime();
  mGotoTime = -1.f;
  mReachedEnd = false;
  if (mPositionControl.get() != nullptr) {
    if (CGameSplineTimeData* const times = mPositionControl->GameSplineTimeData()) {
      times->Reset(mTime);
    }
  }
  mForceTransformUpdate = true;
  UpdateTransform(mgr, 0.f);
  if (Properties< SLdrSplineMotion >().x77_) {
    ResetCollision(mgr);
  }
}

inline void CSplineMotionGOC::SendDirectionEvent(CStateManager& mgr) {
  QueueScriptMsgs(skSE_Direction[mMovingForward ? 0 : 1], mgr);
}

void CSplineMotionGOC::SetIsMovingForward(CStateManager& mgr, bool forward) {
  if (mMovingForward != forward) {
    mMovingForward = forward;
    QueueScriptMsgs(skSE_DirectionChanged, mgr);
    SendDirectionEvent(mgr);
  }
}

void CSplineMotionGOC::ResetCollision(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  rstl::vector< TUniqueId > ids;
  entity.GetAllComponentsByInterfaceType(mgr.GetObjectManager(), skActorCollision, ids);
  for (auto it = ids.begin(); it != ids.end(); ++it) {
    if (CActorCollisionGOC* const collision =
            CActorCollisionGOC::CastToPtr(mgr.ObjectManager().ComponentById(*it))) {
      collision->TeleportTo(mgr, entity.Placement().mTransform);
    }
  }
}

void CSplineMotionGOC::Start(CStateManager& mgr) {
  if (!mMoving) {
    mMoving = true;
    QueueScriptMsgs(skSE_Started, mgr);
    SendDirectionEvent(mgr);
    UpdateThinkHandle();
    UpdateAfterThinkHandle();
  }
}

void CSplineMotionGOC::UpdateThinkHandle() {
  const bool wanted = (ShouldUpdateTransform() || ShouldAlwaysUpdateRotation()) && !mTransformObjects.empty();
  const bool active = IsReallyActive() && wanted;
  if (mThinkSlot.GetSignal() != nullptr) {
    mThinkSlot.SetActive(active);
  } else {
    mObjectFollowAfterUpdateSlot.SetActive(active);
  }
}

void CSplineMotionGOC::UpdateAfterThinkHandle() {
  if ((mMoving || mUseExternalTime) && IsReallyActive() && !mTransformObjects.empty()) {
    mAfterThinkSlot.SetActive(true);
  }
}

void CSplineMotionGOC::Stop(CStateManager& mgr) {
  if (mMoving) {
    mMoving = false;
    QueueScriptMsgs(skSE_Stopped, mgr);
    UpdateThinkHandle();
  }
}

CPathControlGOC* CSplineMotionGOC::PathControl(CStateManager& mgr) const {
  return const_cast< CPathControlGOC* >(GetPathControl(mgr));
}

// What the player picks up moves with the player from then on.
void CSplineMotionGOC::CreateSpecialCallbacksForEntity(CStateManager& mgr, const TUniqueId& id) {
  CStateManagerObject& objects = mgr.ObjectManager();
  const CEntityGOC* const entity = EntityOf(objects, id);
  if (entity == nullptr) {
    return;
  }
  const TUniqueId pickupId = entity->GetFirstComponentByInterfaceType(objects, skPickup);
  if (kInvalidUniqueId == pickupId) {
    return;
  }
  if (CPickupGOC* const pickup = CPickupGOC::CastToPtr(objects.ComponentById(pickupId))) {
    rstl::single_ptr< ISlot > slot = pickup->AddStartedMovementSignal(
        TFunctorR< void, const TUniqueId& >(this, &CSplineMotionGOC::StopDrivingEntity));
    rstl::make_room(mEntityCallbacks);
    mEntityCallbacks.push_back(rstl::pair< TUniqueId, rstl::single_ptr< ISlot > >(id, rstl::move(slot)));
  }
}

void CSplineMotionGOC::StopDrivingEntity(const TUniqueId& id) {
  if (kInvalidUniqueId == id) {
    return;
  }
  for (auto it = mEntityCallbacks.begin(); it != mEntityCallbacks.end(); ++it) {
    if (it->first == id) {
      rstl::erase_unordered(mEntityCallbacks, it);
      break;
    }
  }
  SScriptLinkList& links = LinkListOwnedCopy();
  for (auto it = links.begin(); it != links.end(); ++it) {
    if (it->mTarget.mUniqueId == id) {
      *it = LinkListOwnedCopy().back();
      LinkListOwnedCopy().pop_back();
      break;
    }
  }
  for (auto it = mTransformObjects.begin(); it != mTransformObjects.end(); ++it) {
    if (it->mId == id) {
      rstl::erase_unordered(mTransformObjects, it);
      break;
    }
  }
}

void CSplineMotionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateThinkHandle();
  UpdateAfterThinkHandle();
  UpdateHandles(mgr);
}

NGeneration::EResetResult CSplineMotionGOC::ResetForGeneration(CStateManager& mgr,
                                                               const NGeneration::SGenerateOptions& options) {
  EntityLoaded_SharedWithGenerationReset(mgr);
  CSplineMotionGOC::ConnectAreaFunctorsInternal(mgr);
  Reset(mgr, kRTO_InitialTime, NSplineMotionGOC::kRO_KeepInitial);
  mMoving = Properties< SLdrSplineMotion >().x69_;
  return NGeneration::kRR_Ready;
}

void CSplineMotionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  ConnectThinkHandles(mgr);
  UpdateThinkHandle();
  UpdateAfterThinkHandle();
}

void CSplineMotionGOC::QueueGotoTimeAction(TUniqueId sender, float time) {
  if (!close_enough(time, mTime, skTimeTolerance)) {
    SLdrRealActionPayload payload;
    payload.mValue = time;
    QueueScriptMsg(CScriptMsg::Create(skSA_StartAndGotoTime, sender, GetUniqueId(),
                                      AsPayload(NewPayload(payload)),
                                      NScriptMsg::skNoEvent));
  }
}

void CSplineMotionGOC::GetExternalObjectsToTransformId(const CStateManager& mgr,
                                                       NSplineMotionGOC::EAllowInactiveTargets allowInactive,
                                                       rstl::growable_reserved_vector< TUniqueId, 32 >& ids) const {
  if (allowInactive != NSplineMotionGOC::kAIT_No) {
    FindLinkedObjects(mgr.GetObjectManager(), skSL_Moved, ids);
  } else {
    FindLinkedObjects_if(mgr.GetObjectManager(), skSL_Moved, NEntityUtils::CIsActiveEntityPredicate(), ids);
  }
}

TUniqueId CSplineMotionGOC::GetTargetObjectId(const CStateManager& mgr, NSplineMotionGOC::ETargetPreference preference,
                                              NSplineMotionGOC::EAllowInactiveTargets allowInactive) const {
  const NScriptMsg::EScriptLink link = skSL_Targets[preference == NSplineMotionGOC::kTP_Unknown1 ? 1 : 0];
  return allowInactive != NSplineMotionGOC::kAIT_No
             ? FindLinkedObject(mgr.GetObjectManager(), link)
             : FindLinkedObject_if(mgr.GetObjectManager(), link, NEntityUtils::CIsActiveEntityPredicate());
}

const CPathControlGOC* CSplineMotionGOC::GetPathControl(const CStateManager& mgr) const {
  return mPathControlId != kInvalidUniqueId
             ? CPathControlGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathControlId))
             : nullptr;
}

void CSplineMotionGOC::SetUseExternalTime(CStateManager& mgr, bool useExternalTime) {
  mUseExternalTime = useExternalTime;
  UpdateThinkHandle();
  UpdateAfterThinkHandle();
}

void CSplineMotionGOC::AddExternalObjectToTransform(CStateManager& mgr, const CEntityGOC& entity) {
  SScriptLinkList& links = LinkListOwnedCopy();
  const SScriptLink link(skSL_Moved, SConnectionTarget(entity.GetInstanceData().mEditorId, entity.GetUniqueId()), false,
                         true);
  if (rstl::find(links.begin(), links.end(), link) == links.end()) {
    links.reserve_back(links.size() + 1);
    links.push_back(link);
    RebuildTransformObjects(mgr, NSplineMotionGOC::kRO_FromCurrent);
  }
}

void CSplineMotionGOC::RemoveExternalObjectToTransform(CStateManager& mgr, const CEntityGOC& entity) {
  SScriptLinkList& links = LinkListOwnedCopy();
  const SScriptLinkList::iterator it = rstl::find(
      links.begin(), links.end(),
      SScriptLink(skSL_Moved, SConnectionTarget(entity.GetInstanceData().mEditorId, entity.GetUniqueId()), false, true));
  if (it != links.end()) {
    links.erase(it);
    RebuildTransformObjects(mgr, NSplineMotionGOC::kRO_FromCurrent);
  }
}

void CSplineMotionGOC::SetAlwaysUpdateTransform(bool always) {
  mAlwaysUpdateTransform = always;
  UpdateThinkHandle();
}

void CSplineMotionGOC::SetPhase(CStateManager& mgr, float phase) {
  if (IsReallyActive()) {
    SetTimePercentage(mgr, phase, kSTMD_FromChange, kSTFTU_No);
  }
}

void CSplineMotionGOC::SetExternallyDriven(CStateManager& mgr, const IPhaseResponderGOC::EExternallyDriven& driven) {
  if (IsReallyActive()) {
    SetUseExternalTime(mgr, driven == IPhaseResponderGOC::kED_Yes);
  }
}

void CSplineMotionGOC::ResetPhase(CStateManager& mgr) {
  if (IsReallyActive()) {
    Reset(mgr, kRTO_InitialTime, NSplineMotionGOC::kRO_KeepInitial);
    Start(mgr);
  }
}

CSplineMotionGOC::STransformObject
CSplineMotionGOC::RebuildTransformObject(CEntityGOC& entity, NSplineMotionGOC::ERebuildOption option,
                                         const rstl::vector< STransformObject >& old) const {
  if (option == NSplineMotionGOC::kRO_KeepInitial) {
    for (const STransformObject& object : old) {
      if (object.mId == entity.GetUniqueId()) {
        return object;
      }
    }
  }
  if (!Properties< SLdrSplineMotion >().x78_) {
    return STransformObject{entity.GetUniqueId(), entity.Placement().mTransform, entity.GetAreaScale(),
                            CVector3f(0.f, 0.f, 0.f), true, true};
  }
  return STransformObject{entity.GetUniqueId(), CTransform4f::skIdentity, CVector3f::skOneVector,
                          CVector3f(0.f, 0.f, 0.f), true, true};
}

const CGameSplineTimeData* CSplineMotionGOC::GetGameSplineTimeData() const {
  return mPositionControl.get() != nullptr ? mPositionControl->GameSplineTimeData() : nullptr;
}

CVector3f CSplineMotionGOC::GetCentroidOfMovedObjects(const CStateManager& mgr) const {
  CVector3f sum(0.f, 0.f, 0.f);
  int count = 0;
  for (auto it = mTransformObjects.begin(); it != mTransformObjects.end(); ++it) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(it->mId);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      ++count;
      sum += component->EntityGOC()->Placement().mTranslation;
    }
  }
  if (count > 1) {
    sum *= 1.f / float(count);
  }
  return sum;
}

void CSplineMotionGOC::ConnectThinkHandles(CStateManager& mgr) {
  CObjectFollowGOC* follow = nullptr;
  if (HasLinkedObject(mgr.GetObjectManager(), skSL_UpdateAfter)) {
    const TUniqueId id = FindLinkedComponent(mgr.GetObjectManager(), skSL_UpdateAfter, skObjectFollow);
    if (id != kInvalidUniqueId) {
      follow = static_cast< CObjectFollowGOC* >(mgr.ObjectManager().ComponentById(id));
      follow->ConnectAfterUpdateCallback(mObjectFollowAfterUpdateSlot);
      EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
      return;
    }
  }
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
}

float CSplineMotionGOC::CSplineMotionContext::GetTime() const { return mTime; }

float CSplineMotionGOC::CSplineMotionContext::GetDeltaTime() const { return mDeltaTime; }

float CSplineMotionGOC::CSplineMotionContext::GetInitialTime() const { return mMotion.GetInitialTime(); }

float CSplineMotionGOC::CSplineMotionContext::GetDuration() const { return mMotion.mDuration; }

TUniqueId CSplineMotionGOC::CSplineMotionContext::GetUniqueId() const { return mMotion.GetUniqueId(); }

TUniqueId CSplineMotionGOC::CSplineMotionContext::GetTargetObjectId(
    const CStateManager& mgr, NSplineMotionGOC::ETargetPreference preference,
    NSplineMotionGOC::EAllowInactiveTargets allowInactive) const {
  return mMotion.GetTargetObjectId(mgr, preference, allowInactive);
}

const CEntityGOC* CSplineMotionGOC::CSplineMotionContext::GetEntityGOC() const { return mMotion.EntityGOC(); }

const CPathControlGOC* CSplineMotionGOC::CSplineMotionContext::GetPathControl(const CStateManager& mgr) const {
  return mMotion.GetPathControl(mgr);
}

const CGameSplineTimeData* CSplineMotionGOC::CSplineMotionContext::GetGameSplineTimeData() const {
  return mMotion.GetGameSplineTimeData();
}

CVector3f CSplineMotionGOC::CSplineMotionContext::GetCentroidOfMovedObjects(const CStateManager& mgr) const {
  return mMotion.GetCentroidOfMovedObjects(mgr);
}

bool CSplineMotionGOC::CSplineMotionContext::IsLooping() const {
  return mMotion.Properties< SLdrSplineMotion >().x6b_;
}

bool CSplineMotionGOC::CSplineMotionContext::ReversesAtEnd() const {
  return mMotion.Properties< SLdrSplineMotion >().x6a_;
}

bool CSplineMotionGOC::CSplineMotionContext::IsMovingForward() const { return mMotion.mMovingForward; }

bool CSplineMotionGOC::CSplineMotionContext::ReachedEndPoint() const { return mMotion.mReachedEnd; }

bool CSplineMotionGOC::CSplineMotionContext::ApplyRotationAsAngularVelocity() const {
  return mMotion.Properties< SLdrSplineMotion >().x6f_;
}

bool CSplineMotionGOC::CSplineMotionContext::LocalSpaceRotation() const {
  return mMotion.Properties< SLdrSplineMotion >().x6e_;
}

COMPONENT_CONSTRUCT(CSplineMotionGOC)
COMPONENT_SIZE(CSplineMotionGOC)
COMPONENT_TYPE_SOURCE(CSplineMotionGOC, 0x2c4f2d31)
COMPONENT_INTERFACE_SOURCE(CSplineMotionGOC, 0x2c4f2d31)

// None when nothing says where it moves.
rstl::memory_description ComputeSizeForSplineMotionGOC(rstl::memory_description size,
                                                       const SGOComponentInstanceData& instance,
                                                       const SGOComponentProperties& properties) {
  const SLdrSplineMotion& from = static_cast< const SLdrSplineMotion& >(properties);
  if (from.x8_.get() != nullptr || from.x18_.get() != nullptr || from.x28_.get() != nullptr ||
      !instance.mLinks.empty()) {
    size += rstl::memory_description::of< CSplineMotionGOC >();
  }
  return size;
}
