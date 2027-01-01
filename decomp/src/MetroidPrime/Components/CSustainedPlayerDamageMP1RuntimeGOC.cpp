#include "MetroidPrime/Components/CSustainedPlayerDamageMP1RuntimeGOC.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSustainedPlayerDamageMP1Runtime.hpp"

MP1GOC_PROPERTIES(CSustainedPlayerDamageMP1RuntimeGOC, SLdrSustainedPlayerDamageMP1Runtime);

COMPONENT_CASTS_SOURCE(CSustainedPlayerDamageMP1RuntimeGOC, 0xeb70cd36)

CSustainedPlayerDamageMP1RuntimeGOC::CSustainedPlayerDamageMP1RuntimeGOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSustainedPlayerDamageMP1RuntimeGOC::~CSustainedPlayerDamageMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CSustainedPlayerDamageMP1RuntimeGOC, 0xeb70cd36)

void CSustainedPlayerDamageMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CSustainedPlayerDamageMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CSustainedPlayerDamageMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CSustainedPlayerDamageMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CSustainedPlayerDamageMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CSustainedPlayerDamageMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CSustainedPlayerDamageMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

TUniqueId CSustainedPlayerDamageMP1RuntimeGOC::CreateSustainedPlayerDamageGameObject(bool active, CStateManager& mgr,
                                                                                     const CDamageInfoMP1& damage,
                                                                                     float duration) {
  const rstl::ncrc_ptr< const CGameArea > area =
      mgr.AreaManager()->GetLoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
  CSustainedPlayerDamageMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CSustainedPlayerDamageMP1RuntimeGOC >(mgr, active, area->GetId(),
                                                                       NUtilMP1GOC::TConnections());
  component->mEntity.emplace(CEntityInfoMP1(nullptr, kSOT_Unknown), damage, duration);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(),
                               area->GetId(), active, CTransform4f::skIdentity, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

void CSustainedPlayerDamageMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

COMPONENT_CONSTRUCT(CSustainedPlayerDamageMP1RuntimeGOC)
COMPONENT_SIZE(CSustainedPlayerDamageMP1RuntimeGOC)
