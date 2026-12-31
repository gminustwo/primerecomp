#include "MetroidPrime/Components/CRipperMP1GOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGrappleParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRipperMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The name is a guess.
static inline CAABox BoxAround(const CVector3f& center, const CVector3f& extent) {
  const CVector3f half(CMath::FastMin(extent.GetX() * -0.5f, extent.GetX() * 0.5f),
                       CMath::FastMin(extent.GetY() * -0.5f, extent.GetY() * 0.5f),
                       CMath::FastMin(extent.GetZ() * -0.5f, extent.GetZ() * 0.5f));
  return CAABox(center + half, center - half);
}

COMPONENT_CASTS_SOURCE(CRipperMP1GOC, 0xb5d157db)

CRipperMP1GOC::CRipperMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CRipperMP1GOC::~CRipperMP1GOC() {}

COMPONENT_TYPE_SOURCE(CRipperMP1GOC, 0xb5d157db)

void CRipperMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xb2f5610:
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6db1ff95:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x7d2842ef:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xda345313:
    OnAction_Play(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CRipperMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x7d2842ef};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xb2f5610};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x6db1ff95};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xda345313};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CRipperMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xb2f5610:
    return kSM_Deactivate;
  case 0x6db1ff95:
    return kSM_ToggleActive;
  case 0x7d2842ef:
    return kSM_Activate;
  case 0xda345313:
    return kSM_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CRipperMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9062ea0};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xe13b96af};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x21110c6b};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xcb3927cf};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x59f255d0};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0xc180e40f};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x198a8f1f};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xe0c1290c};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x5b1a4a02};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CRipperMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x9062ea0:
    return kSS_Active;
  case 0x198a8f1f:
    return kSS_MassiveDeath;
  case 0x21110c6b:
    return kSS_Attack;
  case 0x59f255d0:
    return kSS_Dead;
  case 0x5b1a4a02:
    return kSS_AboutToMassivelyDie;
  case 0xc180e40f:
    return kSS_DeactivateState;
  case 0xcb3927cf:
    return kSS_Patrol;
  case 0xe0c1290c:
    return kSS_DeathRattle;
  case 0xe13b96af:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CRipperMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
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

void CRipperMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRipperMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRipperMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRipperMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRipperMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

COMPONENT_SIZE(CRipperMP1GOC)

CGameObjectComponent* LoadRipperMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrRipperMP1& from = static_cast< const SLdrRipperMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CRipperMP1GOC >(in, info);
}

void CRipperMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrRipperMP1& properties = Properties< SLdrRipperMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CPatternedInfoMP1 patterned =
      NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned);
  const CAABox box = BoxAround(properties.x33c_, properties.x330_);
  mEntity.emplace(CEntityInfoMP1(this, kST_Ripper), static_cast< CPatternedMP1::EFlavorType >(properties.mFlavor),
                  EntityGOC()->Placement().mTransform, model, patterned, actor,
                  NTypedefToMP1Type::SLdrGrappleInfo_MP1TypedefToGrappleParametersMP1(properties.mGrappleInfo), box);
}
