#include "MetroidPrime/Components/CActorVertexAnimationPhaseResponderGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorVertexAnimationPlayListGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorVertexAnimationPhaseResponder.hpp"

static const NScriptMsg::EScriptLink skPlayList = {0x38fd2119}; // the name is a guess

COMPONENT_CASTS_SOURCE(CActorVertexAnimationPhaseResponderGOC, 0x412e0d82)

COMPONENT_TYPE_SOURCE(CActorVertexAnimationPhaseResponderGOC, 0x412e0d82)

void CActorVertexAnimationPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CActorVertexAnimationPhaseResponderGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CActorVertexAnimationPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CActorVertexAnimationPhaseResponderGOC::CActorVertexAnimationPhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mThinkSlot(*this, &CActorVertexAnimationPhaseResponderGOC::Think)
, mPlayListId(kInvalidUniqueId)
, mExternallyDriven(kED_No)
, mPhase(0.f) {}

CActorVertexAnimationPhaseResponderGOC::~CActorVertexAnimationPhaseResponderGOC() {}

void CActorVertexAnimationPhaseResponderGOC::Think(CStateManager& mgr, float dt) {
  if (CActorVertexAnimationPlayListGOC* const playList =
          CActorVertexAnimationPlayListGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPlayListId))) {
    playList->SetAnimPhaseByIndex(mgr, int(Properties< SLdrActorVertexAnimationPhaseResponder >().x8_), mPhase);
  }
}

void CActorVertexAnimationPhaseResponderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mPlayListId = FindLinkedComponent(mgr.ObjectManager(), skPlayList, EComponentInterfaceType(0x75560ce3));
}

void CActorVertexAnimationPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && mExternallyDriven == kED_Yes);
}

void CActorVertexAnimationPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase,
                                                      const NScriptMsg::SOriginator& originator,
                                                      const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    mPhase = phase;
  }
}

void CActorVertexAnimationPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                                 const CDataEnumValue& tag, int index,
                                                                 const TTags& tags) {
  if (IsReallyActive() && mExternallyDriven != driven) {
    mExternallyDriven = driven;
    mThinkSlot.SetActive(driven == kED_Yes);
  }
}

void CActorVertexAnimationPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag,
                                                        const TTags& tags) {
  if (IsReallyActive()) {
    CActorVertexAnimationPhaseResponderGOC::SetPhase(mgr, 0.f, NScriptMsg::SOriginator(kInvalidUniqueId), CDataEnumValue::Invalid(), -1, tags);
  }
}

COMPONENT_CONSTRUCT(CActorVertexAnimationPhaseResponderGOC)
COMPONENT_SIZE(CActorVertexAnimationPhaseResponderGOC)
