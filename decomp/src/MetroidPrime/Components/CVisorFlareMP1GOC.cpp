#include "MetroidPrime/Components/CVisorFlareMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVisorFlareMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "rstl/vector.hpp"

COMPONENT_CASTS_SOURCE(CVisorFlareMP1GOC, 0x8bedb563)

CVisorFlareMP1GOC::CVisorFlareMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CVisorFlareMP1GOC::~CVisorFlareMP1GOC() {}

COMPONENT_TYPE_SOURCE(CVisorFlareMP1GOC, 0x8bedb563)

void CVisorFlareMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4ea58e69:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x82953d76:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xa25727a4:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CVisorFlareMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x4ea58e69};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xa25727a4};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x82953d76};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CVisorFlareMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x4ea58e69:
    return kSM_Activate;
  case 0x82953d76:
    return kSM_ToggleActive;
  case 0xa25727a4:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CVisorFlareMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x392d3ac4};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x16931127};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CVisorFlareMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x16931127:
    return kSS_Inactive;
  case 0x392d3ac4:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CVisorFlareMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CVisorFlareMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CVisorFlareMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CVisorFlareMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CVisorFlareMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CVisorFlareMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CObjectId area = info.mArea->GetAssetId();
  typedef rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 > TFlare;
  const TFlare flare1 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(area, Properties< SLdrVisorFlareMP1 >().mFlare1);
  const TFlare flare2 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(area, Properties< SLdrVisorFlareMP1 >().mFlare2);
  const TFlare flare3 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(area, Properties< SLdrVisorFlareMP1 >().mFlare3);
  const TFlare flare4 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(area, Properties< SLdrVisorFlareMP1 >().mFlare4);
  const TFlare flare5 =
      NTypedefToMP1Type::SLdrFlare1_MP1TypeDefToFlareDefMP1(area, Properties< SLdrVisorFlareMP1 >().mFlare5);
  rstl::vector< CVisorFlareMP1::CFlareDefMP1 > flares;
  flares.reserve(5);
  if (flare1.valid()) {
    flares.push_back(*flare1);
  }
  if (flare2.valid()) {
    flares.push_back(*flare2);
  }
  if (flare3.valid()) {
    flares.push_back(*flare3);
  }
  if (flare4.valid()) {
    flares.push_back(*flare4);
  }
  if (flare5.valid()) {
    flares.push_back(*flare5);
  }
  const SLdrVisorFlareMP1& properties = Properties< SLdrVisorFlareMP1 >();
  mEntity.emplace(area, CEntityInfoMP1(this, kST_VisorFlare), EntityGOC()->Placement().mTranslation,
                  CVisorFlareMP1::EBlendMode(properties.mBlendMode), properties.mDistanceScaled, properties.mFadeTime,
                  properties.mAngularFalloff, properties.mRotationScale, CVisorFlareMP1::kTM_Never,
                  CVisorFlareMP1::ECombatMode(properties.mCombatMode), flares);
}

COMPONENT_CONSTRUCT(CVisorFlareMP1GOC)
COMPONENT_SIZE(CVisorFlareMP1GOC)
