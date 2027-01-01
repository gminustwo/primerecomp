#include "MetroidPrime/Components/CDebugActorMP1GOC.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebugActorMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CDebugActorMP1GOC, 0x59bc6b3b)

CDebugActorMP1GOC::CDebugActorMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CDebugActorMP1GOC::~CDebugActorMP1GOC() {}

COMPONENT_TYPE_SOURCE(CDebugActorMP1GOC, 0x59bc6b3b)

void CDebugActorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CDebugActorMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

NScriptMsg::EScriptAction CDebugActorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CDebugActorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CDebugActorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CDebugActorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CDebugActorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CDebugActorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrDebugActorMP1& properties = Properties< SLdrDebugActorMP1 >();
  const CVector3f& scale = EntityGOC()->Placement().mScale;
  mEntity.emplace(CEntityInfoMP1(this, kST_Actor), CTransform4f::skIdentity,
                  CModelDataMP1(*this, CStaticResMPT(properties.x8_, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ())),
                                CModelLightingDataMP1::Default()),
                  CMaterialListMP1());
}

void CDebugActorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  SetEntityMP1(nullptr);
  mEntity.clear();
}

COMPONENT_CONSTRUCT(CDebugActorMP1GOC)
COMPONENT_SIZE(CDebugActorMP1GOC)
