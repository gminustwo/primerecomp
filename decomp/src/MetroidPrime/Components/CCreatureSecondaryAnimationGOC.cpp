#include "MetroidPrime/Components/CCreatureSecondaryAnimationGOC.hpp"

#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CAnimTypes.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CCreatureAnimFSMAccessors.hpp"
#include "MetroidPrime/CCreatureAnimRemapper.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureSecondaryAnimation.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_more.hpp"

static const rstl::string skEnableSecondaryFSM(rstl::string_l("UserState.EnableSecondaryFSM")); // the name is a guess

COMPONENT_CASTS_SOURCE(CCreatureSecondaryAnimationGOC, 0x16169aea)

CCreatureSecondaryAnimationGOC::CCreatureSecondaryAnimationGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mEnableState(-1) {}

COMPONENT_TYPE_SOURCE(CCreatureSecondaryAnimationGOC, 0x16169aea)

void CCreatureSecondaryAnimationGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureSecondaryAnimationGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureSecondaryAnimationGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mController->StateMachine().ShutdownFSM(mgr);
}

CCreatureSecondaryAnimationGOC::~CCreatureSecondaryAnimationGOC() {}

void CCreatureSecondaryAnimationGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CObjectId& machine = Properties< SLdrCreatureSecondaryAnimation >().x8_;
  CRandom16& random = EntityGOC()->GetArea()->Random();
  const CObjectId& area = EntityGOC()->GetAreaAssetId();
  mController.reset(NEW CFSMController(machine, random, area, 2));
}

void CCreatureSecondaryAnimationGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  if (mAnimationControllerId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
}

bool CCreatureSecondaryAnimationGOC::CacheRequiredComponentIds(CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  return mAnimationControllerId != kInvalidUniqueId;
}

void CCreatureSecondaryAnimationGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureSecondaryAnimationGOC::Reset});
    reset->ConnectOnTeleport({this, &CCreatureSecondaryAnimationGOC::OnTeleport});
  }
  const_cast< CAnimationControllerGOC* >(GetPrimaryAnimationControllerGOC(mgr))
      ->ConnectAnimationFSMUpdateCompleted({this, &CCreatureSecondaryAnimationGOC::HandlePrimaryFSMUpdateCompleted});
}

void CCreatureSecondaryAnimationGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CEntityGOC& entity = *EntityGOC();
  IPhysicsGOC* const physics = FindComponent< CDynamicActorCollisionGOC >(mgr, entity, kGOC_DynamicActorCollision);
  const TUniqueId mountRiderId =
      entity.GetFirstComponentByInterfaceType(mgr.ObjectManager(), EComponentInterfaceType(0x5453c979));
  const rstl::ncrc_ptr< IActorAnimFSMAccessors > accessors =
      rstl::make_ncrc_ptr< CCreatureAnimFSMAccessors >(mountRiderId);
  const CAnimationControllerGOC* const primary = GetPrimaryAnimationControllerGOC(mgr);
  if (primary->RenderMethod() == nullptr || primary->RenderMethod()->Character() == nullptr) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  CChar& character = *primary->RenderMethod()->Character();
  const float playbackRate = primary->RenderMethod()->GetScriptedPlaybackRate();
  mProxy.reset(NEW CAnimationControllerProxy(entity, character, physics, mController.get(), accessors,
                                             CAnimationController::EAnimationChannel(1), 1.f, playbackRate));
  if (mProxy.get() == nullptr) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  mProxy->SetupAnimStateMachine(mProxy->GetController().StateMachineInstance());
  if (CCreatureBaseGOC* const base = FindComponent< CCreatureBaseGOC >(mgr, entity, kGOC_CreatureBase)) {
    mProxy->GetController().SetParameterDataRemapFunctor(
        {&base->GetAnimRemapper(), &CCreatureAnimRemapper::RemapParameters});
  }
  mEnableState = primary->RenderMethod()->GetCharacter()->GetNodeId(skEnableSecondaryFSM, NAnim::EAttrSpace(3));
  ConnectFSM();
  mController->InitializeStateMachine(mgr, CFSMController::EStartFSM(1));
}

void CCreatureSecondaryAnimationGOC::ConnectFSM() {
  CFiniteStateMachineInstance& machine = mController->StateMachine();
  mController->ConnectDefaultFSMUtilities(machine);
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsSecondaryFSMEnabled"), {this, &CCreatureSecondaryAnimationGOC::IsSecondaryFSMEnabled}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("StopSecondaryAnimation"), {this, &CCreatureSecondaryAnimationGOC::StopSecondaryAnimation}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  mController->Variables().ConnectToStateMachine(machine);
  NotifyConnectFSM(machine);
}

void CCreatureSecondaryAnimationGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ResetState(mgr);
}

void CCreatureSecondaryAnimationGOC::OnTeleport(CStateManager& mgr, const NResetObject::STeleportOptions& options) {
  if (options.ShouldReset()) {
    ResetState(mgr);
  }
}

void CCreatureSecondaryAnimationGOC::HandlePrimaryFSMUpdateCompleted(CStateManager& mgr, float dt) {
  mProxy->Update(mgr, dt, dt,
                 GetPrimaryAnimationControllerGOC(mgr)->GetAnimationController().GetPreviousPlaybackRate());
}

void CCreatureSecondaryAnimationGOC::ResetState(CStateManager& mgr) {
  mProxy->GetController().SetJustReset();
  mProxy->GetController().LocomotionState().FullReset();
  mController->ResetStateMachine(mgr, rstl::optional_object< CFSMController::VariableOverrides >());
}

const CAnimationControllerGOC*
CCreatureSecondaryAnimationGOC::GetPrimaryAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

void CCreatureSecondaryAnimationGOC::ConnectConnectSecondaryFSM(const TConnectSecondaryFSMCallback& callback) {
  rstl::reserve_more(mConnectFSMCallbacks, 1);
  mConnectFSMCallbacks.push_back(callback);
}

bool CCreatureSecondaryAnimationGOC::IsSecondaryFSMEnabled(CStateManager& mgr, const CFSMProperties& properties) const {
  return GetPrimaryAnimationControllerGOC(mgr)->GetProxy()->GetController().GetChar().GetPose().GetStateBit(
      mEnableState);
}

void CCreatureSecondaryAnimationGOC::StopSecondaryAnimation(CStateManager& mgr, const CFSMProperties& properties,
                                                            const float dt) {
  const CAnimationController& controller = mProxy->GetController();
  const int anim = controller.GetCurrentAnim();
  if (anim != -1 && !controller.IsAnimOver()) {
    controller.GetChar().StopAnim(CAnimStopParms(anim, CAnimStopParms::kS_1));
  }
}

void CCreatureSecondaryAnimationGOC::NotifyConnectFSM(CFiniteStateMachineInstance& machine) {
  for (const TConnectSecondaryFSMCallback& callback : mConnectFSMCallbacks) {
    callback(machine);
  }
}

COMPONENT_CONSTRUCT(CCreatureSecondaryAnimationGOC)
COMPONENT_SIZE(CCreatureSecondaryAnimationGOC)
