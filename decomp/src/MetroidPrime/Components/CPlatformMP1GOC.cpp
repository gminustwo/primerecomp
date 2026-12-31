#include "MetroidPrime/Components/CPlatformMP1GOC.hpp"

#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Driver = {0xe0ce68c7};
static const EComponentInterfaceType skDriverInterface = EComponentInterfaceType(0x25d40ac3);

COMPONENT_CASTS_SOURCE(CPlatformMP1GOC, 0xa12967fb)

CPlatformMP1GOC::CPlatformMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPlatformMP1GOC::~CPlatformMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPlatformMP1GOC, 0xa12967fb)

void CPlatformMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x18e8ccf3:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x21700e20:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x2302215c:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x230f90ed:
    OnAction_Next(mgr, msg);
    break;
  case 0x27de0f7c:
    OnAction_Start(mgr, msg);
    break;
  case 0x3ecdef4e:
    OnAction_Increment(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4339886f:
    OnAction_Stop(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x511ddd00:
    OnAction_Play(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xa467ebf0:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xf6d20986:
    OnAction_Reset(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPlatformMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x2302215c};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x21700e20};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x18e8ccf3};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x3ecdef4e};
  case kSM_Next:
    return NScriptMsg::EScriptAction{0x230f90ed};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0xf6d20986};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x27de0f7c};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x4339886f};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa467ebf0};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x511ddd00};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPlatformMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x18e8ccf3:
    return kSM_Decrement;
  case 0x21700e20:
    return kSM_Deactivate;
  case 0x2302215c:
    return kSM_Activate;
  case 0x230f90ed:
    return kSM_Next;
  case 0x27de0f7c:
    return kSM_Start;
  case 0x3ecdef4e:
    return kSM_Increment;
  case 0x4339886f:
    return kSM_Stop;
  case 0x511ddd00:
    return kSM_Play;
  case 0xa467ebf0:
    return kSM_ToggleActive;
  case 0xf6d20986:
    return kSM_Reset;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPlatformMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x28e11b3f};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x8b34ee2a};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0xe192cbc6};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x48bcdc05};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0xdb8148e3};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0xf8fdfef9};
  case kSS_InvulnDamage:
    return NScriptMsg::EScriptEvent{0x47f89b0};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x5662a66a};
  case kSS_Default:
    return NScriptMsg::EScriptEvent{0x28ade3c2};
  case kSS_InheritBounds:
    return NScriptMsg::EScriptEvent{0x68b8e7a3};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPlatformMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x47f89b0:
    return kSS_InvulnDamage;
  case 0x28ade3c2:
    return kSS_Default;
  case 0x28e11b3f:
    return kSS_Active;
  case 0x48bcdc05:
    return kSS_Dead;
  case 0x5662a66a:
    return kSS_Modify;
  case 0x68b8e7a3:
    return kSS_InheritBounds;
  case 0x8b34ee2a:
    return kSS_Inactive;
  case 0xdb8148e3:
    return kSS_Play;
  case 0xe192cbc6:
    return kSS_MaxReached;
  case 0xf8fdfef9:
    return kSS_Damage;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPlatformMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Dead:
  case kSS_Play:
  case kSS_Damage:
  case kSS_InvulnDamage:
  case kSS_Modify:
  case kSS_Default:
  case kSS_InheritBounds:
    return true;
  default:
    return false;
  }
}

void CPlatformMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_Next(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPlatformMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlatformMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CPlatformMP1GOC)

CGameObjectComponent* LoadPlatformMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrPlatformMP1& from = static_cast< const SLdrPlatformMP1& >(*info.mProperties);
  const CObjectId model = from.mModel;
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  const uint modelType = gpResourceFactory->GetTypeById(model);
  const uint animType = gpResourceFactory->GetTypeById(anim.GetACSFile());
  if (modelType == '----' && animType == '----') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CPlatformMP1GOC >(in, info);
}

CObjectId CPlatformMP1GOC::GetPreferredModelAssetId(const SLdrPlatformMP1* properties) {
  CObjectId id = CObjectId::Invalid();
  if (properties != nullptr) {
    id = properties->mModel;
  }
  return id;
}

void CPlatformMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPlatformMP1& properties = Properties< SLdrPlatformMP1 >();
  const CVector3f extent = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mCollisionExtent);
  const CVector3f offset = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mCollisionOffset);
  const CObjectId modelId = GetPreferredModelAssetId(&properties);
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const float speed = properties.mSpeed;
  const CObjectId dcln = properties.mDcln;
  const CHealthInfoMP1 health = NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.mHealth);
  const CDamageVulnerabilityMP1 vulnerability =
      NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability);
  const bool detectCollision = properties.mDetectCollision;
  const float xrayAlpha = properties.mXrayAlpha;
  const bool rainSplashes = properties.mRainSplashes;
  const int maxRainSplashes = properties.mMaxRainSplashes;
  const int rainGenRate = properties.mRainGenRate;
  const uint type = gpResourceFactory->GetTypeById(animation.GetACSFile());
  CAABox box = NScriptLoaderUtils::GetCollisionBox(*info.mArea, extent, offset);
  const CObjectId areaAssetId = EntityGOC()->GetAreaAssetId();
  const rstl::optional_object< TLockedToken< COBBoxCollisionTree > > collision =
      TOptionalToken< COBBoxCollisionTree >::GetObjLocked(*gpResourceStore, dcln, areaAssetId);
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  CModelDataMP1 model;
  if (type == 'CHPR') {
    model = CModelDataMP1(mgr, *this, AnimResOf(animation, placement.mScale), CAnimDataMP1::kTM_Unknown0,
                          CModelLightingDataMP1::FromParams(actor));
  } else {
    const CVector3f& scale = placement.mScale;
    model = CModelDataMP1(*this, CStaticResMPT(modelId, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ())),
                          CModelLightingDataMP1::FromParams(actor));
  }
  if (extent == CVector3f::skZeroVector) {
    box = model.GetBounds(placement.mTransform.GetRotation());
  }
  const float x1f8 = properties.x1f8_;
  mEntity.emplace(CEntityInfoMP1(this, kST_Platform), placement.mTransform, model, actor, box, speed, detectCollision,
                  health, vulnerability, collision, xrayAlpha, NActorMP1::EReceiveDecal(properties.mReceiveDecal),
                  rainSplashes, maxRainSplashes, rainGenRate, x1f8, properties.x202_, properties.x203_,
                  properties.x204_, properties.x205_, properties.x206_);
}

void CPlatformMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  IMP1EntityBaseGOC::EntityLoaded(mgr, info);
  if (mEntity.valid()) {
    mEntity->SetDriverId(FindLinkedComponent(mgr.GetObjectManager(), skSL_Driver, skDriverInterface));
  }
}
