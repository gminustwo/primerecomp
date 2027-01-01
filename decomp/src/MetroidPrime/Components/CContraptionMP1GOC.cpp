#include "MetroidPrime/Components/CContraptionMP1GOC.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContraptionMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CContraptionMP1GOC, 0xb5cd58cd)

CContraptionMP1GOC::CContraptionMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CContraptionMP1GOC::~CContraptionMP1GOC() {}

COMPONENT_TYPE_SOURCE(CContraptionMP1GOC, 0xb5cd58cd)

void CContraptionMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x50f4354:
    OnAction_Play(mgr, msg);
    break;
  case 0xec5830e:
    OnAction_Reset(mgr, msg);
    break;
  case 0x15aa6937:
    OnAction_Increment(mgr, msg);
    break;
  case 0x1653f683:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x19f9d082:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x44e1ada2:
    OnAction_Deactivate_Legacy(mgr, msg);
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
  case 0xbaf895b9:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xe2101229:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CContraptionMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x19f9d082};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x44e1ada2};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x1653f683};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x15aa6937};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0xec5830e};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0xbaf895b9};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xe2101229};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x50f4354};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CContraptionMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x50f4354:
    return kSM_Play;
  case 0xec5830e:
    return kSM_Reset;
  case 0x15aa6937:
    return kSM_Increment;
  case 0x1653f683:
    return kSM_Decrement;
  case 0x19f9d082:
    return kSM_Activate;
  case 0x44e1ada2:
    return kSM_Deactivate;
  case 0xbaf895b9:
    return kSM_SetToZero;
  case 0xe2101229:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CContraptionMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xbd032b16};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x674ed5a6};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0xe4623394};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x254df1cb};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x5b8fa8bc};
  case kSS_InvulnDamage:
    return NScriptMsg::EScriptEvent{0xce725e28};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0x24180c0a};
  case kSS_Default:
    return NScriptMsg::EScriptEvent{0x1b008b74};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CContraptionMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1b008b74:
    return kSS_Default;
  case 0x24180c0a:
    return kSS_ScanDone;
  case 0x254df1cb:
    return kSS_Dead;
  case 0x5b8fa8bc:
    return kSS_Damage;
  case 0x674ed5a6:
    return kSS_Inactive;
  case 0xbd032b16:
    return kSS_Active;
  case 0xce725e28:
    return kSS_InvulnDamage;
  case 0xe4623394:
    return kSS_MaxReached;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CContraptionMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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

void CContraptionMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CContraptionMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CContraptionMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CContraptionMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CContraptionMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CContraptionMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CContraptionMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CContraptionMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CContraptionMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CContraptionMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrContraptionMP1& properties = Properties< SLdrContraptionMP1 >();
  const CEntityGOC& entity = *EntityGOC();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, entity.Placement().mScale, false),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CVector3f extent = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mCollisionExtent);
  const CVector3f offset = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mCollisionOffset);
  CAABox box = NScriptLoaderUtils::GetCollisionBox(*entity.GetArea(), extent, offset);
  const CTransform4f& xf = entity.Placement().mTransform;
  if (NeedsBoxOfModel(extent)) {
    box = model.GetBounds(xf.GetRotation());
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_ActorContraption), xf, model, box, CMaterialListMP1(kMT_Immovable, kMT_Solid),
                  properties.mMass, properties.mZMomentum,
                  NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.mHealth),
                  NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability), actor,
                  properties.x60_, properties.x70_,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mContactDamage));
  if (mEntity.valid()) {
    mEntity->Set_x1a8_29(true);
  }
}

COMPONENT_SIZE(CContraptionMP1GOC)

CGameObjectComponent* LoadContraptionMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrContraptionMP1& from = static_cast< const SLdrContraptionMP1& >(*info.mProperties);
  if (gpResourceFactory->GetTypeById(CObjectId(from.mAnimSet.mACSFile)) == '----') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CContraptionMP1GOC >(in, info);
}
