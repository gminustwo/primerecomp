#include "MetroidPrime/Components/CDoorMP1GOC.hpp"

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
#include "MetroidPrime/ScriptLoader/SLdrDoorMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CDoorMP1GOC, 0x564a1641)

CDoorMP1GOC::CDoorMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CDoorMP1GOC::~CDoorMP1GOC() {}

COMPONENT_TYPE_SOURCE(CDoorMP1GOC, 0x564a1641)

void CDoorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x26a02102:
  case 0x5e66506d: // or Close, Action, SetToMax, SetToZero, ToggleOpen, ToggleActive, Activate_Legacy, Deactivate_Legacy: they do the same
    OnAction_Open(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4317dd11:
    OnAction_Action(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4ade1f6c:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x6a6fc52f:
    OnAction_Close(mgr, msg);
    break;
  case 0x6aa49ce6:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x9a900367:
    OnAction_SetToMax(mgr, msg);
    break;
  case 0xa7e01bbe:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe163e332:
    OnAction_SetToZero(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CDoorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x4ade1f6c};
  case kSM_Close:
    return NScriptMsg::EScriptAction{0x6a6fc52f};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x6aa49ce6};
  case kSM_Open:
    return NScriptMsg::EScriptAction{0x26a02102};
  case kSM_SetToMax:
    return NScriptMsg::EScriptAction{0x9a900367};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0xe163e332};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xa7e01bbe};
  case kSM_UNKM18:
    return NScriptMsg::EScriptAction{0x5e66506d};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x4317dd11};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CDoorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x26a02102:
    return kSM_Open;
  case 0x4317dd11:
    return kSM_Action;
  case 0x4ade1f6c:
    return kSM_Activate;
  case 0x5e66506d:
    return kSM_UNKM18;
  case 0x6a6fc52f:
    return kSM_Close;
  case 0x6aa49ce6:
    return kSM_Deactivate;
  case 0x9a900367:
    return kSM_SetToMax;
  case 0xa7e01bbe:
    return kSM_ToggleActive;
  case 0xe163e332:
    return kSM_SetToZero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CDoorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xc4d84eb3};
  case kSS_Closed:
    return NScriptMsg::EScriptEvent{0x3c1f114f};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x8250c3a4};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x8cc44aca};
  case kSS_Open:
    return NScriptMsg::EScriptEvent{0x48d14395};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0xd5982a1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CDoorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xd5982a1:
    return kSS_ScanDone;
  case 0x3c1f114f:
    return kSS_Closed;
  case 0x48d14395:
    return kSS_Open;
  case 0x8250c3a4:
    return kSS_Inactive;
  case 0x8cc44aca:
    return kSS_MaxReached;
  case 0xc4d84eb3:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CDoorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Closed:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Open:
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CDoorMP1GOC::OnAction_Open(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDoorMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDoorMP1GOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDoorMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDoorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CDoorMP1GOC::OnAction_ToggleOpen(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDoorMP1GOC::OnAction_Close(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDoorMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDoorMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDoorMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CDoorMP1GOC)

CGameObjectComponent* LoadDoorMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrDoorMP1& from = static_cast< const SLdrDoorMP1& >(*info.mProperties);
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  if (gpResourceFactory->GetTypeById(anim.GetACSFile()) == '----') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CDoorMP1GOC >(in, info);
}

void CDoorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrDoorMP1& properties = Properties< SLdrDoorMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CVector3f orbitPos = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mOrbitPos);
  const CVector3f extent = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mCollisionExtent);
  const CVector3f offset = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mCollisionOffset);
  const float animLength = properties.mAnimationLength;
  const bool open = properties.mOpen;
  const bool projectilesCollide = properties.mProjectilesCollide;
  const bool ballDoor = properties.mBallDoor;
  const CVector3f& scale = EntityGOC()->Placement().mScale;
  const CModelDataMP1 model(mgr, *this,
                            CAnimResMPT(animation.GetACSFile(), CScale3f(scale.GetX(), scale.GetY(), scale.GetZ()),
                                        animation.GetCharacter(), CAnimResMPT::skInvalidAnimation.GetString(), false),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  CAABox box = NScriptLoaderUtils::GetCollisionBox(*info.mArea, extent, offset);
  if (extent == CVector3f::skZeroVector) {
    box = model.GetBounds(xf.GetRotation());
  }
  mEntity.emplace(CEntityInfoMP1(this, kST_Door), EntityGOC()->Placement().mTransform, model, actor, orbitPos, box,
                  open, projectilesCollide, animLength, ballDoor, properties.x175_);
}

