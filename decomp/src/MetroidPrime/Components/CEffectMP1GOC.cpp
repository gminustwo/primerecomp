#include "MetroidPrime/Components/CEffectMP1GOC.hpp"

#include "Kyoto/IFactory.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEffectMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CEffectMP1GOC, 0xb421cdcb)

CEffectMP1GOC::CEffectMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CEffectMP1GOC::~CEffectMP1GOC() {}

COMPONENT_TYPE_SOURCE(CEffectMP1GOC, 0xb421cdcb)

void CEffectMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7dcfa087:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xda662fc8:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xdbe5cb30:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CEffectMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xdbe5cb30};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x7dcfa087};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xda662fc8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CEffectMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x7dcfa087:
    return kSM_Deactivate;
  case 0xda662fc8:
    return kSM_ToggleActive;
  case 0xdbe5cb30:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CEffectMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x1d16cb78};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xbb8f6246};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0xd96d6b30};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0x1a9ec5b3};
  case kSS_Default:
    return NScriptMsg::EScriptEvent{0x87e534b4};
  case kSS_InheritBounds:
    return NScriptMsg::EScriptEvent{0x52a1fd2f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CEffectMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1a9ec5b3:
    return kSS_Modify;
  case 0x1d16cb78:
    return kSS_Active;
  case 0x52a1fd2f:
    return kSS_InheritBounds;
  case 0x87e534b4:
    return kSS_Default;
  case 0xbb8f6246:
    return kSS_Inactive;
  case 0xd96d6b30:
    return kSS_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CEffectMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Play:
  case kSS_Modify:
  case kSS_Default:
  case kSS_InheritBounds:
    return true;
  default:
    return false;
  }
}

void CEffectMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEffectMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEffectMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CEffectMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CEffectMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CLightParametersMP1 lighting =
      NTypedefToMP1Type::SLdrLighting_MP1TypedefToLightParametersMP1(Properties< SLdrEffectMP1 >().mLighting);
  const bool b2 = Properties< SLdrEffectMP1 >().xdd_ || Properties< SLdrEffectMP1 >().mDieWhenSystemsDone;
  const SLdrEffectMP1& properties = Properties< SLdrEffectMP1 >();
  const NGame::SObjectInfo& placement = EntityGOC()->Placement();
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_Effect), placement.mTransform, placement.mScale, properties.mPartId,
                  properties.mElscId, properties.mHotInThermal, b2, properties.mNoTimerUnlessAreaOccluded,
                  properties.mRebuildSystemsOnActivate, EntityGOC()->IsReallyActive(), properties.mUseRateInverseCamDist,
                  properties.mRateInverseCamDist, properties.mRateInverseCamDistRate, properties.mDuration,
                  properties.mDurationResetWhileVisible, properties.mUseRateCamDistRange,
                  properties.mRateCamDistRangeMin, properties.mRateCamDistRangeMax,
                  properties.mRateCamDistRangeFarRate, properties.mCombatVisorVisible,
                  properties.mThermalVisorVisible, properties.mXrayVisorVisible, lighting,
                  properties.mDieWhenSystemsDone, properties.xcc_, properties.xe8_, properties.xd0_, properties.xd4_,
                  properties.xd8_, properties.xde_, properties.xe9_);
}

EParticleVariableType CEffectMP1GOC::GetExternalVariableType(const CGuid& id) const {
  return mEntity->GetExternalVariableType(id);
}

SParticleVarHandle CEffectMP1GOC::GetExternalVariableHandleByType(const CGuid& id, EParticleVariableType type) const {
  return mEntity->GetExternalVariableHandleByType(id, type);
}

void CEffectMP1GOC::SetExternalVariable(const SParticleVarIntHandle& handle, int value) {
  mEntity->SetExternalVariable(handle, value);
}

void CEffectMP1GOC::SetExternalVariable(const SParticleVarRealHandle& handle, float value) {
  mEntity->SetExternalVariable(handle, value);
}

void CEffectMP1GOC::SetExternalVariable(const SParticleVarVector3Handle& handle, const CVector3f& value) {
  mEntity->SetExternalVariable(handle, value);
}

void CEffectMP1GOC::SetExternalVariable(const SParticleVarColorHandle& handle, const CColor4f16& value) {
  mEntity->SetExternalVariable(handle, value);
}

CParticleGen* CEffectMP1GOC::GetParticleGenPtr() const { return mEntity->GetParticleGenPtr(); }

COMPONENT_SIZE(CEffectMP1GOC)

CGameObjectComponent* LoadEffectMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrEffectMP1& from = static_cast< const SLdrEffectMP1& >(*info.mProperties);
  const CObjectId part = from.mPartId;
  const CObjectId elsc = from.mElscId;
  if (part == CObjectId::Invalid() && elsc == part) {
    return nullptr;
  }
  const uint partType = gpResourceFactory->GetTypeById(part);
  const uint elscType = gpResourceFactory->GetTypeById(elsc);
  if (partType == '----' && elscType == '----') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CEffectMP1GOC >(in, info);
}
