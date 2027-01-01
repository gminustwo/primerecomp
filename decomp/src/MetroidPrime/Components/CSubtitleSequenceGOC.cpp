#include "MetroidPrime/Components/CSubtitleSequenceGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CUIRelayGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLabelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSubtitleSequence.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skRelayLink = {0x08cfdca8};
static const ELdrLabelPositionId skLabelPosition = ELdrLabelPositionId(10);
static const ELdrLabelPositionId skOtherLabelPosition = ELdrLabelPositionId(11);

COMPONENT_CASTS_SOURCE(CSubtitleSequenceGOC, 0x57ab06b5)

CSubtitleSequenceGOC::CSubtitleSequenceGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mRelayId(kInvalidUniqueId)
, mIndex(-1) {}

CSubtitleSequenceGOC::~CSubtitleSequenceGOC() {}

COMPONENT_TYPE_SOURCE(CSubtitleSequenceGOC, 0x57ab06b5)

COMPONENT_INTERFACE_SOURCE(CSubtitleSequenceGOC, 0x57ab06b5)

void CSubtitleSequenceGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x617fb0f0:
    OnAction_NextSubtitle(mgr, msg);
    break;
  case 0x9b73096f:
    OnAction_Reset(mgr, msg);
    break;
  case 0xdef8932e:
    OnAction_ClearSubtitle(mgr, msg);
    break;
  }
}

void CSubtitleSequenceGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSubtitleSequenceGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CSubtitleSequenceGOC::OnAction_NextSubtitle(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ShowSubtitle(mgr, ++mIndex);
  }
}

void CSubtitleSequenceGOC::OnAction_ClearSubtitle(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    HideSubtitle(mgr);
  }
}

void CSubtitleSequenceGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    HideSubtitle(mgr);
    mIndex = -1;
  }
}

void CSubtitleSequenceGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mRelayId = FindLinkedObject(mgr.GetObjectManager(), skRelayLink);
}

void CSubtitleSequenceGOC::ShowSubtitle(CStateManager& mgr, int i) {
  if (i >= 0 && i < Properties< SLdrSubtitleSequence >().x8_.size()) {
    if (CUIRelayGOC* relay = UIProxyRelay(mgr)) {
      SLdrLabelActionPayload payload;
      payload.mLabelPositionId = skLabelPosition;
      payload.x8_ = Properties< SLdrSubtitleSequence >().x8_[i].x0_;
      relay->ShowLabel(mgr, payload);
    }
  }
}

void CSubtitleSequenceGOC::HideSubtitle(CStateManager& mgr) {
  if (CUIRelayGOC* relay = UIProxyRelay(mgr)) {
    SLdrLabelActionPayload payload;
    payload.mLabelPositionId = skLabelPosition;
    relay->HideLabel(mgr, payload);
    payload.mLabelPositionId = skOtherLabelPosition;
    relay->HideLabel(mgr, payload);
  }
}

CUIRelayGOC* CSubtitleSequenceGOC::UIProxyRelay(CStateManager& mgr) {
  return CUIRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRelayId));
}

COMPONENT_CONSTRUCT(CSubtitleSequenceGOC)
COMPONENT_SIZE(CSubtitleSequenceGOC)
