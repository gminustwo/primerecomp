#include "MetroidPrime/Components/CSetAnimVisibilityStateGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NAnimVisibilityStates.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSetAnimVisibilityState.hpp"

static const NScriptMsg::EScriptLink skSL_Target = {0x983cd8e0}; // the name is a guess

COMPONENT_CASTS_SOURCE(CSetAnimVisibilityStateGOC, 0xd2bcb71a)

CSetAnimVisibilityStateGOC::~CSetAnimVisibilityStateGOC() {}

COMPONENT_TYPE_SOURCE(CSetAnimVisibilityStateGOC, 0xd2bcb71a)

COMPONENT_INTERFACE_SOURCE(CSetAnimVisibilityStateGOC, 0xd2bcb71a)

void CSetAnimVisibilityStateGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1f9e58a9:
    OnAction_ClearState09(mgr, msg);
    break;
  case 0x23cc0eb2:
    OnAction_ClearState03(mgr, msg);
    break;
  case 0x2952043a:
    OnAction_ClearState00(mgr, msg);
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
  case 0x4d6aeae5:
    OnAction_ClearState01(mgr, msg);
    break;
  case 0x56815622:
    OnAction_SetState05(mgr, msg);
    break;
  case 0x633c8500:
    OnAction_ClearState06(mgr, msg);
    break;
  case 0x69977c00:
    OnAction_SetState02(mgr, msg);
    break;
  case 0x753c7084:
    OnAction_ClearState07(mgr, msg);
    break;
  case 0x83f06289:
    OnAction_ClearState04(mgr, msg);
    break;
  case 0x9bcfc060:
    OnAction_SetState04(mgr, msg);
    break;
  case 0xa042fb00:
    OnAction_SetState00(mgr, msg);
    break;
  case 0xaea3eb39:
    OnAction_SetState07(mgr, msg);
    break;
  case 0xc9e2ab72:
    OnAction_SetState06(mgr, msg);
    break;
  case 0xca8a0e55:
    OnAction_SetState08(mgr, msg);
    break;
  case 0xcc7f23fc:
    OnAction_SetState01(mgr, msg);
    break;
  case 0xd0fa2a84:
    OnAction_ClearState05(mgr, msg);
    break;
  case 0xeac076ab:
    OnAction_ClearState08(mgr, msg);
    break;
  case 0xfab1cdd6:
    OnAction_ClearState02(mgr, msg);
    break;
  case 0xfc3de75d:
    OnAction_SetState03(mgr, msg);
    break;
  case 0xfd4d2eab:
    OnAction_SetState09(mgr, msg);
    break;
  }
}

void CSetAnimVisibilityStateGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSetAnimVisibilityStateGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CSetAnimVisibilityStateGOC::CSetAnimVisibilityStateGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mTargetId(kInvalidUniqueId) {}

void CSetAnimVisibilityStateGOC::OnAction_SetState00(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x8_, mIndices[0], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState01(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x20_, mIndices[1], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState02(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x38_, mIndices[2], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState03(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x50_, mIndices[3], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState04(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x68_, mIndices[4], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState05(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x80_, mIndices[5], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState06(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x98_, mIndices[6], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState07(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().xb0_, mIndices[7], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState08(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().xc8_, mIndices[8], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_SetState09(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().xe0_, mIndices[9], kAT_Set);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState00(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x8_, mIndices[0], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState01(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x20_, mIndices[1], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState02(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x38_, mIndices[2], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState03(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x50_, mIndices[3], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState04(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x68_, mIndices[4], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState05(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x80_, mIndices[5], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState06(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().x98_, mIndices[6], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState07(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().xb0_, mIndices[7], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState08(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().xc8_, mIndices[8], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::OnAction_ClearState09(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustState(mgr, Properties< SLdrSetAnimVisibilityState >().xe0_, mIndices[9], kAT_Clear);
}

void CSetAnimVisibilityStateGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTargetId = FindLinkedObject(mgr.GetObjectManager(), skSL_Target);
}

void CSetAnimVisibilityStateGOC::AdjustState(CStateManager& mgr, const rstl::string& state, SVisibilityStateIndex& index, EAdjustmentType type) {
  if (!IsReallyActive()) {
    return;
  }
  const CEntityGOC* const entity = NGOCUtils::GetRepresentativeEntity(mTargetId, mgr);
  if (entity == nullptr) {
    return;
  }
  switch (type) {
  case kAT_Set:
    NAnimVisibilityStates::SetVisibilityState(mgr, *entity, state, index.x0_, index.x4_);
    break;
  case kAT_Clear:
    NAnimVisibilityStates::ClearVisibilityState(mgr, *entity, state, index.x0_, index.x4_);
    break;
  }
}

COMPONENT_CONSTRUCT(CSetAnimVisibilityStateGOC)
COMPONENT_SIZE(CSetAnimVisibilityStateGOC)
