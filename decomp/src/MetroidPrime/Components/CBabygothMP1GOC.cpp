#include "MetroidPrime/Components/CBabygothMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBabygothMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CBabygothMP1GOC, 0x254d4d49)

CBabygothMP1GOC::CBabygothMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CBabygothMP1GOC, 0x254d4d49)

void CBabygothMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x27790b51:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x45322175:
    OnAction_Play(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x548c93a1:
    OnAction_Alert(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x5ec0ebcf:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x7dc6ce45:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x86db4947:
    OnAction_Start(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CBabygothMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x5ec0ebcf};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x7dc6ce45};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x86db4947};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x27790b51};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x45322175};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0x548c93a1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CBabygothMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x27790b51:
    return kSM_ToggleActive;
  case 0x45322175:
    return kSM_Play;
  case 0x548c93a1:
    return kSM_Alert;
  case 0x5ec0ebcf:
    return kSM_Activate;
  case 0x7dc6ce45:
    return kSM_Deactivate;
  case 0x86db4947:
    return kSM_Start;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CBabygothMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9c03e8ac};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x6def963d};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x7bfd5ea9};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xe510336c};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x883cf2eb};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x2109a265};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x13c8ff9e};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x871fce3d};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x4ce2e12a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CBabygothMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x13c8ff9e:
    return kSS_MassiveDeath;
  case 0x2109a265:
    return kSS_DeactivateState;
  case 0x4ce2e12a:
    return kSS_AboutToMassivelyDie;
  case 0x6def963d:
    return kSS_Inactive;
  case 0x7bfd5ea9:
    return kSS_Attack;
  case 0x871fce3d:
    return kSS_DeathRattle;
  case 0x883cf2eb:
    return kSS_Dead;
  case 0x9c03e8ac:
    return kSS_Active;
  case 0xe510336c:
    return kSS_Patrol;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CBabygothMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void CBabygothMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBabygothMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBabygothMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBabygothMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBabygothMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CBabygothMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBabygothMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CBabygothMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrBabygothMP1& properties = Properties< SLdrBabygothMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_Babygoth), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  actor, CBabygothDataMP1(properties));
}

COMPONENT_SIZE(CBabygothMP1GOC)

CGameObjectComponent* LoadBabygothMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrBabygothMP1& from = static_cast< const SLdrBabygothMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CBabygothMP1GOC >(in, info);
}
