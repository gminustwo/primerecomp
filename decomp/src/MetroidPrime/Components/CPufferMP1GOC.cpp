#include "MetroidPrime/Components/CPufferMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPufferMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPufferMP1GOC, 0xada0ec66)

CPufferMP1GOC::CPufferMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CPufferMP1GOC, 0xada0ec66)

void CPufferMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x34e1e4d5:
    OnAction_Deactivate_Legacy(mgr, msg);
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
  case 0x6d088992:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x7aacdb80:
    OnAction_Action(mgr, msg);
    break;
  case 0xeb2d1340:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPufferMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xeb2d1340};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x34e1e4d5};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x6d088992};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x7aacdb80};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPufferMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x34e1e4d5:
    return kSM_Deactivate;
  case 0x6d088992:
    return kSM_ToggleActive;
  case 0x7aacdb80:
    return kSM_Action;
  case 0xeb2d1340:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPufferMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xa611f07};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x4c7d8735};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x9fc7abc0};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xcafd15dd};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xe00b43ff};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x64c9d487};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xb255b808};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x3ef681ea};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPufferMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xa611f07:
    return kSS_Active;
  case 0x3ef681ea:
    return kSS_Damage;
  case 0x4c7d8735:
    return kSS_Inactive;
  case 0x64c9d487:
    return kSS_DeathRattle;
  case 0x9fc7abc0:
    return kSS_Patrol;
  case 0xb255b808:
    return kSS_AboutToMassivelyDie;
  case 0xcafd15dd:
    return kSS_Dead;
  case 0xe00b43ff:
    return kSS_MassiveDeath;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPufferMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Damage:
    return true;
  default:
    return false;
  }
}

void CPufferMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPufferMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPufferMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPufferMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPufferMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CPufferMP1GOC)

CGameObjectComponent* LoadPufferMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrPufferMP1& from = static_cast< const SLdrPufferMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CPufferMP1GOC >(in, info);
}

void CPufferMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPufferMP1& properties = Properties< SLdrPufferMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_Puffer), EntityGOC()->Placement().mTransform, model, actor,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  properties.mHoverSpeed, properties.mCloudEffect, properties.mSpline,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mCloudDamage), properties.mCloudSteam,
                  properties.x3bc_, properties.x3c0_, properties.x3c1_, properties.x3c2_,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mExplosionDamage), properties.mSfxId);
}
