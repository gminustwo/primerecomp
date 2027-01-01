#include "MetroidPrime/Components/CParasiteMP1GOC.hpp"

#include "Kyoto/IFactory.hpp"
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
#include "MetroidPrime/ScriptLoader/SLdrParasiteMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CParasiteMP1GOC, 0xbe462b0e)

CParasiteMP1GOC::CParasiteMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CParasiteMP1GOC, 0xbe462b0e)

void CParasiteMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6a51b981:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x90563baf:
    OnAction_Play(mgr, msg);
    break;
  case 0xcf2ff811:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe07fc7e6:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CParasiteMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xe07fc7e6};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x6a51b981};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xcf2ff811};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x90563baf};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CParasiteMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x6a51b981:
    return kSM_Deactivate;
  case 0x90563baf:
    return kSM_Play;
  case 0xcf2ff811:
    return kSM_ToggleActive;
  case 0xe07fc7e6:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CParasiteMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xe61c57f6};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xf38748d9};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xf20e27fb};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0xa55df993};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x56495b1d};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xe1ff5b2};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x61d060b1};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x642250e2};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x390816bf};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xd026b5d8};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xc1d8b7f5};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CParasiteMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xe1ff5b2:
    return kSS_Patrol;
  case 0x390816bf:
    return kSS_MassiveDeath;
  case 0x56495b1d:
    return kSS_Retreat;
  case 0x61d060b1:
    return kSS_Dead;
  case 0x642250e2:
    return kSS_DeactivateState;
  case 0xa55df993:
    return kSS_CloseIn;
  case 0xc1d8b7f5:
    return kSS_AboutToMassivelyDie;
  case 0xd026b5d8:
    return kSS_DeathRattle;
  case 0xe61c57f6:
    return kSS_Active;
  case 0xf20e27fb:
    return kSS_Attack;
  case 0xf38748d9:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CParasiteMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_CloseIn:
  case kSS_Retreat:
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

void CParasiteMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CParasiteMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CParasiteMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CParasiteMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CParasiteMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CParasiteMP1GOC)

CGameObjectComponent* LoadParasiteMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrParasiteMP1& from = static_cast< const SLdrParasiteMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (gpResourceFactory->GetTypeById(patterned.GetAnimationParameters().GetACSFile()) != 'CHPR') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CParasiteMP1GOC >(in, info);
}

void CParasiteMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrParasiteMP1& properties = Properties< SLdrParasiteMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const float haltDelay = 0.f;
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  [[clang::noinline]] mEntity.emplace(
      static_cast< CPatternedMP1::EFlavorType >(properties.mFlavor), CEntityInfoMP1(this, kST_Parasite),
      xf, model,
      NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
      CBodyStateInfoMP1::kBT_WallWalker, properties.mMaxTelegraphReactDist, properties.mAdvanceWpRadius,
      properties.x30c_, properties.mAlignAngVel, properties.x314_, properties.mStuckTimeThreshold,
      properties.mCollisionCloseMargin, properties.mParasiteSearchRadius, properties.mParasiteSeparationDist,
      properties.mParasiteSeparationWeight, properties.mParasiteAlignmentWeight, properties.mParasiteCohesionWeight,
      properties.mDestinationSeekWeight, properties.mForwardMoveWeight, properties.mPlayerSeparationDist,
      properties.mPlayerSeparationWeight, properties.mPlayerObstructionMinDist, haltDelay, properties.mDisableMove,
      CWallCrawlerMP1::kWT_Parasite, CDamageVulnerabilityMP1::sNormalVulnerability, CDamageInfoMP1(),
      CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), 0.f,
      1.f, actor, properties.x348_, properties.x34d_, properties.x34e_);
}
