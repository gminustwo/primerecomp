#include "MetroidPrime/Components/CCreatureFallBehaviorGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CAnimationMovementHandler.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CJumpCalculations.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureScriptedJumpBehaviorGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureFallBehavior.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

static const CAnimCtrlState_Jump::EJumpState skInitialJumpStates[] = {
    CAnimCtrlState_Jump::kJS_Launch, CAnimCtrlState_Jump::kJS_Arc, CAnimCtrlState_Jump::kJS_Loop,
    CAnimCtrlState_Jump::kJS_Land, CAnimCtrlState_Jump::kJS_4};

COMPONENT_CASTS_SOURCE(CCreatureFallBehaviorGOC, 0x1b1ebdd)

CCreatureFallBehaviorGOC::CCreatureFallBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mBeforeThinkSlot(*this, &CCreatureFallBehaviorGOC::BeforeThink)
, mPhysicsId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mHealthId(kInvalidUniqueId)
, mLiquidInhabitantId(kInvalidUniqueId)
, mScriptedJumpId(kInvalidUniqueId)
, mCheckingFall(false)
, mInitialJumpState(CAnimCtrlState_Jump::kJS_Loop)
, mLandLocomotionState(NCreaturePasDefs::ELandLocomotionState(1))
, mFalling(false)
, mHasLandLocomotion(false) {}

COMPONENT_TYPE_SOURCE(CCreatureFallBehaviorGOC, 0x1b1ebdd)

void CCreatureFallBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureFallBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CCreatureFallBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CCreatureFallBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mBeforeThinkSlot.Disconnect();
}

void CCreatureFallBehaviorGOC::BeforeThink(CStateManager& mgr, float dt) {
  CheckFallDeath(mgr);
}

CCreatureFallBehaviorGOC::~CCreatureFallBehaviorGOC() {}

void CCreatureFallBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  CacheOptionalComponents();
  const CChar& character = GetAnimationControllerGOC(mgr)->GetProxy()->GetController().GetChar();
  const CPASAnimParmData parameters(0x325abcef, CPASAnimParm::FromEnum(1), CPASAnimParm::FromEnum(1),
                                    CPASAnimParm::FromEnum(2));
  mHasLandLocomotion = character.FindFirstPASAnimation(parameters, 100.f).second != -1;
  const CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureFallBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureFallBehaviorGOC::Reset});
  }
  const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr))
      ->ConnectMovementContextChanged({this, &CCreatureFallBehaviorGOC::MovementContextChanged});
}

bool CCreatureFallBehaviorGOC::CacheRequiredComponents() {
  mPhysicsId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  return mPhysicsId != kInvalidUniqueId && mAnimationControllerId != kInvalidUniqueId &&
         mMovementId != kInvalidUniqueId;
}

void CCreatureFallBehaviorGOC::CacheOptionalComponents() {
  mHealthId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureHealth));
  mLiquidInhabitantId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_LiquidInhabitant));
  mScriptedJumpId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureScriptedJumpBehavior));
}

const CAnimationControllerGOC* CCreatureFallBehaviorGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

void CCreatureFallBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsJumping"), {this, &CCreatureFallBehaviorGOC::IsJumping}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Fall"), {this, &CCreatureFallBehaviorGOC::Fall}},
      {FSM_NAME("MasterSlaveFall"), {this, &CCreatureFallBehaviorGOC::MasterSlaveFall}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Fall_SetInitialJumpState"), {this, &CCreatureFallBehaviorGOC::SetInitialJumpState}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureFallBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mFalling = false;
  mCheckingFall = false;
  mInitialJumpState = CAnimCtrlState_Jump::kJS_Loop;
  mLandLocomotionState = NCreaturePasDefs::ELandLocomotionState(1);
}

void CCreatureFallBehaviorGOC::MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement,
                                                      const NActorMovement::EContext context) {
  if (context == NActorMovement::kC_Unknown0) {
    CalculateLandLocomotionState(mgr);
    if (mFalling && mLandLocomotionState == 1) {
      EnableAnimationMovement(mgr);
      movement.Stop(mgr);
    }
    CheckFallDeath(mgr);
  }
}

void CCreatureFallBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  rstl::sort(mCalculateLandLocomotionState.begin(), mCalculateLandLocomotionState.end());
}

NGeneration::EResetResult CCreatureFallBehaviorGOC::ResetForGeneration(CStateManager& mgr,
                                                                       const NGeneration::SGenerateOptions& options) {
  if (CacheRequiredComponents()) {
    CacheOptionalComponents();
    Reset(mgr, NResetObject::SResetContext(0));
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

const CDynamicActorCollisionGOC* CCreatureFallBehaviorGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId));
}

const CCreatureMovementGOC* CCreatureFallBehaviorGOC::GetCreatureMovementGOC(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId));
}

const CCreatureHealthGOC* CCreatureFallBehaviorGOC::GetCreatureHealthGOC(const CStateManager& mgr) const {
  return CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHealthId));
}

const CLiquidInhabitantGOC* CCreatureFallBehaviorGOC::GetLiquidInhabitantGOC(const CStateManager& mgr) const {
  return CLiquidInhabitantGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLiquidInhabitantId));
}

const CCreatureScriptedJumpBehaviorGOC* CCreatureFallBehaviorGOC::GetScriptedJumpGOC(const CStateManager& mgr) const {
  return CCreatureScriptedJumpBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mScriptedJumpId));
}

bool CCreatureFallBehaviorGOC::IsJumping(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsJumping(mgr);
}

