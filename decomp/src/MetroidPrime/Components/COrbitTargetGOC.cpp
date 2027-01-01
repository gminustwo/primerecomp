#include "MetroidPrime/Components/COrbitTargetGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/IAimTargetGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/NColorModifierUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrbitTarget.hpp"

// The names are guesses.
static const EGOComponentType skOrbitTargetType = EGOComponentType(0xceafd99c);
static const EGOComponentType skAnimationControllerType = EGOComponentType(0xbca078f7);
static const EComponentInterfaceType skTouchableInterface = EComponentInterfaceType(0x3f069be4);
static const EComponentInterfaceType skAimTargetInterface = EComponentInterfaceType(0x646bb281);
static const NScriptMsg::EScriptEvent skStartTargeting = {0x7ee087a2};
static const NScriptMsg::EScriptEvent skEndTargeting = {0x68abfdcb};
static const NScriptMsg::EScriptLink skSL_CameraMagnet = {0xac2f9559};
static const NScriptMsg::EScriptAction skActivateComponent = {'ACMP'};
static const NScriptMsg::EScriptAction skDeactivateComponent = {'ICMP'};
static const CColor4f skNoColor(0.f, 0.f, 0.f, 1.f);
static const float skMaxTimeOffScreen = 100.f;
static const float skBoxExtent = 0.1f;
static const int skDisableEvent = 20004;
static const int skOverrideOrbitPositionEvent = 20018;

// It is only active when the level's file says so too.
static inline SGOComponentInfo& LimitActive(SGOComponentInfo& info) {
  info.mActive = info.mActive & static_cast< const SLdrOrbitTarget& >(*info.mProperties).xec_;
  return info;
}

// What an aim target leads to comes before the object's own.
static inline COrbitTargetGOC* FindOrbitTarget(CStateManagerObject& objects, TUniqueId id) {
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  const CEntityGOC* const entity = component != nullptr ? component->GetEntityGOC() : nullptr;
  if (entity == nullptr) {
    return nullptr;
  }
  const TUniqueId aimId = entity->GetFirstComponentByInterfaceType(objects, skAimTargetInterface);
  if (kInvalidUniqueId != aimId) {
    if (const IAimTargetGOC* const aim = static_cast< const IAimTargetGOC* >(objects.ComponentById(aimId))) {
      CGameObjectComponent* const target = objects.ComponentById(
          aim->FindLinkedComponent(objects, aim->GetOrbitTargetScriptLink(), EComponentInterfaceType(0xceafd99c)));
      if (target != nullptr && target->GetComponentType() == skOrbitTargetType) {
        return static_cast< COrbitTargetGOC* >(target);
      }
    }
  }
  const TUniqueId ownId = entity->GetFirstComponentByComponentType(skOrbitTargetType);
  return kInvalidUniqueId != ownId ? static_cast< COrbitTargetGOC* >(objects.ComponentById(ownId)) : nullptr;
}

COMPONENT_CASTS_SOURCE(COrbitTargetGOC, 0xceafd99c)

COMPONENT_TYPE_SOURCE(COrbitTargetGOC, 0xceafd99c)

COMPONENT_INTERFACE_SOURCE(COrbitTargetGOC, 0xceafd99c)

void COrbitTargetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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

void COrbitTargetGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

COrbitTargetGOC::COrbitTargetGOC(SGOComponentInfo& info)
: CGameObjectComponent(LimitActive(info))
, mThinkSlot(*this, &COrbitTargetGOC::Think)
, mTimeOffScreen(skMaxTimeOffScreen)
, mActiveAimTargets(0)
, mTouchableId(kInvalidUniqueId)
, mPositionControl(IOrbitPositionControl::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrIOrbitPositionControl >& >(Properties< SLdrOrbitTarget >().x18_)))
, mLockOnTime(0.f)
, mLockOnEffect(false) {}

