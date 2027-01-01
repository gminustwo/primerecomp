#include "MetroidPrime/Components/CPowerBombMP1GOC.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPowerBombMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "rstl/string.hpp"

MP1GOC_PROPERTIES(CPowerBombMP1GOC, SLdrPowerBombMP1);

COMPONENT_CASTS_SOURCE(CPowerBombMP1GOC, 0xd62862ca)

CPowerBombMP1GOC::CPowerBombMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPowerBombMP1GOC::~CPowerBombMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPowerBombMP1GOC, 0xd62862ca)

void CPowerBombMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CPowerBombMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CPowerBombMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CPowerBombMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CPowerBombMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CPowerBombMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CPowerBombMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CPowerBombMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CPowerBombMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

TUniqueId CPowerBombMP1GOC::CreatePowerBombGameObject(bool active, CStateManager& mgr,
                                                      const TToken< CGenDescription >& particle,
                                                      const TToken< CGenDescription >& secondary, const CColor4f& color,
                                                      const CObjectId& id, TUniqueId owner, TAreaId area,
                                                      const CTransform4f& xf, const CDamageInfoMP1& damage) {
  CPowerBombMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CPowerBombMP1GOC >(mgr, active, area, NUtilMP1GOC::TConnections());
  const rstl::ncrc_ptr< CGameArea > gameArea = mgr.AreaManager()->Area(area);
  const TUniqueId explosion = CExplosionMP1GOC::CreateExplosionGameObject(
      mgr, TLockedToken< CGenDescription >(secondary), *gameArea, rstl::string_l("PBSecondaryVFX"), xf, 0,
      CVector3f(1.f, 1.f, 1.f), skWhite);
  component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), particle, color, id, *gameArea, owner, xf,
                             damage, explosion);
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, active, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CPowerBombMP1GOC)
COMPONENT_SIZE(CPowerBombMP1GOC)
