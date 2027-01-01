#include "MetroidPrime/Components/CSnakeWeedSwarmMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSnakeWeedSwarmMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CSnakeWeedSwarmMP1GOC, 0xac1c4aad)

CSnakeWeedSwarmMP1GOC::CSnakeWeedSwarmMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSnakeWeedSwarmMP1GOC::~CSnakeWeedSwarmMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSnakeWeedSwarmMP1GOC, 0xac1c4aad)

void CSnakeWeedSwarmMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3b6b1dcc:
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
  case 0x547184df:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x894cb9d2:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CSnakeWeedSwarmMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x894cb9d2};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x3b6b1dcc};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x547184df};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSnakeWeedSwarmMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x3b6b1dcc:
    return kSM_Deactivate;
  case 0x547184df:
    return kSM_ToggleActive;
  case 0x894cb9d2:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSnakeWeedSwarmMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xe16b088c};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x8d930dd0};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSnakeWeedSwarmMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x8d930dd0:
    return kSS_Inactive;
  case 0xe16b088c:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSnakeWeedSwarmMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CSnakeWeedSwarmMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSnakeWeedSwarmMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSnakeWeedSwarmMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSnakeWeedSwarmMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

COMPONENT_SIZE(CSnakeWeedSwarmMP1GOC)

CGameObjectComponent* LoadSnakeWeedSwarmMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrSnakeWeedSwarmMP1& from = static_cast< const SLdrSnakeWeedSwarmMP1& >(*info.mProperties);
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  if (anim.GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CSnakeWeedSwarmMP1GOC >(in, info);
}

void CSnakeWeedSwarmMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSnakeWeedSwarmMP1& properties = Properties< SLdrSnakeWeedSwarmMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CVector3f scale =
      NScriptLoaderUtils::GetAreaTransformedScale(*EntityGOC()->GetArea(), EntityGOC()->Placement().mScale);
  const CAnimResMPT animRes(animation.GetACSFile(), CScale3f(1.f, 1.f, 1.f), animation.GetCharacter(),
                            animation.GetInitialAnimation(), true);
  mEntity.emplace(
      mgr, CEntityInfoMP1(this, kST_SnakeWeedSwarm), EntityGOC()->Placement().mTranslation, scale, animRes,
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation),
      properties.mSpacing, properties.mHeight, properties.mVariance, properties.mWeaponDamageRadius,
      properties.mMaxPlayerDistance, properties.mLoweredTime, properties.mLoweredTimeVariation, properties.mMaxDepth,
      properties.mSpeed, properties.mSpeedVariation, properties.mSlopeAngle, properties.mScaleMin,
      properties.mScaleMax, properties.mDistanceBelowGround,
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mContactDamage), properties.x1c4_,
      properties.mSfxId1, properties.mSfxId2, properties.mSfxId3, gkInvalidAssetId, 0, gkInvalidAssetId, 0.f);
}