bool CCreatureFallBehaviorGOC::IsJumping(const CStateManager& mgr) const {
  if (GetAnimationControllerGOC(mgr)->GetProxy()->GetController().GetJumpState().IsJumping() ||
      GetAnimationControllerGOC(mgr)->GetProxy()->GetController().GetParkourJumpState().IsJumping()) {
    return true;
  }
  const CCreatureScriptedJumpBehaviorGOC* const jump = GetScriptedJumpGOC(mgr);
  return jump != nullptr && jump->IsJumping();
}

void CCreatureFallBehaviorGOC::Fall(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  ProcessFallState(mgr, msg);
  GetAnimationControllerGOC(mgr)->GetProxy()->JumpAnimation(mgr, msg, properties, dt);
}

void CCreatureFallBehaviorGOC::MasterSlaveFall(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                               float dt) {
  ProcessFallState(mgr, msg);
  GetAnimationControllerGOC(mgr)->GetProxy()->MasterSlaveJumpAnimation(mgr, msg, properties, dt);
}

void CCreatureFallBehaviorGOC::SetInitialJumpState(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    mInitialJumpState = skInitialJumpStates[data->mParameter.GetValue()];
  }
}

void CCreatureFallBehaviorGOC::CheckFallDeath(CStateManager& mgr) {
  if (!Properties< SLdrCreatureFallBehavior >().x14_ && !Properties< SLdrCreatureFallBehavior >().x15_) {
    return;
  }
  CCreatureHealthGOC* const health = const_cast< CCreatureHealthGOC* >(GetCreatureHealthGOC(mgr));
  if (health == nullptr) {
    return;
  }
  const CCreatureMovementGOC* const movement = GetCreatureMovementGOC(mgr);
  if (!mCheckingFall) {
    if (movement->GetMovementContext() == NActorMovement::kC_Unknown1) {
      mFallStart = EntityGOC()->Placement().mTranslation;
      mCheckingFall = true;
    }
    return;
  }
  const float distance = mFallStart.GetY() - EntityGOC()->Placement().mTranslation.GetY();
  if (Properties< SLdrCreatureFallBehavior >().x15_ && !health->IsDead() &&
      distance > Properties< SLdrCreatureFallBehavior >().x10_) {
    health->InstantKill(mgr);
    return;
  }
  if (movement->GetMovementContext() == NActorMovement::kC_Unknown0) {
    if (Properties< SLdrCreatureFallBehavior >().x14_ && !health->IsDead() && !health->IsDying() &&
        distance > Properties< SLdrCreatureFallBehavior >().xc_) {
      health->SetHealth(mgr, 0.f, false);
      health->UpdateIsDead();
    }
    mCheckingFall = false;
  }
}

void CCreatureFallBehaviorGOC::CalculateLandLocomotionState(CStateManager& mgr) {
  mLandLocomotionState = NCreaturePasDefs::ELandLocomotionState(1);
  if (mHasLandLocomotion) {
    for (const CSortedFunctor< TCalculateLandLocomotionStateCallback >& callback : mCalculateLandLocomotionState) {
      if (callback.GetFunctor()(mgr, mLandLocomotionState) == NCommonFunctors::EUpdateResult(1)) {
        break;
      }
    }
  }
}

void CCreatureFallBehaviorGOC::EnableAnimationMovement(CStateManager& mgr) {
  const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))
      ->MovementHandler()
      .SetFlags(CAnimationMovementHandler::TMovementFlags(0));
}

void CCreatureFallBehaviorGOC::ProcessFallState(CStateManager& mgr, EFSMStateMsg msg) {
  switch (msg) {
  case kFSM_Activate: {
    CCreatureMovementGOC* const movement = const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr));
    movement->SetGravityEnabled(mgr, true);
    movement->SetMovementContext(mgr, NActorMovement::kC_Unknown1);
    const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))
        ->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
    mFalling = true;
    DisableAnimationMovement(mgr);
    IssueFallRequest(mgr);
    break;
  }
  case kFSM_Update: {
    const CLiquidInhabitantGOC* const liquid = GetLiquidInhabitantGOC(mgr);
    if (liquid != nullptr && liquid->IsInLiquid()) {
      if (CPhysicsObject* const physics =
              const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->PhysicsObject(mgr)) {
        physics->State().AddImpulse(-GetCreatureMovementGOC(mgr)->GetVelocityWR(mgr) *
                                    Properties< SLdrCreatureFallBehavior >().mLiquidDrag);
      }
    }
    break;
  }
  case kFSM_Deactivate:
    EnableAnimationMovement(mgr);
    mFalling = false;
    mInitialJumpState = CAnimCtrlState_Jump::kJS_Loop;
    break;
  }
}

void CCreatureFallBehaviorGOC::DisableAnimationMovement(CStateManager& mgr) {
  const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))
      ->MovementHandler()
      .SetFlags(CAnimationMovementHandler::TMovementFlags(1));
}

void CCreatureFallBehaviorGOC::IssueFallRequest(CStateManager& mgr) {
  const CAnimCtrlState_Jump::CJumpData data(EntityGOC()->Placement().mTranslation + CVector3f(0.f, 1.f, 0.f),
                                            CJumpParameters(), mInitialJumpState, 0);
  const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))
      ->AnimationController()
      .JumpState()
      .RequestJump(data);
}

void CCreatureFallBehaviorGOC::ConnectCalculateLandLocomotionStateFunctor(
    const TCalculateLandLocomotionStateCallback& callback, ECalculateLandLocomotionStatePriority priority) {
  rstl::reserve_more(mCalculateLandLocomotionState, 1);
  mCalculateLandLocomotionState.push_back(CSortedFunctor< TCalculateLandLocomotionStateCallback >(priority, callback));
}

COMPONENT_CONSTRUCT(CCreatureFallBehaviorGOC)
COMPONENT_SIZE(CCreatureFallBehaviorGOC)
