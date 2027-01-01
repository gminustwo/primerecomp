#include "MetroidPrime/Components/CFlaahgraMP1GOC.hpp"

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlaahgraMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CFlaahgraMP1GOC, 0x3c669acb)

CFlaahgraMP1GOC::CFlaahgraMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CFlaahgraMP1GOC, 0x3c669acb)

void CFlaahgraMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x10160494:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x31aba1e8:
    OnAction_Close(mgr, msg);
    break;
  case 0x382b8631:
    OnAction_Start(mgr, msg);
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
  case 0x522445d6:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x59fdaa2b:
    OnAction_Action(mgr, msg);
    break;
  case 0x9634cfe8:
    OnAction_Reset(mgr, msg);
    break;
  case 0xa5fb9136:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xb1a16f07:
    OnAction_SetToMax(mgr, msg);
    break;
  case 0xc0e01367:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xf74be3ea:
    OnAction_Stop(mgr, msg);
    break;
  case 0xfb039eb0:
    OnAction_Play(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CFlaahgraMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x10160494};
  case kSM_Close:
    return NScriptMsg::EScriptAction{0x31aba1e8};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x522445d6};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0xc0e01367};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0x9634cfe8};
  case kSM_SetToMax:
    return NScriptMsg::EScriptAction{0xb1a16f07};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x382b8631};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0xf74be3ea};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa5fb9136};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x59fdaa2b};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xfb039eb0};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CFlaahgraMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x10160494:
    return kSM_Activate;
  case 0x31aba1e8:
    return kSM_Close;
  case 0x382b8631:
    return kSM_Start;
  case 0x522445d6:
    return kSM_Deactivate;
  case 0x59fdaa2b:
    return kSM_Action;
  case 0x9634cfe8:
    return kSM_Reset;
  case 0xa5fb9136:
    return kSM_ToggleActive;
  case 0xb1a16f07:
    return kSM_SetToMax;
  case 0xc0e01367:
    return kSM_Decrement;
  case 0xf74be3ea:
    return kSM_Stop;
  case 0xfb039eb0:
    return kSM_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CFlaahgraMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xc1ab8f6b};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0x75e3ded};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0x79ded99e};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x619d6282};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xa4b88659};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0x17c65035};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x5543feab};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x64739a00};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x9dcaea27};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xe1439db9};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xb379b605};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x684ac938};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0xa80e5965};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CFlaahgraMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x75e3ded:
    return kSS_Entered;
  case 0x17c65035:
    return kSS_CloseIn;
  case 0x5543feab:
    return kSS_Retreat;
  case 0x619d6282:
    return kSS_Inactive;
  case 0x64739a00:
    return kSS_Patrol;
  case 0x684ac938:
    return kSS_Modify;
  case 0x79ded99e:
    return kSS_Exited;
  case 0x9dcaea27:
    return kSS_Dead;
  case 0xa4b88659:
    return kSS_Attack;
  case 0xa80e5965:
    return kSS_ScanDone;
  case 0xb379b605:
    return kSS_DeathRattle;
  case 0xc1ab8f6b:
    return kSS_Active;
  case 0xe1439db9:
    return kSS_MassiveDeath;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CFlaahgraMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Entered:
  case kSS_Exited:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_CloseIn:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_Modify:
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CFlaahgraMP1GOC::OnAction_Close(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CFlaahgraMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlaahgraMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrFlaahgraMP1& properties = Properties< SLdrFlaahgraMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  CAnimResMPT character = AnimResOf(animation, EntityGOC()->Placement().mScale);
  if (character.GetId() == gkInvalidAssetId) {
    const CAnimationParametersMP1 other =
        NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimationParameters);
    character = AnimResOf(other, EntityGOC()->Placement().mScale);
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_Flaahgra), EntityGOC()->Placement().mTransform, character,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.x218_),
                  CFlaahgraDataMP1(properties), mgr);
}

COMPONENT_SIZE(CFlaahgraMP1GOC)

CGameObjectComponent* LoadFlaahgraMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrFlaahgraMP1& from = static_cast< const SLdrFlaahgraMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  const CObjectId& file = patterned.GetAnimationParameters().GetACSFile();
  if (file == CObjectId::Invalid() && from.mAnimationParameters.mACSFile == file) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CFlaahgraMP1GOC >(in, info);
}
