#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCreatureInteractionAdapter.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Components/CActorInteractionGOC.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCollisionLogicGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CScorableTargetGOC.hpp"
#include "MetroidPrime/Components/CTouchGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositioning.hpp"

COMPONENT_CASTS_SOURCE(CCreatureBaseGOC, 0x986ad9ea)

COMPONENT_TYPE_SOURCE(CCreatureBaseGOC, 0x986ad9ea)

void CCreatureBaseGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureBaseGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCreatureBaseGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_Creatures)->RemoveObject(*this);
  EntityGOC()->ClearIsCreature();
  mScriptEventSignal.DisconnectAll();
}

CCreatureBaseGOC::CCreatureBaseGOC(SGOComponentInfo& info)
: ICreatureGOC(info)
, mCollisionRadius(1.f) {}

CCreatureBaseGOC::~CCreatureBaseGOC() {}

void CCreatureBaseGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mAnimRemapper.Initialize(*EntityGOC());
}

void CCreatureBaseGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  EntityGOC()->SetIsCreature();
  ConfigureCreatureInteractionAdapter(mgr);
  ConfigureAnimationRemapper(mgr);
  CachePhysicalRadius(mgr);
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    ConnectFSM(controller->Controller().StateMachine());
  }
}

void CCreatureBaseGOC::ConfigureCreatureInteractionAdapter(CStateManager& mgr) {
  CEntityGOC& entity = *EntityGOC();
  if (CActorInteractionGOC* const interaction =
          FindComponent< CActorInteractionGOC >(mgr, entity, kGOC_ActorInteraction)) {
    CDynamicActorCollisionGOC* const collision =
        FindComponent< CDynamicActorCollisionGOC >(mgr, entity, kGOC_DynamicActorCollision);
    CCollisionLogicGOC* const logic = FindComponent< CCollisionLogicGOC >(mgr, entity, kGOC_CollisionLogic);
    CCreatureRulesGOC* const rules = FindComponent< CCreatureRulesGOC >(mgr, entity, kGOC_CreatureRules);
    CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, entity, kGOC_CreatureHealth);
    if (collision != nullptr && logic != nullptr && rules != nullptr && health != nullptr) {
      interaction->Configure(
          rstl::make_ncrc_ptr< CCreatureInteractionAdapter >(entity, *collision, *logic, *rules, *health));
    }
  }
}

void CCreatureBaseGOC::ConfigureAnimationRemapper(CStateManager& mgr) {
  if (CAnimationControllerGOC* const controller =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController)) {
    controller->SetAnimationRemapper({&mAnimRemapper, &CCreatureAnimRemapper::RemapParameters});
  }
}

void CCreatureBaseGOC::CachePhysicalRadius(CStateManager& mgr) {
  CEntityGOC& entity = *EntityGOC();
  if (const CCreaturePositioningGOC* const positioning =
          FindComponent< CCreaturePositioningGOC >(mgr, entity, kGOC_CreaturePositioning)) {
    mCollisionRadius = positioning->GetProperties().mCollisionRadius;
  } else if (const CScorableTargetGOC* const target =
                 FindComponent< CScorableTargetGOC >(mgr, entity, kGOC_ScorableTarget)) {
    mCollisionRadius = target->GetPhysicalRadius(mgr);
  } else if (const CTouchGOC* const touch = FindComponent< CTouchGOC >(mgr, entity, kGOC_Touch)) {
    const CAABox bounds = touch->GetTouchBounds(mgr);
    const CVector3f size = bounds.GetMaxPoint() - bounds.GetMinPoint();
    const float radius = CMath::FastMax(size.GetX(), size.GetZ()) * 0.5f;
    if (!(__builtin_fabsf(radius) < 1e-5f)) {
      mCollisionRadius = radius;
    }
  }
}

void CCreatureBaseGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ShouldBeInCinematicIdle"), {this, &CCreatureBaseGOC::ShouldBeInCinematicIdle}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
}

void CCreatureBaseGOC::SetFunctorsActive(CStateManager& mgr, bool active) {}

void CCreatureBaseGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_Creatures)
        ->AddObject(mgr.ObjectManager(), *this, NGameObjectList::kU_AlsoRemove);
  }
}

void CCreatureBaseGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* const list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_Creatures);
  if (active) {
    list->UpdateObjectInList(mgr.ObjectManager(), *this, NGameObjectList::kU_OnlyAdd);
  } else {
    list->RemoveObject(*this);
  }
}

NGeneration::EResetResult CCreatureBaseGOC::ResetForGeneration(CStateManager& mgr,
                                                               const NGeneration::SGenerateOptions& options) {
  mAnimRemapper.ResetForGeneration(mgr);
  mAnimRemapper.Initialize(*EntityGOC());
  ConfigureAnimationRemapper(mgr);
  CachePhysicalRadius(mgr);
  return NGeneration::EResetResult(0);
}

void CCreatureBaseGOC::ConnectScriptEventCallback(TScriptEventSignal::slot& slot) {
  mScriptEventSignal.Connect(slot);
}

void CCreatureBaseGOC::NotifyScriptEvent(NScriptMsg::EScriptEvent event, CStateManager& mgr) {
  NotifyScriptEvent(event, mgr, rstl::rc_ptr< const SLdrActionPayload >());
}

void CCreatureBaseGOC::NotifyScriptEvent(NScriptMsg::EScriptEvent event, CStateManager& mgr,
                                         const rstl::rc_ptr< const SLdrActionPayload >& payload) {
  mScriptEventSignal.Emit(mgr, event, *EntityGOC(), payload);
}

bool CCreatureBaseGOC::ShouldBeInCinematicIdle(CStateManager& mgr, const CFSMProperties& properties) const {
  const CCameraManager* const cameras = mgr.DisplayManager()->GetCameraManager();
  return cameras->IsInCinematicCamera() && cameras->GetCinematicCamera()->GetSettings().x74_;
}

COMPONENT_CONSTRUCT(CCreatureBaseGOC)
COMPONENT_SIZE(CCreatureBaseGOC)
