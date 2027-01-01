#include "MetroidPrime/Components/CDebrisMP1GOC.hpp"

#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebrisMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CDebrisMP1GOC, 0xe7a0171)

CDebrisMP1GOC::CDebrisMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CDebrisMP1GOC::~CDebrisMP1GOC() {}

COMPONENT_TYPE_SOURCE(CDebrisMP1GOC, 0xe7a0171)

void CDebrisMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x96e8a55f:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xe0e0862a:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xf22812ba:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CDebrisMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x96e8a55f};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe0e0862a};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xf22812ba};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CDebrisMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x96e8a55f:
    return kSM_Activate;
  case 0xe0e0862a:
    return kSM_Deactivate;
  case 0xf22812ba:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CDebrisMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x23e61091};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0x6ab60315};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x63054b44};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x7fadc74a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CDebrisMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x23e61091:
    return kSS_Active;
  case 0x63054b44:
    return kSS_Inactive;
  case 0x6ab60315:
    return kSS_Arrived;
  case 0x7fadc74a:
    return kSS_Zero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CDebrisMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

void CDebrisMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CDebrisMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDebrisMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDebrisMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CDebrisMP1GOC)

CGameObjectComponent* LoadDebrisMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrDebrisMP1& from = static_cast< const SLdrDebrisMP1& >(*info.mProperties);
  if (gpResourceFactory->GetTypeById(from.mModel) == '----') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CDebrisMP1GOC >(in, info);
}

void CDebrisMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrDebrisMP1& properties = Properties< SLdrDebrisMP1 >();
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CVector3f& scale = EntityGOC()->Placement().mScale;
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_Debris), EntityGOC()->Placement().mTransform,
                  CModelDataMP1(*this, CStaticResMPT(properties.mModel, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ())),
                                CModelLightingDataMP1::FromParams(actor)),
                  actor, properties.mParticleId,
                  NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mParticleScale), properties.mZImpulse,
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mVelocity),
                  NTypedefToMP1Type::SLdrColorToColor4f(properties.mEndsColor), properties.mMass,
                  properties.mRestitution, properties.mDuration, CScriptDebrisMP1::EScaleType(properties.mScaleType),
                  properties.x14d_, properties.mRandomAngImpulse);
}