COrbitTargetGOC::~COrbitTargetGOC() {}

void COrbitTargetGOC::Think(CStateManager& mgr, float dt) {
  mTimeOffScreen = CMath::FastMin(mTimeOffScreen + dt, skMaxTimeOffScreen);
  CAABox bounds(CVector3f::skZeroVector, CVector3f::skZeroVector);
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mTouchableId);
  if (component != nullptr && component->GetInterfaceType() == skTouchableInterface) {
    bounds = static_cast< const ITouchableGOC* >(component)->GetTouchBounds(mgr);
  } else {
    const CVector3f& position = EntityGOC()->Placement().mTranslation;
    const CVector3f extent(skBoxExtent, skBoxExtent, skBoxExtent);
    bounds = CAABox(position - extent, position + extent);
  }
  if (NEntityUtils::IsBoxOnScreen(mgr, bounds)) {
    mTimeOffScreen = 0.f;
  }
  if (!Properties< SLdrOrbitTarget >().mOrbitLockOn.x48_ || !mLockOnEffect) {
    return;
  }
  const float end = Properties< SLdrOrbitTarget >().mOrbitLockOn.mSpline.GetMaxTime();
  const float time = mLockOnTime + dt;
  mLockOnTime = time < end ? time : end;
  if (time < end) {
    const SLdrOrbitLockOn& effect = Properties< SLdrOrbitTarget >().mOrbitLockOn;
    const CColor4f color = CColor4f::ScaleRGB(effect.x0_, effect.mSpline.EvaluateAt(mLockOnTime, nullptr));
    NColorModifierUtils::CSetColorEffectVisitorNc visitor(IRenderMethod::kCE_Effect1, color);
    NGOCUtils::visit_render_methods_in_entity_nc(mgr, *this, visitor);
  } else {
    EndLockOnEffect(mgr);
  }
}

void COrbitTargetGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTouchableId = EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skTouchableInterface);
  AddAnimationUserEventHandlers(mgr);
}

void COrbitTargetGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  const TUniqueId id = EntityGOC()->GetFirstComponentByComponentType(skAnimationControllerType);
  if (kInvalidUniqueId == id) {
    return;
  }
  if (CAnimationControllerGOC* const animation =
          static_cast< CAnimationControllerGOC* >(mgr.ObjectManager().ComponentById(id))) {
    typedef CAnimationUserEventRouter::THandler THandler;
    animation->UserEventRouter().AddHandler(skDisableEvent, THandler(this, &COrbitTargetGOC::HandleDisableEvent));
    animation->UserEventRouter().AddHandler(skOverrideOrbitPositionEvent,
                                            THandler(this, &COrbitTargetGOC::HandleOverrideOrbitPosition));
  }
}

void COrbitTargetGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_OrbitTargets)->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  }
}

void COrbitTargetGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_OrbitTargets)->UpdateObjectInList(mgr.GetObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_OrbitTargets)->RemoveObject(*this);
  }
  UpdateThinkHandle();
}

void COrbitTargetGOC::UpdateThinkHandle() { mThinkSlot.SetActive(IsReallyActive()); }

void COrbitTargetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_OrbitTargets)->RemoveObject(*this);
  mThinkSlot.Disconnect();
}

NGeneration::EResetResult COrbitTargetGOC::ResetForGeneration(CStateManager& mgr,
                                                              const NGeneration::SGenerateOptions& options) {
  const CScriptMsg msg = CScriptMsg::Create(
      Properties< SLdrOrbitTarget >().xec_ ? skActivateComponent : skDeactivateComponent, options.mGeneratorId,
      GetUniqueId(), rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent);
  COrbitTargetGOC::AcceptScriptMsg(mgr, msg);
  mTouchableId = EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skTouchableInterface);
  mTimeOffScreen = 0.f;
  mActiveAimTargets = 0;
  mLockOnEffect = false;
  return NGeneration::EResetResult(0);
}

