#include "MetroidPrime/Components/CAreaAttributesMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrAreaAttributesMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CAreaAttributesMP1GOC, 0x48f8341d)

CAreaAttributesMP1GOC::CAreaAttributesMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CAreaAttributesMP1GOC::~CAreaAttributesMP1GOC() {}

COMPONENT_TYPE_SOURCE(CAreaAttributesMP1GOC, 0x48f8341d)

void CAreaAttributesMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

NScriptMsg::EScriptAction CAreaAttributesMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CAreaAttributesMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CAreaAttributesMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CAreaAttributesMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CAreaAttributesMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CAreaAttributesMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAreaAttributesMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrAreaAttributesMP1& properties = Properties< SLdrAreaAttributesMP1 >();
  const CObjectId skybox = properties.mSkybox;
  const bool showSkybox = properties.mShowSkybox;
  const NGameAreaMP1::EEnvFxType fxType = NGameAreaMP1::EEnvFxType(properties.mFxType);
  const float envFxDensity = properties.mEnvFxDensity;
  const float envFxOpacity = properties.mEnvFxOpacity;
  const float thermalHeat = properties.mThermalHeat;
  const float xrayFogDistance = properties.mXrayFogDistance;
  const float worldLightingLevel = properties.mWorldLightingLevel;
  const CScriptAreaAttributesMP1::EPhazonDamageType phazonType =
      CScriptAreaAttributesMP1::EPhazonDamageType(properties.mPhazonType);
  mEntity.emplace(CEntityInfoMP1(this, kST_AreaAttributes), showSkybox, fxType, envFxDensity, envFxOpacity, thermalHeat,
                  xrayFogDistance, worldLightingLevel, skybox, phazonType);
}

COMPONENT_SIZE(CAreaAttributesMP1GOC)

CGameObjectComponent* LoadAreaAttributesMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrAreaAttributesMP1& from = static_cast< const SLdrAreaAttributesMP1& >(*info.mProperties);
  if (from.x24_ != 1) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CAreaAttributesMP1GOC >(in, info);
}
