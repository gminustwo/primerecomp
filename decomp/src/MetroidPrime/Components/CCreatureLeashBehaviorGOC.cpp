#include "MetroidPrime/Components/CCreatureLeashBehaviorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureLeashBehavior.hpp"
#include "rstl/reserve_more.hpp"

static const NScriptMsg::EScriptLink skSL_LeashPoint = {0x82be2913};    // guess
static const NScriptMsg::EScriptEvent skSE_LeashStarted = {0xe9b98c2e}; // guess
static const NScriptMsg::EScriptEvent skSE_LeashEnded = {0x8a12e2f6};   // guess
static const float skArrivalDistanceSquared = 1.f;

COMPONENT_CASTS_SOURCE(CCreatureLeashBehaviorGOC, 0xe9b9f6ee)

CCreatureLeashBehaviorGOC::CCreatureLeashBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mCreatureNavigateBehaviorId(kInvalidUniqueId)
, mCreatureTurnBehaviorId(kInvalidUniqueId)
, mLeashed(false) {}

COMPONENT_TYPE_SOURCE(CCreatureLeashBehaviorGOC, 0xe9b9f6ee)

void CCreatureLeashBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x9b41444e:
    OnAction_Leash(mgr, msg);
    break;
  }
}

void CCreatureLeashBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureLeashBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mRequestLeashNotifications.clear();
}

void CCreatureLeashBehaviorGOC::OnAction_Leash(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RequestLeash();
  }
}

void CCreatureLeashBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateLeashPoint(mgr);
}

void CCreatureLeashBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponentIds(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureLeashBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureLeashBehaviorGOC::Reset});
  }
}

bool CCreatureLeashBehaviorGOC::CacheRequiredComponentIds(CStateManager& mgr) {
  bool found = false;
  if (const CGameObjectComponent* const component =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController)) {
    mAnimationControllerId = component->GetUniqueId();
    found = true;
  }
  if (const CGameObjectComponent* const component =
          FindComponent< CCreatureNavigateBehaviorGOC >(mgr, *EntityGOC(), kGOC_CreatureNavigateBehavior)) {
    mCreatureNavigateBehaviorId = component->GetUniqueId();
  } else {
    found = false;
  }
  if (const CGameObjectComponent* const component =
          FindComponent< CCreatureTurnBehaviorGOC >(mgr, *EntityGOC(), 0x8bb84eb1)) {
    mCreatureTurnBehaviorId = component->GetUniqueId();
  } else {
    found = false;
  }
  return found;
}

void CCreatureLeashBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsLeashed"), {this, &CCreatureLeashBehaviorGOC::IsLeashed}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Leash_NavigateToTarget_SetTarget"),
       {this, &CCreatureLeashBehaviorGOC::SetTargetForNavigateToTargetModule}},
      {FSM_NAME("Leash_CancelLeash"), {this, &CCreatureLeashBehaviorGOC::CancelLeash}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("Leash"), {this, &CCreatureLeashBehaviorGOC::Leash}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureLeashBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mLeashed = false;
}

bool CCreatureLeashBehaviorGOC::IsLeashed(CStateManager& mgr, const CFSMProperties& properties) const {
  return mLeashed;
}

void CCreatureLeashBehaviorGOC::SetTargetForNavigateToTargetModule(CStateManager& mgr, const CFSMProperties& properties,
                                                                   float dt) {
  CCreatureNavigateBehaviorGOC* const navigate = NavigateBehaviorGOC(mgr);
  navigate->SetTargetPosition(mLeashPoint.GetColumn(3));
  navigate->SetDesiredDistance(0.5f);
  navigate->OverrideMaxSpeed(mgr, 5.f);
  navigate->RequestUpdatedPath(mgr);
}

void CCreatureLeashBehaviorGOC::CancelLeash(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mLeashed = false;
}

