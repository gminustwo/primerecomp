#include "MetroidPrime/Components/CVisorGooMP1GOC.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVisorGooMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CVisorGooMP1GOC, 0xcb5682c4)

CVisorGooMP1GOC::CVisorGooMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CVisorGooMP1GOC::~CVisorGooMP1GOC() {}

COMPONENT_TYPE_SOURCE(CVisorGooMP1GOC, 0xcb5682c4)

void CVisorGooMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x48942a5e:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 0x8f5cf997:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CVisorGooMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x48942a5e};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x8f5cf997};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CVisorGooMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x48942a5e:
    return kSM_Activate;
  case 0x8f5cf997:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CVisorGooMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x950f580d};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xc9c45eee};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CVisorGooMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x950f580d:
    return kSS_Active;
  case 0xc9c45eee:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CVisorGooMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CVisorGooMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CVisorGooMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CVisorGooMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

COMPONENT_SIZE(CVisorGooMP1GOC)

CGameObjectComponent* LoadVisorGooMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrVisorGooMP1& from = static_cast< const SLdrVisorGooMP1& >(*info.mProperties);
  if (from.mParticle == CObjectId::Invalid() && from.mElectric == from.mParticle) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CVisorGooMP1GOC >(in, info);
}

void CVisorGooMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrVisorGooMP1& properties = Properties< SLdrVisorGooMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_VisorGoo), 
                  CTransform4f::Translate(EntityGOC()->Placement().mTranslation), properties.mParticle,
                  properties.mElectric, properties.mMinRange, properties.mMaxRange, properties.mChanceMinRange,
                  properties.mChanceMaxRange, NTypedefToMP1Type::SLdrColorToColor4f(properties.mColor),
                  properties.mSfx, properties.mNoViewCheck);
}

