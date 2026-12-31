#include "MetroidPrime/Components/CIceAttackProjectileMP1GOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIceAttackProjectileMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CIceAttackProjectileMP1GOC, SLdrIceAttackProjectileMP1);

COMPONENT_CASTS_SOURCE(CIceAttackProjectileMP1GOC, 0xb130ab71)

CIceAttackProjectileMP1GOC::CIceAttackProjectileMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CIceAttackProjectileMP1GOC::~CIceAttackProjectileMP1GOC() {}

COMPONENT_TYPE_SOURCE(CIceAttackProjectileMP1GOC, 0xb130ab71)

void CIceAttackProjectileMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CIceAttackProjectileMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CIceAttackProjectileMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CIceAttackProjectileMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                     bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CIceAttackProjectileMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                                bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CIceAttackProjectileMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CIceAttackProjectileMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CIceAttackProjectileMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CIceAttackProjectileMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CIceAttackProjectileMP1GOC::CreateIceAttackProjectileGameObject(
    CStateManager& mgr, TAreaId area, const rstl::string& name, const TToken< CGenDescription > particle1,
    const TToken< CGenDescription > particle2, const TToken< CGenDescription > particle3, const TUniqueId owner,
    const CTransform4f& xf, const CDamageInfoMP1& damage, const CAABox& box, const float f1, const float f2,
    const SPlayerFrozenStateDataShip1& frozenData, const CObjectId id1, const CObjectId id2) {
  CIceAttackProjectileMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CIceAttackProjectileMP1GOC >(mgr, true, area, NUtilMP1GOC::TConnections());
  {
    const rstl::ncrc_ptr< CGameArea > gameArea = mgr.AreaManager()->Area(area);
    [[clang::noinline]] component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), *gameArea, particle1,
                                                   particle2, particle3, owner, xf, damage, box, f1, f2, frozenData,
                                                   id1, id2);
  }
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), area, true, xf,
                               NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CIceAttackProjectileMP1GOC)
COMPONENT_SIZE(CIceAttackProjectileMP1GOC)
