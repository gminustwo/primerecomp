#include "MetroidPrime/Components/CCreatureSplineFollowBehaviorGOC.hpp"

#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NGameSpline.hpp"

static const NScriptMsg::EScriptLink skSL_Path = {0x845e1703}; // guess
static const uint kNoPath = uint(-1);

COMPONENT_CASTS_SOURCE(CCreatureSplineFollowBehaviorGOC, 0xfb26fd7d)

CCreatureSplineFollowBehaviorGOC::CCreatureSplineFollowBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mPathId(kNoPath) {}

CCreatureSplineFollowBehaviorGOC::~CCreatureSplineFollowBehaviorGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureSplineFollowBehaviorGOC, 0xfb26fd7d)

void CCreatureSplineFollowBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CCreatureSplineFollowBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureSplineFollowBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureSplineFollowBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  ConnectCreatureFunctors(mgr);
}

void CCreatureSplineFollowBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureSplineFollowBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureSplineFollowBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CAnimationControllerGOC* const animation =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController)) {
    animation->ConnectGetAnimationFacing({this, &CCreatureSplineFollowBehaviorGOC::GetFacingForMirroredAnims});
  }
}

void CCreatureSplineFollowBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  mPathId = FindLinkedObject(mgr.GetObjectManager(), skSL_Path);
}

void CCreatureSplineFollowBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mPathId = TUniqueId(kNoPath);
}

void CCreatureSplineFollowBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("SplineFollow_ShouldTurn"), {this, &CCreatureSplineFollowBehaviorGOC::ShouldTurn}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("SplineFollow_UpdatePosition"), {this, &CCreatureSplineFollowBehaviorGOC::UpdatePosition}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

const NAnimationController::EAnimationFacing
CCreatureSplineFollowBehaviorGOC::GetFacingForMirroredAnims(const CStateManager& mgr) {
  return NAnimationController::EAnimationFacing(-1);
}

bool CCreatureSplineFollowBehaviorGOC::ShouldTurn(CStateManager& mgr, const CFSMProperties& properties) const {
  const CGameObjectComponent* const path = mgr.GetObjectManager().GetComponentById(mPathId);
  if (path != nullptr && path->EntityGOC() != nullptr) {
    const CPathControlGOC* const control =
        static_cast< const CPathControlGOC* >(mgr.GetObjectManager().GetComponentById(
            path->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathControl))));
    if (control != nullptr) {
      const CMotionSpline& spline = control->GetSpline();
      const float length = NGameSpline::find_length_matching_position(spline, EntityGOC()->Placement().mTranslation,
                                                                      spline.GetLength() * 0.5f);
      if (length <= 0.f || length >= spline.GetLength()) {
        return true;
      }
    }
  }
  return false;
}

void CCreatureSplineFollowBehaviorGOC::UpdatePosition(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const CGameObjectComponent* const path = mgr.GetObjectManager().GetComponentById(mPathId);
  if (path != nullptr && path->EntityGOC() != nullptr) {
    const CPathControlGOC* const control =
        static_cast< const CPathControlGOC* >(mgr.GetObjectManager().GetComponentById(
            path->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathControl))));
    if (control != nullptr) {
      const CMotionSpline& spline = control->GetSpline();
      const float length = NGameSpline::find_length_matching_position(spline, EntityGOC()->Placement().mTranslation,
                                                                      spline.GetLength() * 0.5f);
      if (CDynamicActorCollisionGOC* const collision =
              FindComponent< CDynamicActorCollisionGOC >(mgr, *EntityGOC(), kGOC_DynamicActorCollision)) {
        if (CPhysicsObject* const physics = collision->PhysicsObject(mgr)) {
          physics->TeleportObject(NGameSpline::calculate_position_at_length(spline, length),
                                  CPhysicsObject::ERetainPrevious(0));
        }
      }
    }
  }
}

COMPONENT_CONSTRUCT(CCreatureSplineFollowBehaviorGOC)
COMPONENT_SIZE(CCreatureSplineFollowBehaviorGOC)
