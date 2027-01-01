#include "MetroidPrime/Components/CAScriptBeamMP1GOC.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAScriptBeamMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "MetroidPrime/Weapons/CBeamInfoMP1.hpp"

COMPONENT_CASTS_SOURCE(CAScriptBeamMP1GOC, 0x515541d)

CAScriptBeamMP1GOC::CAScriptBeamMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CAScriptBeamMP1GOC::~CAScriptBeamMP1GOC() {}

COMPONENT_TYPE_SOURCE(CAScriptBeamMP1GOC, 0x515541d)

void CAScriptBeamMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1e5ed4b5:
    OnAction_Increment(mgr, msg);
    break;
  case 0x30bfd35a:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x318d1d24:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6d8c6a08:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xf084c91b:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CAScriptBeamMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x318d1d24};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x6d8c6a08};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x30bfd35a};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x1e5ed4b5};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xf084c91b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CAScriptBeamMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x1e5ed4b5:
    return kSM_Increment;
  case 0x30bfd35a:
    return kSM_Decrement;
  case 0x318d1d24:
    return kSM_Activate;
  case 0x6d8c6a08:
    return kSM_Deactivate;
  case 0xf084c91b:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CAScriptBeamMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xb533f62b};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x3e48affd};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CAScriptBeamMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x3e48affd:
    return kSS_Inactive;
  case 0xb533f62b:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CAScriptBeamMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CAScriptBeamMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAScriptBeamMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAScriptBeamMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAScriptBeamMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAScriptBeamMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAScriptBeamMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAScriptBeamMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CObjectId weapon = Properties< SLdrAScriptBeamMP1 >().mWeaponDescId;
  const CBeamInfoMP1 beamInfo = NTypedefToMP1Type::SLdrIntroBossAttack_MP1TypedefToBeamInfoMP1(
      Properties< SLdrAScriptBeamMP1 >().mBeamInfo);
  const CDamageInfoMP1 damage =
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(Properties< SLdrAScriptBeamMP1 >().mContactDamage);
  mEntity.emplace(CEntityInfoMP1(this, kST_ScriptBeam), EntityGOC()->Placement().mTransform,
                  gpResourceStore->GetObj(CObjectTag('WPSM', weapon, EntityGOC()->GetAreaAssetId(), nullptr)),
                  beamInfo, damage, Properties< SLdrAScriptBeamMP1 >().xcc_);
}

COMPONENT_SIZE(CAScriptBeamMP1GOC)

CGameObjectComponent* LoadAScriptBeamMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrAScriptBeamMP1& from = static_cast< const SLdrAScriptBeamMP1& >(*info.mProperties);
  const CObjectId desc = from.mWeaponDescId;
  if (gpResourceFactory->GetTypeById(desc) == '----') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CAScriptBeamMP1GOC >(in, info);
}
