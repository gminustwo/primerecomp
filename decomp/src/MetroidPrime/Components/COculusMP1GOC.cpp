#include "MetroidPrime/Components/COculusMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOculusMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(COculusMP1GOC, 0x9eaf010)

COculusMP1GOC::COculusMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COculusMP1GOC::~COculusMP1GOC() {}

COMPONENT_TYPE_SOURCE(COculusMP1GOC, 0x9eaf010)

void COculusMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x284de728:
    OnAction_Play(mgr, msg);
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
  case 0x4ee2a2d8:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x8ae4251b:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xbd7fbce1:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction COculusMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x8ae4251b};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xbd7fbce1};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x4ee2a2d8};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x284de728};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage COculusMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x284de728:
    return kSM_Play;
  case 0x4ee2a2d8:
    return kSM_ToggleActive;
  case 0x8ae4251b:
    return kSM_Activate;
  case 0xbd7fbce1:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent COculusMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x4de3421d};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xb2bdbf71};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xb782c2d};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x9d39bab2};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xa7875ab7};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState COculusMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xb782c2d:
    return kSS_Patrol;
  case 0x4de3421d:
    return kSS_Active;
  case 0x9d39bab2:
    return kSS_DeathRattle;
  case 0xa7875ab7:
    return kSS_AboutToMassivelyDie;
  case 0xb2bdbf71:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool COculusMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Patrol:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void COculusMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COculusMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void COculusMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COculusMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void COculusMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(COculusMP1GOC)

CGameObjectComponent* LoadOculusMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrOculusMP1& from = static_cast< const SLdrOculusMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< COculusMP1GOC >(in, info);
}

void COculusMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrOculusMP1& properties = Properties< SLdrOculusMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CPatternedMP1::kFT_Zero, CEntityInfoMP1(this, kST_Oculus), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  CBodyStateInfoMP1::kBT_WallWalker, 0.f, properties.mAdvanceWpRadius, properties.x3a0_,
                  properties.mAlignAngVel, properties.x3a8_, 0.2f, 0.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.f,
                  properties.mForwardMoveWeight, 0.f, 0.f, properties.mPlayerObstructionMinDist, properties.mHaltDelay,
                  false, CWallCrawlerMP1::kWT_Oculus,
                  NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mContactDamage), CObjectId::Invalid(),
                  CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), 0.f,
                  properties.x3b8_, actor, properties.x3bc_, false, false);
}
