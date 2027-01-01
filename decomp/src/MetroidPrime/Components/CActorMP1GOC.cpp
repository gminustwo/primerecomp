#include "MetroidPrime/Components/CActorMP1GOC.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimatedUvDataMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectIdActionPayload.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

static const NScriptMsg::EScriptLink skSL_SplineControl = {0x6de34a5}; // the name is a guess
static const EComponentInterfaceType skSplineControlInterface = EComponentInterfaceType(0x25d40ac3);

COMPONENT_CASTS_SOURCE(CActorMP1GOC, 0xb6200be6)

CActorMP1GOC::CActorMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CActorMP1GOC::~CActorMP1GOC() {}

COMPONENT_TYPE_SOURCE(CActorMP1GOC, 0xb6200be6)

void CActorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2988069c:
    OnAction_ShipS_SetAsHostileTarget(mgr, msg);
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
  case 0x767a0969:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x7ae20cd8:
    OnAction_Play(mgr, msg);
    break;
  case 0x808e57c1:
    OnAction_ShipS_SetSkinnedModel(mgr, msg, PayloadOf< SLdrObjectIdActionPayload >(msg));
    break;
  case 0xa1c627e7:
    OnAction_Reset(mgr, msg);
    break;
  case 0xa34e100f:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xcdeb03ba:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xd5883f10:
    OnAction_Increment(mgr, msg);
    break;
  case 0xdd169ff3:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

void CActorMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CActorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xa34e100f};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xdd169ff3};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x767a0969};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0xd5883f10};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0xa1c627e7};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xcdeb03ba};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x7ae20cd8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CActorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x767a0969:
    return kSM_Decrement;
  case 0x7ae20cd8:
    return kSM_Play;
  case 0xa1c627e7:
    return kSM_Reset;
  case 0xa34e100f:
    return kSM_Activate;
  case 0xcdeb03ba:
    return kSM_ToggleActive;
  case 0xd5883f10:
    return kSM_Increment;
  case 0xdd169ff3:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CActorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x5734a941};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xb1db9f08};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x80823636};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xf668d4b9};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x99b30d9e};
  case kSS_InvulnDamage:
    return NScriptMsg::EScriptEvent{0x15ae8556};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0xc396d194};
  case kSS_Default:
    return NScriptMsg::EScriptEvent{0x2f2d15e7};
  case kSS_ReflectedDamage:
    return NScriptMsg::EScriptEvent{0xdf6eb47};
  case kSS_InheritBounds:
    return NScriptMsg::EScriptEvent{0x1701f4cb};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CActorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xdf6eb47:
    return kSS_ReflectedDamage;
  case 0x15ae8556:
    return kSS_InvulnDamage;
  case 0x1701f4cb:
    return kSS_InheritBounds;
  case 0x2f2d15e7:
    return kSS_Default;
  case 0x5734a941:
    return kSS_Active;
  case 0x80823636:
    return kSS_MaxReached;
  case 0x99b30d9e:
    return kSS_Damage;
  case 0xb1db9f08:
    return kSS_Inactive;
  case 0xc396d194:
    return kSS_ScanDone;
  case 0xf668d4b9:
    return kSS_Dead;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CActorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Dead:
  case kSS_Damage:
  case kSS_InvulnDamage:
  case kSS_ScanDone:
  case kSS_Default:
  case kSS_ReflectedDamage:
  case kSS_InheritBounds:
    return true;
  default:
    return false;
  }
}

void CActorMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CActorMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

CObjectId CActorMP1GOC::GetPreferredModelAssetId(const SLdrActorMP1* properties) {
  CObjectId id = CObjectId::Invalid();
  if (properties != nullptr) {
    id = properties->mModel;
  }
  return id;
}

void CActorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrActorMP1& properties = Properties< SLdrActorMP1 >();
  CMaterialListMP1 material;
  if (properties.mImmovable) {
    material.Add(kMT_Immovable);
  }
  if (properties.mSolid) {
    material.Add(kMT_Solid);
  }
  if (properties.mCameraPassthrough) {
    material.Add(kMT_CameraPassthrough);
  }
  const CActorParametersMP1 ldrActor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const bool x223 = properties.x223_; // turns off shadows and decals
  const bool castsShadow = !x223 && properties.x226_;
  const NActorMP1::EReceiveShadowDecal shadowDecal =
      NActorMP1::EReceiveShadowDecal(x223 ? 0 : int(properties.mReceiveShadowDecal));
  const NActorMP1::EReceiveDecal decal = NActorMP1::EReceiveDecal(x223 ? 0 : int(properties.mReceiveDecal));
  const CActorParametersMP1 actor(
      ldrActor.GetLighting(), ldrActor.GetScannable(), ldrActor.GetXRay(), ldrActor.GetInfra(), ldrActor.GetFrozen(),
      ldrActor.GetVisorParameters(), ldrActor.UseGlobalRenderTime(), ldrActor.GetFadeInTime(),
      ldrActor.GetFadeOutTime(), ldrActor.GetFlag7(), ldrActor.IsHotInThermal(), ldrActor.ForceRenderUnsorted(),
      !x223 && ldrActor.GetFlag3(), !x223 && ldrActor.GetFlag4(), ldrActor.NoSortThermal(), ldrActor.GetFlag6(),
      ldrActor.GetThermalHeat(), ldrActor.GetParticleThermalHeat(), ldrActor.GetSortBias(),
      ldrActor.GetWaterSortType());
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const uint type = gpResourceFactory->GetTypeById(animation.GetACSFile());
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  CModelDataMP1 model;
  if (type == 'CHPR') {
    model = CModelDataMP1(mgr, *this, AnimResOf(animation, placement.mScale, properties.mLooping),
                          CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  } else {
    const CObjectId modelId = GetPreferredModelAssetId(&properties);
    const CVector3f& scale = placement.mScale;
    model = CModelDataMP1(*this, CStaticResMPT(modelId, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ())),
                          CModelLightingDataMP1::FromParams(actor),
                          CAnimatedUvDataMP1::FromScriptData(info.mArea->Random(), properties.x1f0_, properties.x1f8_,
                                                             CAnimatedUvDataMP1::EAllowPause(properties.x22d_)));
  }
  const CVector3f extent = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mCollisionExtent);
  const CVector3f offset = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mCollisionOffset);
  CAABox box = NScriptLoaderUtils::GetCollisionBox(*info.mArea, extent, offset);
  if (extent.GetX() < 0.f || extent.GetY() < 0.f || extent.GetZ() < 0.f || extent == CVector3f::skZeroVector) {
    if (CAnimDataMP1* const data = model.AnimationData()) {
      data->BuildPose();
      box = data->GetCollisionBoundsWSR_LT();
    } else {
      box = model.GetBounds(placement.mTransform.GetRotation());
    }
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_Actor), placement.mTransform, model, box, material, properties.mMass,
                  properties.mZMomentum, NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.mHealth),
                  NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability), actor,
                  properties.mLooping, properties.mShaderIdx, properties.mXrayAlpha, properties.mNoThermalHotZ,
                  properties.x225_, x223, castsShadow, shadowDecal, decal, properties.mScaleAdvancementDelta,
                  properties.mMaterialFlag54, properties.x229_, properties.x218_, properties.x22c_);
  mEntity->SetCallTouch(properties.x21c_);
  mEntity->SetUseInSortedLists(properties.x21d_);
  mEntity->InhibitPhysicsObjectCreation(properties.x21e_);
  if (properties.x22e_) {
    mEntity->AddPreventRenderRequest();
  }
}

void CActorMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  IMP1EntityBaseGOC::EntityLoaded(mgr, info);
  if (mEntity.valid()) {
    mEntity->SetSplineControl(FindLinkedComponent(mgr.GetObjectManager(), skSL_SplineControl, skSplineControlInterface));
  }
}

void CActorMP1GOC::OnAction_ShipS_SetAsHostileTarget(CStateManager& mgr, const CScriptMsg& msg) {
  if (mEntity.valid()) {
    mEntity->Set_x1a8_29(true);
  }
}

void CActorMP1GOC::OnAction_ShipS_SetSkinnedModel(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrObjectIdActionPayload& payload) {
  if (mEntity.valid()) {
    mEntity->SetSkinnedModel(payload.x8_);
  }
}

void* CActorMP1GOC::TypesMatch(int type) const {
  if (type == kTI_CActorMP1GOC || type == kTI_IMP1EntityBaseGOC) {
    return const_cast< CActorMP1GOC* >(this);
  }
  // Those after IMP1EntityBaseGOC derive from it.
  return type > kTI_IMP1EntityBaseGOC ? nullptr : CGameObjectComponent::TypesMatch(type);
}

COMPONENT_SIZE(CActorMP1GOC)

CGameObjectComponent* LoadActorMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrActorMP1& from = static_cast< const SLdrActorMP1& >(*info.mProperties);
  const CObjectId model = from.mModel;
  const uint modelType = gpResourceFactory->GetTypeById(model);
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  const uint animType = gpResourceFactory->GetTypeById(anim.GetACSFile());
  const bool noExtent = close_enough(NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(from.mCollisionExtent), CVector3f::skZeroVector, 0.0001f);
  if (modelType == '----' && animType == '----' && noExtent) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CActorMP1GOC >(in, info);
}
