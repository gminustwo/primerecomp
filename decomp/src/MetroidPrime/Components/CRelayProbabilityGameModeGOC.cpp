#include "MetroidPrime/Components/CRelayProbabilityGameModeGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Outgoing1 = {0xdc171d31};
static const NScriptMsg::EScriptEvent skSE_Outgoing2 = {0x1608af07};
static const NScriptMsg::EScriptEvent skSE_Outgoing3 = {0x9a694108};
static const NScriptMsg::EScriptEvent skSE_Outgoing4 = {0x6aaeed07};
static const NScriptMsg::EScriptEvent skSE_Outgoing5 = {0xaa7f6641};
static const NScriptMsg::EScriptEvent skSE_Outgoing6 = {0xed9c47a2};
static const NScriptMsg::EScriptEvent skSE_Outgoing7 = {0x233f5db5};
static const NScriptMsg::EScriptEvent skSE_Outgoing8 = {0xe0c5c1c8};
static const NScriptMsg::EScriptEvent skSE_Outgoing9 = {0x13d441b4};
static const NScriptMsg::EScriptEvent skSE_Outgoing10 = {0xdc53daf8};
static const NScriptMsg::EScriptEvent skSE_None = {0xb1a3a239};

COMPONENT_CASTS_SOURCE(CRelayProbabilityGameModeGOC, 0xb6040870)

COMPONENT_TYPE_SOURCE(CRelayProbabilityGameModeGOC, 0xb6040870)

COMPONENT_INTERFACE_SOURCE(CRelayProbabilityGameModeGOC, 0xb6040870)

void CRelayProbabilityGameModeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7afa8e45:
    OnAction_Action(mgr, msg);
    break;
  }
}

void CRelayProbabilityGameModeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayProbabilityGameModeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CRelayProbabilityGameModeGOC::CRelayProbabilityGameModeGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {
  SLdrRelayProbabilityGameModeData::DeepCopyTo(
      Properties< SLdrRelayProbabilityGameMode >().mRelayProbabilityGameModeData,
      mProbabilities.mRelayProbabilityGameModeData);
  NormalizeProbabilities(mProbabilities.mRelayProbabilityGameModeData);
}

CRelayProbabilityGameModeGOC::~CRelayProbabilityGameModeGOC() {}

void CRelayProbabilityGameModeGOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    QueueScriptMsgs(GetOutgoingScriptEvent(mgr), mgr, msg.GetOriginator());
  }
}

void CRelayProbabilityGameModeGOC::NormalizeProbabilities(SLdrRelayProbabilityGameModeData& data) {
  // Ten in a row; the loader's code doesn't show that the last five are no integers.
  float* const chances = reinterpret_cast< float* >(&data);
  for (int i = 1; i < 10; ++i) {
    chances[i] += chances[i - 1];
  }
}

NScriptMsg::EScriptEvent CRelayProbabilityGameModeGOC::GetOutgoingScriptEvent(CStateManager& mgr) {
  static const NScriptMsg::EScriptEvent skEvents[10] = {
      skSE_Outgoing1, skSE_Outgoing2, skSE_Outgoing3, skSE_Outgoing4, skSE_Outgoing5,
      skSE_Outgoing6, skSE_Outgoing7, skSE_Outgoing8, skSE_Outgoing9, skSE_Outgoing10,
  };
  const SLdrRelayProbabilityGameModeData& data = mProbabilities.mRelayProbabilityGameModeData;
  const float* const chances = reinterpret_cast< const float* >(&data);
  const float number = EntityGOC()->GetArea()->Random().RangeF(1.1920929e-7f, data.x28_ ? chances[9] : 100.f);
  for (int i = 0; i < 10; ++i) {
    if (number <= chances[i]) {
      return skEvents[i];
    }
  }
  return skSE_None;
}

COMPONENT_CONSTRUCT(CRelayProbabilityGameModeGOC)
COMPONENT_SIZE(CRelayProbabilityGameModeGOC)
