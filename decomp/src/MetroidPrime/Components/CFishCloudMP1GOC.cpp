#include "MetroidPrime/Components/CFishCloudMP1GOC.hpp"

#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFishCloudMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CFishCloudMP1GOC, 0x4e8a3ce2)

CFishCloudMP1GOC::CFishCloudMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CFishCloudMP1GOC::~CFishCloudMP1GOC() {}

COMPONENT_TYPE_SOURCE(CFishCloudMP1GOC, 0x4e8a3ce2)

void CFishCloudMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x29890e12:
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
  case 0x76fe6ac9:
    OnAction_Follow(mgr, msg);
    break;
  case 0xbbf4efde:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xfa0e66d6:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CFishCloudMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x29890e12};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xfa0e66d6};
  case kSM_Follow:
    return NScriptMsg::EScriptAction{0x76fe6ac9};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xbbf4efde};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CFishCloudMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x29890e12:
    return kSM_Activate;
  case 0x76fe6ac9:
    return kSM_Follow;
  case 0xbbf4efde:
    return kSM_ToggleActive;
  case 0xfa0e66d6:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CFishCloudMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xc9212614};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x935e8441};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CFishCloudMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x935e8441:
    return kSS_Inactive;
  case 0xc9212614:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CFishCloudMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CFishCloudMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFishCloudMP1GOC::OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFishCloudMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFishCloudMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFishCloudMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CFishCloudMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrFishCloudMP1& properties = Properties< SLdrFishCloudMP1 >();
  const CStaticResMPT still(properties.mModel, CScale3f(1.f, 1.f, 1.f));
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CAnimResMPT character(animation.GetACSFile(), CScale3f(1.f, 1.f, 1.f), animation.GetCharacter(),
                              animation.GetInitialAnimation(), true);
  const CActorParametersMP1 actor = CActorParametersMP1()
                                        .HotInThermal(properties.mHotInThermal)
                                        .ThermalHeat(properties.x128_)
                                        .ParticleThermalHeat(properties.x12c_);
  const CModelLightingDataMP1 lighting = CModelLightingDataMP1::FromParams(actor);
  const CModelDataMP1 model =
      animation.GetACSFile() == CObjectId::Invalid()
          ? CModelDataMP1(*this, still, lighting)
          : CModelDataMP1(mgr, *this, character, CAnimDataMP1::kTM_Unknown1, lighting);
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  [[clang::noinline]] mEntity.emplace(mgr, CEntityInfoMP1(this, kST_FishCloud), placement.mScale,
                  placement.mTransform, actor, model, character, int(properties.mNumBoids),
                  properties.mSpeed, properties.xdc_, properties.mSeparationRadius, properties.mCohesionMagnitude,
                  properties.mAlignmentWeight, properties.mSeparationMagnitude, properties.mWeaponRepelMagnitude,
                  properties.mPlayerRepelMagnitude, properties.mContainmentMagnitude, properties.mScatterVel,
                  properties.mMaxScatterAngle, properties.mWeaponRepelDampingSpeed,
                  properties.mPlayerRepelDampingSpeed, properties.mContainmentRadius, properties.mUpdateShift,
                  NTypedefToMP1Type::SLdrColorToColor4f(properties.mColor), properties.mKillable,
                  properties.mWeaponKillRadius, properties.mPart1, properties.mDeathSfx, properties.mRepelFromThreats,
                  properties.x14b_, properties.xb8_, properties.x14c_, properties.x130_, properties.xc0_,
                  properties.x14d_, properties.x134_, properties.xc8_, properties.x138_, properties.x14e_,
                  properties.x13c_, properties.x140_, properties.x144_);
}

COMPONENT_SIZE(CFishCloudMP1GOC)

CGameObjectComponent* LoadFishCloudMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrFishCloudMP1& from = static_cast< const SLdrFishCloudMP1& >(*info.mProperties);
  const uint modelType = gpResourceFactory->GetTypeById(from.mModel);
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  const uint animType = gpResourceFactory->GetTypeById(anim.GetACSFile());
  if (modelType == '----' && animType != 'CHPR') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CFishCloudMP1GOC >(in, info);
}
