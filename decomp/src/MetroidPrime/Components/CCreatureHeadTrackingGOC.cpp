#include "MetroidPrime/Components/CCreatureHeadTrackingGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureHeadTracking.hpp"
#include "rstl/algorithm.hpp"

static const int kUE_DisableHeadTracking = 0x4e43; // the name is a guess

COMPONENT_CASTS_SOURCE(CCreatureHeadTrackingGOC, 0xdb0310b9)

COMPONENT_TYPE_SOURCE(CCreatureHeadTrackingGOC, 0xdb0310b9)

void CCreatureHeadTrackingGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x5bc59756:
    OnAction_SetHeadTrackingEnabled(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  }
}

void CCreatureHeadTrackingGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureHeadTrackingGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureHeadTrackingGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CCreatureHeadTrackingGOC::OnAction_SetHeadTrackingEnabled(CStateManager& mgr, const CScriptMsg& msg,
                                                               const SLdrBoolActionPayload& payload) {
  mHeadTracking.SetXF6(payload.x8_);
}

CCreatureHeadTrackingGOC::CCreatureHeadTrackingGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureHeadTrackingGOC::Think) {
  mGetTargetFunctors.reserve(1);
}

void CCreatureHeadTrackingGOC::Think(CStateManager& mgr, float dt) {
  mHeadTracking.Update(mgr, dt, GetHeadTrackingTarget(mgr));
}

CCreatureHeadTrackingGOC::~CCreatureHeadTrackingGOC() {}

void CCreatureHeadTrackingGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureHeadTrackingGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureHeadTrackingGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

void CCreatureHeadTrackingGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mHeadTracking.Reset();
}

void CCreatureHeadTrackingGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("EnableHeadTracking"), {this, &CCreatureHeadTrackingGOC::EnableHeadTracking}},
      {FSM_NAME("DisableHeadTracking"), {this, &CCreatureHeadTrackingGOC::DisableHeadTracking}},
      {FSM_NAME("DisableHeadTrackingImmediately"), {this, &CCreatureHeadTrackingGOC::DisableHeadTrackingImmediately}},
      {FSM_NAME("ResetHeadTracking"), {this, &CCreatureHeadTrackingGOC::ResetHeadTracking}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureHeadTrackingGOC::EnableHeadTracking(CStateManager& mgr, const CFSMProperties& properties,
                                                  const float dt) {
  mHeadTracking.EnableHeadTracking();
}

void CCreatureHeadTrackingGOC::DisableHeadTracking(CStateManager& mgr, const CFSMProperties& properties,
                                                   const float dt) {
  mHeadTracking.DisableHeadTracking();
}

void CCreatureHeadTrackingGOC::DisableHeadTrackingImmediately(CStateManager& mgr, const CFSMProperties& properties,
                                                              const float dt) {
  mHeadTracking.DisableHeadTrackingImmediately();
}

void CCreatureHeadTrackingGOC::ResetHeadTracking(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  mHeadTracking.ResetHeadTracking();
}

NGeneration::EResetResult CCreatureHeadTrackingGOC::ResetForGeneration(CStateManager& mgr,
                                                                       const NGeneration::SGenerateOptions& options) {
  mHeadTracking.Reset();
  return NGeneration::EResetResult(0);
}

void CCreatureHeadTrackingGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CAnimationControllerGOC* const controller =
      FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kGOC_AnimationController);
  if (controller == nullptr) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
  mHeadTracking.Init(*EntityGOC(), *controller->GetProxy(), CPASAnimParmData(0x79c517ef),
                     Properties< SLdrCreatureHeadTracking >().mHeadTrackingSetup);
  controller->UserEventRouter().AddHandler(kUE_DisableHeadTracking,
                                           {this, &CCreatureHeadTrackingGOC::HandleDisableHeadTracking});
}

void CCreatureHeadTrackingGOC::HandleDisableHeadTracking(CStateManager& mgr, const CAnimUserNotify& notify) {
  mHeadTracking.SetXF5(notify.GetValue() == 2);
}

void CCreatureHeadTrackingGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  rstl::sort(mGetTargetFunctors.begin(), mGetTargetFunctors.end());
}

const CEntityGOC* CCreatureHeadTrackingGOC::GetHeadTrackingTarget(const CStateManager& mgr) const {
  for (const CSortedFunctor< TGetTargetFunctor >& functor : mGetTargetFunctors) {
    if (const CEntityGOC* const target = functor.GetFunctor()(mgr)) {
      return target;
    }
  }
  return nullptr;
}

void CCreatureHeadTrackingGOC::ConnectAllowHeadTracking(
    const TFunctorR< const bool, const CStateManager&, const TUniqueId >& callback) {
  mHeadTracking.ConnectAllowHeadTracking(callback);
}

void CCreatureHeadTrackingGOC::ConnectGetHeadTrackingTarget(const TGetTargetFunctor& callback,
                                                            EGetHeadTrackingTargetPriority priority) {
  mGetTargetFunctors.push_back(CSortedFunctor< TGetTargetFunctor >(priority, callback));
}

rstl::optional_object< CTransform4f > CCreatureHeadTrackingGOC::GetHeadTransform() const {
  return mHeadTracking.GetHeadTransform();
}

COMPONENT_CONSTRUCT(CCreatureHeadTrackingGOC)
COMPONENT_SIZE(CCreatureHeadTrackingGOC)
