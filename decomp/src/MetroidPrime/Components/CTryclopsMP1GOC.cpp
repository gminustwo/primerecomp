#include "MetroidPrime/Components/CTryclopsMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTryclopsMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CTryclopsMP1GOC, 0x1498ba74)

CTryclopsMP1GOC::CTryclopsMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CTryclopsMP1GOC::~CTryclopsMP1GOC() {}

COMPONENT_TYPE_SOURCE(CTryclopsMP1GOC, 0x1498ba74)

void CTryclopsMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x304a4da9:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 0x6922a2db:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x829dd9cc:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CTryclopsMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x304a4da9};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x6922a2db};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x829dd9cc};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CTryclopsMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x304a4da9:
    return kSM_Activate;
  case 0x6922a2db:
    return kSM_Deactivate;
  case 0x829dd9cc:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CTryclopsMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xe81d7be8};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x516b10ca};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x96973974};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x6a8b84ae};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xe8752848};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x15095c35};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xf787cbd1};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x35e38a1f};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x66e313a9};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CTryclopsMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x15095c35:
    return kSS_MassiveDeath;
  case 0x35e38a1f:
    return kSS_AboutToMassivelyDie;
  case 0x516b10ca:
    return kSS_Inactive;
  case 0x66e313a9:
    return kSS_Modify;
  case 0x6a8b84ae:
    return kSS_Patrol;
  case 0x96973974:
    return kSS_Retreat;
  case 0xe81d7be8:
    return kSS_Active;
  case 0xe8752848:
    return kSS_Dead;
  case 0xf787cbd1:
    return kSS_DeathRattle;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CTryclopsMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Modify:
    return true;
  default:
    return false;
  }
}

void CTryclopsMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTryclopsMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTryclopsMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CTryclopsMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CTryclopsMP1GOC)

CGameObjectComponent* LoadTryclopsMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrTryclopsMP1& from = static_cast< const SLdrTryclopsMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CTryclopsMP1GOC >(in, info);
}

void CTryclopsMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrTryclopsMP1& properties = Properties< SLdrTryclopsMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_Tryclops), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned), actor,
                  properties.mSuckForceMultiplier, properties.mSuckAngle, properties.mSuckRange,
                  properties.mLaunchSpeed);
}

