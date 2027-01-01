#include "MetroidPrime/Components/CAnimationPlaybackRateGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/PlaybackRateHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

static const NScriptMsg::EScriptLink skTargets = {0xd63eb1bf}; // the name is a guess

COMPONENT_CASTS_SOURCE(CAnimationPlaybackRateGOC, 0xeb5b364d)

CAnimationPlaybackRateGOC::CAnimationPlaybackRateGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CAnimationPlaybackRateGOC::~CAnimationPlaybackRateGOC() {}

COMPONENT_TYPE_SOURCE(CAnimationPlaybackRateGOC, 0xeb5b364d)

COMPONENT_INTERFACE_SOURCE(CAnimationPlaybackRateGOC, 0xeb5b364d)

void CAnimationPlaybackRateGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x5e4591f1:
    OnAction_SetPlaybackRate(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

void CAnimationPlaybackRateGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimationPlaybackRateGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CAnimationPlaybackRateGOC::OnAction_SetPlaybackRate(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrRealActionPayload& payload) {
  if (HasLinkedObject(mgr.ObjectManager(), skTargets)) {
    const float rate = payload.mValue >= 0.f ? payload.mValue : 0.f;
    SetPlaybackRateOfLinkedObjects(*this, mgr, skTargets, rate);
  }
}

COMPONENT_CONSTRUCT(CAnimationPlaybackRateGOC)
COMPONENT_SIZE(CAnimationPlaybackRateGOC)
