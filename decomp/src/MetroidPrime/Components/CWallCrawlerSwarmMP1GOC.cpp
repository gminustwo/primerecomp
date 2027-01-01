#include "MetroidPrime/Components/CWallCrawlerSwarmMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CWallCrawlerSwarmMP1GOC, 0x16b8b319)

CWallCrawlerSwarmMP1GOC::CWallCrawlerSwarmMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CWallCrawlerSwarmMP1GOC::~CWallCrawlerSwarmMP1GOC() {}

COMPONENT_TYPE_SOURCE(CWallCrawlerSwarmMP1GOC, 0x16b8b319)

void CWallCrawlerSwarmMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xb78fec2c:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xdfb6fe2a:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xf6592fef:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CWallCrawlerSwarmMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xf6592fef};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xdfb6fe2a};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xb78fec2c};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CWallCrawlerSwarmMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xb78fec2c:
    return kSM_ToggleActive;
  case 0xdfb6fe2a:
    return kSM_Deactivate;
  case 0xf6592fef:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CWallCrawlerSwarmMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x72e14be7};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x50a44ea0};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xdcb67075};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x79348a8d};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x99d75b80};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CWallCrawlerSwarmMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x50a44ea0:
    return kSS_Inactive;
  case 0x72e14be7:
    return kSS_Active;
  case 0x79348a8d:
    return kSS_Dead;
  case 0x99d75b80:
    return kSS_DeathRattle;
  case 0xdcb67075:
    return kSS_Patrol;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CWallCrawlerSwarmMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeathRattle:
    return true;
  default:
    return false;
  }
}

void CWallCrawlerSwarmMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWallCrawlerSwarmMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CWallCrawlerSwarmMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWallCrawlerSwarmMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWallCrawlerSwarmMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrWallCrawlerSwarmMP1& properties = Properties< SLdrWallCrawlerSwarmMP1 >();
  const CEntityGOC& entity = *EntityGOC();
  const CAnimResMPT animRes(properties.mAnimSet.mACSFile, CScale3f(1.5f, 1.5f, 1.5f), properties.mAnimSet.mCharacter,
                            properties.mAnimSet.mDefaultAnim, true);
  const CVector3f scale = NScriptLoaderUtils::GetAreaTransformedScale(*entity.GetArea(), entity.Placement().mScale);
  mEntity.emplace(
      mgr, CEntityInfoMP1(this, kST_WallCrawlerSwarm), scale, entity.Placement().mTransform,
      CWallCrawlerSwarmMP1::EWallCrawlerType(properties.mFlavor), animRes, properties.mLaunchAnim,
      properties.mAttractAnim, properties.mPart1,
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mCrabDamage), properties.mCrabDamageCooldown,
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mScarabExplodeDamage), properties.mBoidRadius,
      properties.mTouchRadius, properties.mPlayerTouchRadius, properties.mAnimPlaybackSpeed, properties.mNumBoids,
      properties.mMaxCreatedBoids, properties.mSeparationRadius, properties.mCohesionMagnitude,
      properties.mAlignmentWeight, properties.mSeparationMagnitude, properties.mMoveToWaypointWeight,
      properties.mAttractionMagnitude, properties.mAttractionRadius, properties.mBoidGenRate, properties.mMaxLaunches,
      properties.mScarabBoxMargin, properties.mScarabScatterXYVelocity, properties.mScarabTimeToExplode,
      NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.mHealth),
      NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability), properties.mLaunchSfx,
      properties.mScatterSfx,
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation),
      properties.x290_, properties.x2a0_, properties.x2a4_, properties.x2b4_, properties.x2b8_, properties.x2c8_);
}

COMPONENT_CONSTRUCT(CWallCrawlerSwarmMP1GOC)
COMPONENT_SIZE(CWallCrawlerSwarmMP1GOC)
