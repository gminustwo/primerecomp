#include "MetroidPrime/Components/CGarBeetleMP1GOC.hpp"

#include "Kyoto/Animation/CStaticResMPT.hpp"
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
#include "MetroidPrime/ScriptLoader/SLdrGarBeetleMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CGarBeetleMP1GOC, 0xe8ca3ea0)

CGarBeetleMP1GOC::CGarBeetleMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CGarBeetleMP1GOC, 0xe8ca3ea0)

void CGarBeetleMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4361e919:
    OnAction_Reset(mgr, msg);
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
  case 0x66c353f5:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xa1abb164:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xb337ff9c:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CGarBeetleMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xb337ff9c};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x66c353f5};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0x4361e919};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa1abb164};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CGarBeetleMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x4361e919:
    return kSM_Reset;
  case 0x66c353f5:
    return kSM_Deactivate;
  case 0xa1abb164:
    return kSM_ToggleActive;
  case 0xb337ff9c:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CGarBeetleMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xe8de3858};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x17be8477};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xf6b9c2c7};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0x4942463d};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x1b16ec8c};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x27b6a81d};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x3ef6dbd3};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x2511edb};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xf8e2f677};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x53beb259};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x8ca21d2c};
  case kSS_MassiveFrozenDeath:
    return NScriptMsg::EScriptEvent{0x58b94280};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CGarBeetleMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2511edb:
    return kSS_DeactivateState;
  case 0x17be8477:
    return kSS_Inactive;
  case 0x1b16ec8c:
    return kSS_Retreat;
  case 0x27b6a81d:
    return kSS_Patrol;
  case 0x3ef6dbd3:
    return kSS_Dead;
  case 0x4942463d:
    return kSS_CloseIn;
  case 0x53beb259:
    return kSS_DeathRattle;
  case 0x58b94280:
    return kSS_MassiveFrozenDeath;
  case 0x8ca21d2c:
    return kSS_AboutToMassivelyDie;
  case 0xe8de3858:
    return kSS_Active;
  case 0xf6b9c2c7:
    return kSS_Attack;
  case 0xf8e2f677:
    return kSS_MassiveDeath;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CGarBeetleMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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
  case kSS_MassiveFrozenDeath:
    return true;
  default:
    return false;
  }
}

void CGarBeetleMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGarBeetleMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGarBeetleMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CGarBeetleMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGarBeetleMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CGarBeetleMP1GOC)

CGameObjectComponent* LoadGarBeetleMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrGarBeetleMP1& from = static_cast< const SLdrGarBeetleMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid() ||
      (from.mFlavor == 1 && gpResourceFactory->GetTypeById(from.mTailModel) == '----')) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CGarBeetleMP1GOC >(in, info);
}

void CGarBeetleMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrGarBeetleMP1& properties = Properties< SLdrGarBeetleMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CPatternedMP1::EFlavorType flavor = static_cast< CPatternedMP1::EFlavorType >(properties.mFlavor);
  rstl::optional_object< CStaticResMPT > tail;
  if (flavor == CPatternedMP1::kFT_One) {
    if (gpResourceFactory->GetTypeById(properties.mTailModel) == '----') {
      return;
    }
    const CVector3f& scale = EntityGOC()->Placement().mScale;
    tail = CStaticResMPT(properties.mTailModel, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ()));
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_Beetle), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), flavor,
                  static_cast< CBeetleMP1::EEntranceType >(properties.mEntranceType), properties.mInitialAttackDelay,
                  properties.mRetreatTime, NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mTouchDamage),
                  NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mPlatingVuln),
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mTailAimReference),
                  properties.x434_, NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mTailVuln),
                  properties.x444_, actor, tail);
}