rstl::single_ptr< ISlot >
COrbitTargetGOC::NotifyStartTargeting(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                                      TFunctorR< void, CStateManager&, const int > onEnd) {
  RestartLockOnEffect(mgr);
  QueueScriptMsgs(skStartTargeting, mgr, originator);
  return mEndTargetingSignal.Connect(onEnd);
}

void COrbitTargetGOC::RestartLockOnEffect(CStateManager& mgr) {
  if (Properties< SLdrOrbitTarget >().mOrbitLockOn.x48_) {
    mLockOnTime = 0.f;
    mLockOnEffect = true;
  }
}

void COrbitTargetGOC::NotifyEndTargeting(CStateManager& mgr, int reason) {
  EndLockOnEffect(mgr);
  QueueScriptMsgs(skEndTargeting, mgr);
  mEndTargetingSignal.Send(mgr, reason);
}

void COrbitTargetGOC::EndLockOnEffect(CStateManager& mgr) {
  if (Properties< SLdrOrbitTarget >().mOrbitLockOn.x48_ && mLockOnEffect) {
    mLockOnTime = 0.f;
    mLockOnEffect = false;
    NColorModifierUtils::CSetColorEffectVisitorNc visitor(IRenderMethod::kCE_Effect1, skNoColor);
    NGOCUtils::visit_render_methods_in_entity_nc(mgr, *this, visitor);
  }
}

CVector3f COrbitTargetGOC::GetOrbitPosition(const CStateManager& mgr, int index) const {
  if (mPositionControl.get() != nullptr) {
    const CVector3f position = mPositionControl->GetAdjustedOrbitPosition(mgr, *EntityGOC(), index);
    return position + EntityGOC()->Placement().mTransform.Rotate(Properties< SLdrOrbitTarget >().x8_);
  }
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  return placement.mTranslation + placement.mTransform.Rotate(Properties< SLdrOrbitTarget >().x8_);
}

int COrbitTargetGOC::GetIndexHintFromPosition(const CStateManager& mgr, const CVector3f& position) const {
  return mPositionControl.get() != nullptr ? mPositionControl->GetIndexHintFromPosition(mgr, *EntityGOC(), position)
                                           : -1;
}

void COrbitTargetGOC::HandleDisableEvent(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetValue() == 2) {
    QueueScriptMsgToSelf(skActivateComponent, rstl::rc_ptr< const SLdrActionPayload >());
  } else {
    QueueScriptMsgToSelf(skDeactivateComponent, rstl::rc_ptr< const SLdrActionPayload >());
  }
}

void COrbitTargetGOC::HandleOverrideOrbitPosition(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (mPositionControl.get() == nullptr) {
    return;
  }
  if (notify.GetValue() == 1) {
    mPositionControl->OverrideOrbitPosition(notify);
  } else {
    mPositionControl->RevertOrbitPosition();
  }
}

void COrbitTargetGOC::NotifyIsParentOfActiveAimTarget() { ++mActiveAimTargets; }

void COrbitTargetGOC::NotifyIsNoLongerParentOfActiveAimTarget() { --mActiveAimTargets; }

COrbitTargetGOC* COrbitTargetGOC::OrbitTargetFromEntityId(CStateManager& mgr, const TUniqueId& id) {
  return FindOrbitTarget(mgr.ObjectManager(), id);
}

const COrbitTargetGOC* COrbitTargetGOC::GetOrbitTargetFromEntityId(const CStateManager& mgr, const TUniqueId& id) {
  return FindOrbitTarget(const_cast< CStateManager& >(mgr).ObjectManager(), id);
}

NScriptMsg::EScriptLink COrbitTargetGOC::GetCameraMagnetScriptLink() const { return skSL_CameraMagnet; }

COMPONENT_CONSTRUCT(COrbitTargetGOC)
COMPONENT_SIZE(COrbitTargetGOC)
