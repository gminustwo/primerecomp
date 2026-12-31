#include "MetroidPrime/Components/CMetroidBetaMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidBetaMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CMetroidBetaMP1GOC, 0x55032cda)

CMetroidBetaMP1GOC::CMetroidBetaMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CMetroidBetaMP1GOC::~CMetroidBetaMP1GOC() {}

COMPONENT_TYPE_SOURCE(CMetroidBetaMP1GOC, 0x55032cda)

void CMetroidBetaMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x18dfbc40:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x21e8a811:
    OnAction_Alert(mgr, msg);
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
  case 0x618a592c:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x6af48735:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xa434d327:
    OnAction_Start(mgr, msg);
    break;
  case 0xcc580770:
    OnAction_Play(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CMetroidBetaMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x618a592c};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x18dfbc40};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0xa434d327};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x6af48735};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xcc580770};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0x21e8a811};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMetroidBetaMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                        bool b) const {
  switch (action.mValue) {
  case 0x18dfbc40:
    return kSM_Deactivate;
  case 0x21e8a811:
    return kSM_Alert;
  case 0x618a592c:
    return kSM_Activate;
  case 0x6af48735:
    return kSM_ToggleActive;
  case 0xa434d327:
    return kSM_Start;
  case 0xcc580770:
    return kSM_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMetroidBetaMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xb98e4a37};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x7b7f55e5};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xf874a698};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x7725329c};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xced73d7e};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x539bb1e1};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x5dd40be5};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xb5fca575};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x4e752d99};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0x7f21774d};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMetroidBetaMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x4e752d99:
    return kSS_AboutToMassivelyDie;
  case 0x539bb1e1:
    return kSS_DeactivateState;
  case 0x5dd40be5:
    return kSS_MassiveDeath;
  case 0x7725329c:
    return kSS_Patrol;
  case 0x7b7f55e5:
    return kSS_Inactive;
  case 0x7f21774d:
    return kSS_ScanDone;
  case 0xb5fca575:
    return kSS_DeathRattle;
  case 0xb98e4a37:
    return kSS_Active;
  case 0xced73d7e:
    return kSS_Dead;
  case 0xf874a698:
    return kSS_Attack;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMetroidBetaMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CMetroidBetaMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidBetaMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidBetaMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidBetaMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidBetaMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMetroidBetaMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMetroidBetaMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CMetroidBetaMP1GOC)

CGameObjectComponent* LoadMetroidBetaMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrMetroidBetaMP1& from = static_cast< const SLdrMetroidBetaMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CMetroidBetaMP1GOC >(in, info);
}

void CMetroidBetaMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrMetroidBetaMP1& properties = Properties< SLdrMetroidBetaMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_MetroidBeta), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  CMetroidBetaDataMP1(properties));
}
