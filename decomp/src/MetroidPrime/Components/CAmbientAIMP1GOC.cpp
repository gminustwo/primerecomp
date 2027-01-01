#include "MetroidPrime/Components/CAmbientAIMP1GOC.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAmbientAIMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CAmbientAIMP1GOC, 0xa497918d)

CAmbientAIMP1GOC::CAmbientAIMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CAmbientAIMP1GOC::~CAmbientAIMP1GOC() {}

COMPONENT_TYPE_SOURCE(CAmbientAIMP1GOC, 0xa497918d)

void CAmbientAIMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2bf830a7:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x32d77688:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x39ad872b:
    OnAction_Reset(mgr, msg);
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
  case 0x78a4e6f4:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xa726db54:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xa7713516:
    OnAction_Increment(mgr, msg);
    break;
  case 0xcfbc4c6b:
    OnAction_Play(mgr, msg);
    break;
  }
}

void CAmbientAIMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CAmbientAIMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x32d77688};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x2bf830a7};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x78a4e6f4};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0xa7713516};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0x39ad872b};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa726db54};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xcfbc4c6b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CAmbientAIMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x2bf830a7:
    return kSM_Deactivate;
  case 0x32d77688:
    return kSM_Activate;
  case 0x39ad872b:
    return kSM_Reset;
  case 0x78a4e6f4:
    return kSM_Decrement;
  case 0xa726db54:
    return kSM_ToggleActive;
  case 0xa7713516:
    return kSM_Increment;
  case 0xcfbc4c6b:
    return kSM_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CAmbientAIMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x46bab81e};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x255e4c00};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x38186d1c};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xdf59c334};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x57a8c1b3};
  case kSS_InvulnDamage:
    return NScriptMsg::EScriptEvent{0x9dfb8108};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0x6fc956d2};
  case kSS_Default:
    return NScriptMsg::EScriptEvent{0x86d69e17};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CAmbientAIMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x255e4c00:
    return kSS_Inactive;
  case 0x38186d1c:
    return kSS_MaxReached;
  case 0x46bab81e:
    return kSS_Active;
  case 0x57a8c1b3:
    return kSS_Damage;
  case 0x6fc956d2:
    return kSS_ScanDone;
  case 0x86d69e17:
    return kSS_Default;
  case 0x9dfb8108:
    return kSS_InvulnDamage;
  case 0xdf59c334:
    return kSS_Dead;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CAmbientAIMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Dead:
  case kSS_Damage:
  case kSS_InvulnDamage:
  case kSS_ScanDone:
  case kSS_Default:
    return true;
  default:
    return false;
  }
}

void CAmbientAIMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAmbientAIMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAmbientAIMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAmbientAIMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAmbientAIMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAmbientAIMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAmbientAIMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAmbientAIMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAmbientAIMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrAmbientAIMP1& properties = Properties< SLdrAmbientAIMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CVector3f extent = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mCollisionExtent);
  CAABox box = NScriptLoaderUtils::GetCollisionBox(
      *info.mArea, extent, NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mCollisionOffset));
  const CMaterialListMP1 materials(kMT_Immovable, kMT_NonSolidDamageable);
  if (NeedsBoxOfModel(extent)) {
    box = model.GetAnimationData()->GetCollisionBoundsWSR_LT();
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_AmbientAI), EntityGOC()->Placement().mTransform, model, box, materials,
                  properties.mMass, NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.mHealth),
                  NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability), actor,
                  properties.mAlertRange, properties.mImpactRange, properties.mAlertAnim, properties.mImpactAnim);
  mEntity->Set_x1a8_29(properties.x1dc_);
  CMaterialFilterMP1 filter = mEntity->GetMaterialFilter();
  filter.ExcludeList().Add(kMT_NoStaticCollision);
  mEntity->SetMaterialFilter(mgr, filter);
}

COMPONENT_SIZE(CAmbientAIMP1GOC)

CGameObjectComponent* LoadAmbientAIMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrAmbientAIMP1& from = static_cast< const SLdrAmbientAIMP1& >(*info.mProperties);
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  if (gpResourceFactory->GetTypeById(anim.GetACSFile()) == '----') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CAmbientAIMP1GOC >(in, info);
}
