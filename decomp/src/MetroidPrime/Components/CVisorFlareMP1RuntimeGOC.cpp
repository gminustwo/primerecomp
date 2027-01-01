#include "MetroidPrime/Components/CVisorFlareMP1RuntimeGOC.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVisorFlareMP1Runtime.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CVisorFlareMP1RuntimeGOC, SLdrVisorFlareMP1Runtime);

COMPONENT_CASTS_SOURCE(CVisorFlareMP1RuntimeGOC, 0x9b592020)

CVisorFlareMP1RuntimeGOC::CVisorFlareMP1RuntimeGOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CVisorFlareMP1RuntimeGOC::~CVisorFlareMP1RuntimeGOC() {}

COMPONENT_TYPE_SOURCE(CVisorFlareMP1RuntimeGOC, 0x9b592020)

void CVisorFlareMP1RuntimeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CVisorFlareMP1RuntimeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CVisorFlareMP1RuntimeGOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CVisorFlareMP1RuntimeGOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CVisorFlareMP1RuntimeGOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CVisorFlareMP1RuntimeGOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CVisorFlareMP1RuntimeGOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CVisorFlareMP1RuntimeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

TUniqueId CVisorFlareMP1RuntimeGOC::CreateVisorFlareGameObject(
    bool active, CStateManager& mgr, TAreaId areaId, const CTransform4f& xf, CVisorFlareMP1::EBlendMode blendMode,
    bool distanceScaled, float fadeTime, float angularFalloff, float rotationScale,
    CVisorFlareMP1::EThermalMode thermalMode, CVisorFlareMP1::ECombatMode combatMode,
    const rstl::vector< CVisorFlareMP1::CFlareDefMP1 >& flares) {
  CVisorFlareMP1RuntimeGOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CVisorFlareMP1RuntimeGOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(areaId);
  if (area.get() != nullptr) {
    component->mEntity.emplace(area->GetAssetId(), CEntityInfoMP1(nullptr, kSOT_Unknown), xf.GetTranslation(), blendMode,
                               distanceScaled, fadeTime, angularFalloff, rotationScale, thermalMode, combatMode, flares);
  }
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CVisorFlareMP1RuntimeGOC)
COMPONENT_SIZE(CVisorFlareMP1RuntimeGOC)
