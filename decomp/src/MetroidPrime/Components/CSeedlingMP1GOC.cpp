#include "MetroidPrime/Components/CSeedlingMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSeedlingMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CSeedlingMP1GOC, 0xb6b2691)

CSeedlingMP1GOC::CSeedlingMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSeedlingMP1GOC::~CSeedlingMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSeedlingMP1GOC, 0xb6b2691)

void CSeedlingMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7b0d014f:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x8bbd6810:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xfac7e875:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CSeedlingMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x8bbd6810};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xfac7e875};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x7b0d014f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSeedlingMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x7b0d014f:
    return kSM_ToggleActive;
  case 0x8bbd6810:
    return kSM_Activate;
  case 0xfac7e875:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSeedlingMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x910df974};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xbcd241be};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x545d9438};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x8af1ea64};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x816e0cee};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xf6a44305};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSeedlingMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x545d9438:
    return kSS_Patrol;
  case 0x816e0cee:
    return kSS_MassiveDeath;
  case 0x8af1ea64:
    return kSS_Dead;
  case 0x910df974:
    return kSS_Active;
  case 0xbcd241be:
    return kSS_Inactive;
  case 0xf6a44305:
    return kSS_DeathRattle;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSeedlingMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
    return true;
  default:
    return false;
  }
}

void CSeedlingMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSeedlingMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSeedlingMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSeedlingMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CSeedlingMP1GOC)

CGameObjectComponent* LoadSeedlingMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrSeedlingMP1& from = static_cast< const SLdrSeedlingMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CSeedlingMP1GOC >(in, info);
}

void CSeedlingMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSeedlingMP1& properties = Properties< SLdrSeedlingMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_Seedling), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  properties.mNeedleModel, properties.mWeaponId,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mDeathDamage), properties.x370_,
                  properties.x374_, properties.x378_, properties.x37c_);
}