void CCreatureLeashBehaviorGOC::Leash(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                      float dt) {
  if (msg == kFSM_Activate) {
    AnimControllerGOC(mgr)->AnimationController().StateMachineInstance().SetFixedDelay(
        Properties< SLdrCreatureLeashBehavior >().mFixedDelay);
    QueueScriptMsgs(skSE_LeashStarted, mgr);
    CCreatureTurnBehaviorGOC* const turn = CreatureTurnBehaviorGOC(mgr);
    turn->PushGetDesiredFaceDirOverrideFunctor({this, &CCreatureLeashBehaviorGOC::GetDesiredFaceDir});
    turn->PushGetTurnThresholdOverrideFunctor({this, &CCreatureLeashBehaviorGOC::GetTurnThreshold});
    NavigateBehaviorGOC(mgr)->SetLocomotionMode(mgr, CPathFindNavigation::ELocomotionMode(0));
  } else if (msg == kFSM_Deactivate) {
    mLeashed = false;
    QueueScriptMsgs(skSE_LeashEnded, mgr);
    CCreatureTurnBehaviorGOC* const turn = CreatureTurnBehaviorGOC(mgr);
    turn->PopGetDesiredFaceDirOverrideFunctor({this, &CCreatureLeashBehaviorGOC::GetDesiredFaceDir});
    turn->PopGetTurnThresholdOverrideFunctor({this, &CCreatureLeashBehaviorGOC::GetTurnThreshold});
    NavigateBehaviorGOC(mgr)->RestoreDefaultMaxSpeed(mgr);
  }
}

NGeneration::EResetResult CCreatureLeashBehaviorGOC::ResetForGeneration(CStateManager& mgr,
                                                                        const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponentIds(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    mLeashed = false;
    UpdateLeashPoint(mgr);
  }
  return NGeneration::EResetResult(0);
}

void CCreatureLeashBehaviorGOC::NotifyLeashRequest(CStateManager& mgr) {
  RequestLeash();
}

CAnimationControllerGOC* CCreatureLeashBehaviorGOC::AnimControllerGOC(CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAnimationControllerId));
}

CCreatureNavigateBehaviorGOC* CCreatureLeashBehaviorGOC::NavigateBehaviorGOC(CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToPtr(mgr.ObjectManager().ComponentById(mCreatureNavigateBehaviorId));
}

CCreatureTurnBehaviorGOC* CCreatureLeashBehaviorGOC::CreatureTurnBehaviorGOC(CStateManager& mgr) const {
  return CCreatureTurnBehaviorGOC::CastToPtr(mgr.ObjectManager().ComponentById(mCreatureTurnBehaviorId));
}

const rstl::optional_object< CVector3f > CCreatureLeashBehaviorGOC::GetDesiredFaceDir(const CStateManager& mgr,
                                                                                      float dt) const {
  if (Properties< SLdrCreatureLeashBehavior >().x10_) {
    const CVector3f& position = EntityGOC()->Placement().mTranslation;
    const float x = mLeashPoint.Get(0, 3) - position.GetX();
    const float z = mLeashPoint.Get(2, 3) - position.GetZ();
    if (!(x * x + z * z > skArrivalDistanceSquared)) {
      const CVector3f forward = CVector3f(mLeashPoint.Get(0, 2), 0.f, mLeashPoint.Get(2, 2)).AsNormalizedOrZero();
      if (!close_enough(forward, CVector3f::skZeroVector, 0.0001f)) {
        return forward;
      }
    }
  }
  return rstl::optional_object< CVector3f >();
}

const CRelAngle CCreatureLeashBehaviorGOC::GetTurnThreshold(const CStateManager& mgr) const {
  return CRelAngle::FromDegrees(Properties< SLdrCreatureLeashBehavior >().mTurnThreshold);
}

void CCreatureLeashBehaviorGOC::ConnectRequestLeashNotification(const TRequestLeashNotificationCallback& callback) {
  rstl::reserve_more(mRequestLeashNotifications, 1);
  mRequestLeashNotifications.push_back(callback);
}

CCreatureLeashBehaviorGOC::~CCreatureLeashBehaviorGOC() {}

// Where it stands, or where a leash point it is linked to stands.
inline void CCreatureLeashBehaviorGOC::UpdateLeashPoint(const CStateManager& mgr) {
  mLeashPoint = EntityGOC()->Placement().mTransform;
  const TUniqueId id = FindLinkedObject(mgr.GetObjectManager(), skSL_LeashPoint);
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentByIdEvenIfInLimbo(id);
  if (const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr) {
    mLeashPoint = entity->Placement().mTransform;
  }
}

inline void CCreatureLeashBehaviorGOC::RequestLeash() {
  mLeashed = true;
  for (const TRequestLeashNotificationCallback& callback : mRequestLeashNotifications) {
    callback(true);
  }
}

COMPONENT_CONSTRUCT(CCreatureLeashBehaviorGOC)
COMPONENT_SIZE(CCreatureLeashBehaviorGOC)
