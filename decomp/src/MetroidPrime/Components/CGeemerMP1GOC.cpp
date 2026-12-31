#include "MetroidPrime/Components/CGeemerMP1GOC.hpp"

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
#include "MetroidPrime/ScriptLoader/SLdrGeemerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CGeemerMP1GOC, 0xb99d2b06)

CGeemerMP1GOC::CGeemerMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CGeemerMP1GOC::~CGeemerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CGeemerMP1GOC, 0xb99d2b06)

void CGeemerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x47239ec6:
    OnAction_Play(mgr, msg);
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
  case 0x5e458c71:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xb771caac:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xdd4c78c3:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CGeemerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xdd4c78c3};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xb771caac};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x5e458c71};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x47239ec6};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CGeemerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x47239ec6:
    return kSM_Play;
  case 0x5e458c71:
    return kSM_ToggleActive;
  case 0xb771caac:
    return kSM_Deactivate;
  case 0xdd4c78c3:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CGeemerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x25bfed01};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xf3ad14f8};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xcc66d41a};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x2e83da17};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xde95a5c4};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xef0ebde4};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CGeemerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x25bfed01:
    return kSS_Active;
  case 0x2e83da17:
    return kSS_Dead;
  case 0xcc66d41a:
    return kSS_Patrol;
  case 0xde95a5c4:
    return kSS_DeathRattle;
  case 0xef0ebde4:
    return kSS_AboutToMassivelyDie;
  case 0xf3ad14f8:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CGeemerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void CGeemerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGeemerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CGeemerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGeemerMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGeemerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CGeemerMP1GOC)

CGameObjectComponent* LoadGeemerMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrGeemerMP1& from = static_cast< const SLdrGeemerMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CGeemerMP1GOC >(in, info);
}

void CGeemerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrGeemerMP1& properties = Properties< SLdrGeemerMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CPatternedMP1::kFT_Zero, CEntityInfoMP1(this, kST_Geemer), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  CBodyStateInfoMP1::kBT_WallWalker, 0.f, properties.mAdvanceWpRadius, properties.x334_,
                  properties.mAlignAngVel, properties.x33c_, 0.2f, 0.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.f,
                  properties.mForwardMoveWeight, 0.f, 0.f, properties.mPlayerObstructionMinDist, properties.mHaltDelay,
                  false, CWallCrawlerMP1::kWT_Geemer, CDamageVulnerabilityMP1::sNormalVulnerability,
                  CDamageInfoMP1(CWeaponModeMP1(kWT_Power), 0.f, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                                 CDataEnumValue::Invalid(), false),
                  properties.mHaltSfx, properties.mGetUpSfx, properties.mCrouchSfx, CObjectId::Invalid(),
                  CObjectId::Invalid(), 0.f, 1.f, actor, properties.x34c_, properties.x350_, properties.x351_);
}
