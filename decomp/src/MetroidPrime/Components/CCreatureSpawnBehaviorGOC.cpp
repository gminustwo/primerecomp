#include "MetroidPrime/Components/CCreatureSpawnBehaviorGOC.hpp"

#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimCtrlState_Jump.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CJumpCalculations.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureActionBroadcasterGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureSpawnBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_more.hpp"

static inline const CEntityGOC* FindEntity(const CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}
static const NScriptMsg::EScriptEvent skSE_SpawnStarted = {0x872e9cc3}; // guess
static const NScriptMsg::EScriptEvent skSE_SpawnEnded = {0xf3952c89};   // guess
static const NScriptMsg::EScriptLink skSL_SpawnJump = {0xb2419f29};     // guess

COMPONENT_CASTS_SOURCE(CCreatureSpawnBehaviorGOC, 0xc1c02476)

COMPONENT_TYPE_SOURCE(CCreatureSpawnBehaviorGOC, 0xc1c02476)

void CCreatureSpawnBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1a24992a:
    OnAction_BreakSpawnIdle(mgr, msg);
    break;
  case 0x1f0fb17c:
    OnAction_SetSpawnAnimationType(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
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
  }
}

void CCreatureSpawnBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureSpawnBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureSpawnBehaviorGOC::OnAction_BreakSpawnIdle(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    NotifyBreakSpawnIdle(mgr);
  }
}

void CCreatureSpawnBehaviorGOC::OnAction_SetSpawnAnimationType(CStateManager& mgr, const CScriptMsg& msg,
                                                               const SLdrIntActionPayload& payload) {
  SetAnimationType(payload.x8_);
}

CCreatureSpawnBehaviorGOC::CCreatureSpawnBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mPhysicsId(kInvalidUniqueId)
, mFSMControllerId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mSpawnJumpWaypoint(kInvalidUniqueId)
, x74_(0)
, mAnimationType(Properties< SLdrCreatureSpawnBehavior >().x10_)
, mSpawning(false)
, mPlayAnimation(Properties< SLdrCreatureSpawnBehavior >().x20_)
, mIdleBroken(false)
, mSpawned(false) {}

void CCreatureSpawnBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mSpawning = false;
  mAnimationType = Properties< SLdrCreatureSpawnBehavior >().x10_;
  mPlayAnimation = Properties< SLdrCreatureSpawnBehavior >().x20_;
  mIdleBroken = false;
  mSpawned = false;
}

void CCreatureSpawnBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ShouldPlaySpawnAnimation"), {this, &CCreatureSpawnBehaviorGOC::ShouldPlaySpawnAnimation}},
      {FSM_NAME("SpawnHasInitialDelay"), {this, &CCreatureSpawnBehaviorGOC::SpawnHasInitialDelay}},
      {FSM_NAME("SpawnShouldFacePlayer"), {this, &CCreatureSpawnBehaviorGOC::SpawnShouldFacePlayer}},
      {FSM_NAME("SpawnUsesExternalEvent"), {this, &CCreatureSpawnBehaviorGOC::SpawnUsesExternalEvent}},
      {FSM_NAME("SpawnExternalEventFired"), {this, &CCreatureSpawnBehaviorGOC::SpawnExternalEventFired}},
      {FSM_NAME("SpawnShouldSpawnJump"), {this, &CCreatureSpawnBehaviorGOC::ShouldSpawnJump}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("SpawnSetInitialDelay"), {this, &CCreatureSpawnBehaviorGOC::SpawnSetInitialDelay}},
      {FSM_NAME("SpawnFacePlayer"), {this, &CCreatureSpawnBehaviorGOC::SpawnFacePlayer}},
      {FSM_NAME("SpawnStarted"), {this, &CCreatureSpawnBehaviorGOC::SpawnStarted}},
      {FSM_NAME("SpawnEnded"), {this, &CCreatureSpawnBehaviorGOC::SpawnEnded}},
      {FSM_NAME("SpawnPrepareSpawnJump"), {this, &CCreatureSpawnBehaviorGOC::PrepareSpawnJump}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("Spawn"), {this, &CCreatureSpawnBehaviorGOC::Spawn}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

bool CCreatureSpawnBehaviorGOC::ShouldPlaySpawnAnimation(CStateManager& mgr, const CFSMProperties& properties) const {
  return mPlayAnimation;
}

bool CCreatureSpawnBehaviorGOC::SpawnHasInitialDelay(CStateManager& mgr, const CFSMProperties& properties) const {
  return Properties< SLdrCreatureSpawnBehavior >().mInitialDelay > 0.f ||
         Properties< SLdrCreatureSpawnBehavior >().mInitialDelayVariance > 0.f;
}

bool CCreatureSpawnBehaviorGOC::SpawnShouldFacePlayer(CStateManager& mgr, const CFSMProperties& properties) const {
  return Properties< SLdrCreatureSpawnBehavior >().x21_;
}

bool CCreatureSpawnBehaviorGOC::SpawnUsesExternalEvent(CStateManager& mgr, const CFSMProperties& properties) const {
  return Properties< SLdrCreatureSpawnBehavior >().x22_;
}

bool CCreatureSpawnBehaviorGOC::SpawnExternalEventFired(CStateManager& mgr, const CFSMProperties& properties) const {
  return mIdleBroken;
}

bool CCreatureSpawnBehaviorGOC::ShouldSpawnJump(CStateManager& mgr, const CFSMProperties& properties) const {
  return Properties< SLdrCreatureSpawnBehavior >().x23_;
}

void CCreatureSpawnBehaviorGOC::SpawnSetInitialDelay(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const SLdrCreatureSpawnBehavior& data = Properties< SLdrCreatureSpawnBehavior >();
  SetFSMDelay(mgr, EntityGOC()->GetArea()->Random().RangeDelta(data.mInitialDelay, data.mInitialDelayVariance));
}

void CCreatureSpawnBehaviorGOC::SpawnFacePlayer(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  CCreatureMovementGOC* const movement = MovementGOC(mgr);
  if (movement == nullptr) {
    return;
  }
  const rstl::optional_object< CVector3f > player = NPlayerUtils::GetPlayerPosition(mgr);
  if (player.valid()) {
    const CTransform4f& xf = EntityGOC()->Placement().mTransform;
    const CVector3f position = xf.GetTranslation();
    const CUnitVector3f up(movement->UsesWorldUp() ? CVector3f(0.f, 1.f, 0.f) : xf.GetColumn(1));
    const CPlane ground(up, CVector3f::Dot(up, position));
    CTransform4f facing = CTransform4f::LookAt(position, ground.GetClosestPoint(*player), up, 1.9073486e-06f);
    facing.SetUp(up);
    facing.SetTranslation(position);
    movement->Teleport(mgr, facing, CPhysicsObject::ERetainPrevious(1));
  }
}

void CCreatureSpawnBehaviorGOC::SpawnStarted(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  QueueScriptMsgs(skSE_SpawnStarted, mgr);
}

void CCreatureSpawnBehaviorGOC::SpawnEnded(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  QueueScriptMsgs(skSE_SpawnEnded, mgr);
}

void CCreatureSpawnBehaviorGOC::PrepareSpawnJump(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  CVector3f target(0.f, 0.f, 0.f);
  if (HasSpawnJumpWaypoint(mgr.GetObjectManager())) {
    rstl::vector< TUniqueId > points;
    FindLinkedObjects_if(mgr.GetObjectManager(), skSL_SpawnJump, NEntityUtils::CIsActiveEntityPredicate(), points);
    if (!points.empty()) {
      const int index = mgr.GetScriptMsgsAllowed() ? EntityGOC()->GetArea()->Random().RangeI(0, points.size() - 1) : 0;
      if (const CEntityGOC* const point = FindEntity(mgr, points[index])) {
        target = point->Placement().mTranslation;
      }
    }
  } else if (mSpawnJumpWaypoint == kInvalidUniqueId) {
    const SLdrMinMaxDouble& distance = Properties< SLdrCreatureSpawnBehavior >().mMinMaxDouble;
    const CTransform4f& xf = EntityGOC()->Placement().mTransform;
    const CVector3f position = xf.GetTranslation();
    const float range = EntityGOC()->GetArea()->Random().RangeF(distance.mMin, distance.mMax);
    target = position + CVector3f(range * xf.Get(0, 2), 0.f, range * xf.Get(2, 2));
  } else if (const CEntityGOC* const point = FindEntity(mgr, mSpawnJumpWaypoint)) {
    target = point->Placement().mTranslation;
  }
  const float height = Properties< SLdrCreatureSpawnBehavior >().mJumpHeight;
  const CJumpParameters parameters(height, PhysicsGOC(mgr)->GetGravitationalAcceleration());
  AnimControllerGOC(mgr)->AnimationController().JumpState().RequestJump(CAnimCtrlState_Jump::CJumpData(
      target, parameters, CAnimCtrlState_Jump::kJS_Launch, CAnimCtrlState_Jump::kJF_TakeOff));
}

void CCreatureSpawnBehaviorGOC::Spawn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                      float dt) {
  if (msg == kFSM_Activate) {
    mSpawning = true;
    NotifySpawnStatusChange(mgr);
  } else if (msg == kFSM_Deactivate) {
    mSpawned = true;
    mSpawning = false;
    NotifySpawnStatusChange(mgr);
  }
}

void CCreatureSpawnBehaviorGOC::SetFSMDelay(CStateManager& mgr, float delay) {
  FsmControllerGOC(mgr)->Controller().StateMachine().SetFixedDelay(delay);
}

CCreatureMovementGOC* CCreatureSpawnBehaviorGOC::MovementGOC(CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToPtr(mgr.ObjectManager().ComponentById(mMovementId));
}

void CCreatureSpawnBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponentIds(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  CacheOptionalComponentIds(mgr);
  FsmControllerGOC(mgr)->ConnectConnectFSM({this, &CCreatureSpawnBehaviorGOC::ConnectFSM},
                                           CFSMControllerGOC::EConnectFSMPriority(1));
  const CEntityGOC& entity = *EntityGOC();
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureSpawnBehaviorGOC::Reset});
  }
  ConnectBreakSpawnIdle({this, &CCreatureSpawnBehaviorGOC::BreakSpawnIdle});
  if (CCreatureActionBroadcasterGOC* const broadcaster =
          FindComponent< CCreatureActionBroadcasterGOC >(mgr, entity, kGOC_CreatureActionBroadcaster)) {
    broadcaster->ConnectCreatureActionListen({this, &CCreatureSpawnBehaviorGOC::HandleOtherCreatureAction});
  }
}

bool CCreatureSpawnBehaviorGOC::CacheRequiredComponentIds(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (const CGameObjectComponent* const animation =
          FindComponent< CGameObjectComponent >(mgr, entity, kGOC_AnimationController)) {
    mAnimationControllerId = animation->GetUniqueId();
    if (const CGameObjectComponent* const physics =
            FindComponent< CGameObjectComponent >(mgr, entity, kGOC_DynamicActorCollision)) {
      mPhysicsId = physics->GetUniqueId();
      if (const CGameObjectComponent* const controller =
              FindComponent< CGameObjectComponent >(mgr, entity, kGOC_FSMController)) {
        mFSMControllerId = controller->GetUniqueId();
        return true;
      }
    }
  }
  return false;
}

void CCreatureSpawnBehaviorGOC::CacheOptionalComponentIds(CStateManager& mgr) {
  if (const CGameObjectComponent* const movement =
          FindComponent< CGameObjectComponent >(mgr, *EntityGOC(), kGOC_CreatureMovement)) {
    mMovementId = movement->GetUniqueId();
  }
}

CFSMControllerGOC* CCreatureSpawnBehaviorGOC::FsmControllerGOC(CStateManager& mgr) const {
  return CFSMControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mFSMControllerId));
}

void CCreatureSpawnBehaviorGOC::ConnectBreakSpawnIdle(const TBreakSpawnIdleCallback& callback) {
  rstl::reserve_more(mBreakSpawnIdle, 1);
  mBreakSpawnIdle.push_back(callback);
}

void CCreatureSpawnBehaviorGOC::BreakSpawnIdle(CStateManager& mgr) {
  mIdleBroken = 1;
}

void CCreatureSpawnBehaviorGOC::HandleOtherCreatureAction(CStateManager& mgr, const TUniqueId id,
                                                          const NCreature::EBroadcastAction action) {
  if (action == NCreature::EBroadcastAction(0)) {
    NotifyBreakSpawnIdle(mgr);
  }
}

NGeneration::EResetResult CCreatureSpawnBehaviorGOC::ResetForGeneration(CStateManager& mgr,
                                                                        const NGeneration::SGenerateOptions& options) {
  if (CacheRequiredComponentIds(mgr)) {
    CacheOptionalComponentIds(mgr);
    Reset(mgr, NResetObject::SResetContext(0));
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

CDynamicActorCollisionGOC* CCreatureSpawnBehaviorGOC::PhysicsGOC(CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPhysicsId));
}

CAnimationControllerGOC* CCreatureSpawnBehaviorGOC::AnimControllerGOC(CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAnimationControllerId));
}

void CCreatureSpawnBehaviorGOC::ConnectOnSpawnStatusChange(const TOnSpawnStatusChangeCallback& callback) {
  rstl::reserve_more(mSpawnStatusChanged, 1);
  mSpawnStatusChanged.push_back(callback);
}

void CCreatureSpawnBehaviorGOC::NotifySpawnStatusChange(CStateManager& mgr) {
  for (const TFunctorR< void, CStateManager& >& callback : mSpawnStatusChanged) {
    callback(mgr);
  }
}

void CCreatureSpawnBehaviorGOC::SetAnimationType(int arg) {
  mAnimationType = arg;
  mPlayAnimation = 1;
}

void CCreatureSpawnBehaviorGOC::NotifyBreakSpawnIdle(CStateManager& mgr) {
  for (const TFunctorR< void, CStateManager& >& callback : mBreakSpawnIdle) {
    callback(mgr);
  }
}

bool CCreatureSpawnBehaviorGOC::HasSpawnJumpWaypoint(const CStateManagerObject& objects) const {
  return HasLinkedObject_if(objects, skSL_SpawnJump, NEntityUtils::CIsActiveEntityPredicate());
}

CCreatureSpawnBehaviorGOC::~CCreatureSpawnBehaviorGOC() {}

COMPONENT_CONSTRUCT(CCreatureSpawnBehaviorGOC)
COMPONENT_SIZE(CCreatureSpawnBehaviorGOC)
