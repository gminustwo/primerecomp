#include "MetroidPrime/Components/CBombMP1GOC.hpp"

#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBombMP1.hpp"

MP1GOC_PROPERTIES(CBombMP1GOC, SLdrBombMP1);

COMPONENT_CASTS_SOURCE(CBombMP1GOC, 0xe9f08e02)

CBombMP1GOC::CBombMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CBombMP1GOC::~CBombMP1GOC() {}

COMPONENT_TYPE_SOURCE(CBombMP1GOC, 0xe9f08e02)

void CBombMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity->SetOwnerGOC(*this);
}

void CBombMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CBombMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CBombMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CBombMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CBombMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CBombMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CBombMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CBombMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

TUniqueId CBombMP1GOC::CreateBombGameObject(bool active, CStateManager& mgr, const TToken< CGenDescription > a,
                                            const TToken< CGenDescription > b, const TToken< CGenDescription > c,
                                            const TUniqueId owner, TAreaId areaId, const float fuse,
                                            const CTransform4f& xf, const CDamageInfoMP1& damage, const uint attribs) {
  CBombMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CBombMP1GOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  {
    const rstl::ncrc_ptr< CGameArea > area =
        mgr.AreaManager()->LoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
    [[clang::noinline]] component->mEntity.emplace(mgr, CEntityInfoMP1(nullptr, kSOT_Unknown), a, b, c, owner, fuse, xf,
                                                   damage, attribs, area);
  }
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CBombMP1GOC)
COMPONENT_SIZE(CBombMP1GOC)
