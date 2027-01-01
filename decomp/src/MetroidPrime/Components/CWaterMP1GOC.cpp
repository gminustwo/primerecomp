#include "MetroidPrime/Components/CWaterMP1GOC.hpp"

#include "Kyoto/Graphics/CWaterSceneNodeProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CLavaRenderVolumeGOC.hpp"
#include "MetroidPrime/Components/CWaterRenderVolumeGOC.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterRenderVolume.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

static const NScriptMsg::EScriptLink skSL_RenderVolume = {0x48e0bf02}; // the name is a guess

COMPONENT_CASTS_SOURCE(CWaterMP1GOC, 0x12db855d)

CWaterMP1GOC::CWaterMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CWaterMP1GOC::~CWaterMP1GOC() {}

COMPONENT_TYPE_SOURCE(CWaterMP1GOC, 0x12db855d)

void CWaterMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2063986:
    OnAction_Next(mgr, msg);
    break;
  case 0xd0e82bd:
    OnAction_Follow(mgr, msg);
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
  case 0x521904e9:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x73f4cfe8:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xbc9cca0d:
    OnAction_Action(mgr, msg);
    break;
  case 0xcdfe2ea2:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CWaterMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x521904e9};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xcdfe2ea2};
  case kSM_Follow:
    return NScriptMsg::EScriptAction{0xd0e82bd};
  case kSM_Next:
    return NScriptMsg::EScriptAction{0x2063986};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x73f4cfe8};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xbc9cca0d};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CWaterMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x2063986:
    return kSM_Next;
  case 0xd0e82bd:
    return kSM_Follow;
  case 0x521904e9:
    return kSM_Activate;
  case 0x73f4cfe8:
    return kSM_ToggleActive;
  case 0xbc9cca0d:
    return kSM_Action;
  case 0xcdfe2ea2:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CWaterMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xd8831c04};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0xbc3daa35};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0xd3a9da45};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x9de180fe};
  case kSS_Inside:
    return NScriptMsg::EScriptEvent{0xdcefffc2};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0x7ce5c17a};
  case kSS_Default:
    return NScriptMsg::EScriptEvent{0x46cca349};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CWaterMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x46cca349:
    return kSS_Default;
  case 0x7ce5c17a:
    return kSS_Play;
  case 0x9de180fe:
    return kSS_Inactive;
  case 0xbc3daa35:
    return kSS_Entered;
  case 0xd3a9da45:
    return kSS_Exited;
  case 0xd8831c04:
    return kSS_Active;
  case 0xdcefffc2:
    return kSS_Inside;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CWaterMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Entered:
  case kSS_Exited:
  case kSS_Inactive:
  case kSS_Inside:
  case kSS_Play:
  case kSS_Default:
    return true;
  default:
    return false;
  }
}

void CWaterMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaterMP1GOC::OnAction_Next(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaterMP1GOC::OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaterMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaterMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CWaterMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaterMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_CONSTRUCT(CWaterMP1GOC)
COMPONENT_SIZE(CWaterMP1GOC)

void CWaterMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CVector3f scale = NScriptLoaderUtils::GetAreaTransformedScale(*info.mArea, EntityGOC()->Placement().mScale);
  const CAABox box(-0.5f * scale, 0.5f * scale);
  const SLdrWaterMP1& properties = Properties< SLdrWaterMP1 >();
  mEntity.emplace(
      mgr, CEntityInfoMP1(this, kST_Water), EntityGOC()->Placement().mTranslation, box,
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mTrigger.mContactDamage),
      NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mTrigger.mVector),
      properties.mTrigger.mFlags | 0x7fc, properties.mThermalCold, properties.mDisplaySurface, skSL_RenderVolume,
      properties.mBumpScale, properties.mMorphInTime, properties.mMorphOutTime,
      CFluidPlaneMP1::EFluidType(properties.mFluidType), properties.x193_, properties.mAlpha, properties.x18c_,
      NTypedefToMP1Type::SLdrColorToColor4f(properties.mSplashColor),
      NTypedefToMP1Type::SLdrColorToColor4f(properties.mInsideFogColor), properties.mSplashParticle1,
      properties.mSplashParticle2, properties.mSplashParticle3, properties.mVisorRunoffParticle,
      properties.mUnmorphVisorRunoffParticle, properties.mVisorRunoffSfx, properties.mUnmorphVisorRunoffSfx,
      properties.mSplashSfx1, properties.mSplashSfx2, properties.mSplashSfx3, properties.x170_, properties.x174_,
      properties.mFogBias, properties.mFogMagnitude, properties.mFogSpeed,
      NTypedefToMP1Type::SLdrColorToColor4f(properties.mFogColor), properties.mAlphaInTime, properties.mAlphaOutTime);
}

void CWaterMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  IMP1EntityBaseGOC::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrWaterMP1 >().x192_) {
    if (CWaterRenderVolumeGOC* const volume = mEntity->WaterRenderVolume(mgr)) {
      volume->SetSurfaceRotation(EntityGOC()->GetAreaTransform().GetRotation());
    }
    if (CLavaRenderVolumeGOC* const volume = mEntity->LavaRenderVolume(mgr)) {
      volume->SetSurfaceRotation(EntityGOC()->GetAreaTransform().GetRotation());
    }
  }
}

SWaterTransitionState CWaterMP1GOC::GetWaterSurfaceTransitionState(const CStateManager& mgr) const {
  if (mEntity.valid()) {
    if (const CWaterRenderVolumeGOC* const volume = mEntity->GetWaterRenderVolume(mgr)) {
      return volume->GetTransitionState();
    }
  }
  return SWaterTransitionState();
}

void CWaterMP1GOC::SetWaterSurfaceTransitionState(CStateManager& mgr, const SWaterTransitionState& state) {
  if (mEntity.valid()) {
    if (CWaterRenderVolumeGOC* const volume = mEntity->WaterRenderVolume(mgr)) {
      volume->SetTransitionState(state);
    }
  }
}

void CWaterMP1GOC::SetFlowOverride(CStateManager& mgr, EFlowOverrideType type) {
  CWaterRenderVolumeGOC* const volume = mEntity->WaterRenderVolume(mgr);
  if (volume == nullptr) {
    return;
  }
  const CObjectId* texture;
  float force;
  float strength;
  float stepsPerSecond;
  float duration;
  switch (type) {
  case kFOT_None: {
    const SLdrWaterFlow& flow = volume->Properties< SLdrWaterRenderVolume >().mWaterMaterialData.mWaterFlow;
    texture = &flow.x0_;
    force = flow.x40_;
    strength = flow.x48_;
    stepsPerSecond = flow.x50_;
    duration = Properties< SLdrWaterMP1 >().x13c_.x1c_;
    break;
  }
  case kFOT_Morphing:
  case kFOT_Morphed: {
    const SLdrWaterFlowOverrideParams& flow =
        type == kFOT_Morphing ? Properties< SLdrWaterMP1 >().x11c_ : Properties< SLdrWaterMP1 >().x13c_;
    if (flow.x0_ == CObjectId::Invalid()) {
      return;
    }
    texture = &flow.x0_;
    force = flow.x10_;
    strength = flow.x14_;
    stepsPerSecond = flow.x18_;
    duration = flow.x1c_;
    break;
  }
  default:
    return;
  }
  volume->SetFlowMapParameters(SFlowMapUpdateData(*texture, force, strength, stepsPerSecond, duration,
                                                  EntityGOC()->GetAreaAssetId(), gpResourceStore->GetStoreId()));
}
