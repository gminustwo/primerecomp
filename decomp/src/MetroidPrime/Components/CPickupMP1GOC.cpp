#include "MetroidPrime/Components/CPickupMP1GOC.hpp"

#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPickupMP1GOC, 0x36386a69)

CPickupMP1GOC::CPickupMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPickupMP1GOC::~CPickupMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPickupMP1GOC, 0x36386a69)

void CPickupMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x410c9396:
    OnAction_ToggleActive(mgr, msg);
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
  case 0x723fa66f:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x81930b2a:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPickupMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x81930b2a};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x723fa66f};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x410c9396};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPickupMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x410c9396:
    return kSM_ToggleActive;
  case 0x723fa66f:
    return kSM_Deactivate;
  case 0x81930b2a:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPickupMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x8db5e7c3};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0x3d534bc3};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x495ac2f6};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPickupMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x3d534bc3:
    return kSS_Arrived;
  case 0x495ac2f6:
    return kSS_Inactive;
  case 0x8db5e7c3:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPickupMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CPickupMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPickupMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPickupMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPickupMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CPickupMP1GOC)

CGameObjectComponent* LoadPickupMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrPickupMP1& from = static_cast< const SLdrPickupMP1& >(*info.mProperties);
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  const uint modelType = gpResourceFactory->GetTypeById(from.mModel);
  const uint animType = gpResourceFactory->GetTypeById(anim.GetACSFile());
  if (modelType == '----' && animType == '----') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CPickupMP1GOC >(in, info);
}

void CPickupMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPickupMP1& properties = Properties< SLdrPickupMP1 >();
  const CVector3f extent = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mCollisionExtent);
  const CVector3f offset = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mCollisionOffset);
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const uint type = gpResourceFactory->GetTypeById(animation.GetACSFile());
  CAABox box = NScriptLoaderUtils::GetCollisionBox(*info.mArea, extent, offset);
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  CModelDataMP1 model;
  if (type == 'CHPR') {
    model = CModelDataMP1(mgr, *this, AnimResOf(animation, placement.mScale), CAnimDataMP1::kTM_Unknown0,
                          CModelLightingDataMP1::FromParams(actor));
  } else {
    const CVector3f& scale = placement.mScale;
    model = CModelDataMP1(*this, CStaticResMPT(properties.mModel, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ())),
                          CModelLightingDataMP1::FromParams(actor));
  }
  if (NeedsBoxOfModel(extent)) {
    box = model.GetBounds(placement.mTransform.GetRotation());
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_Pickup), EntityGOC()->Placement().mTransform, model, actor, box,
                  properties.mItemType, properties.mAmount, properties.mCapacity, properties.mPossibility,
                  properties.mLifeTime, properties.mFadeInTime, properties.mStartDelay, properties.mPickupEffect,
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.x80_), properties.x1a8_,
                  properties.x1a9_);
}
