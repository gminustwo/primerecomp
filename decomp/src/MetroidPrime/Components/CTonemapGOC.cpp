#include "MetroidPrime/Components/CTonemapGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTonemap.hpp"

COMPONENT_CASTS_SOURCE(CTonemapGOC, 0xddea916d)

CTonemapGOC::~CTonemapGOC() {}

COMPONENT_TYPE_SOURCE(CTonemapGOC, 0xddea916d)

COMPONENT_INTERFACE_SOURCE(CTonemapGOC, 0xddea916d)

void CTonemapGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CTonemapGOC::CTonemapGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

void CTonemapGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.SceneManager()->PostFXManager()->UnregisterTonemapObject(*this);
}

void CTonemapGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
      CGameArea::TManagerCallback(static_cast< CGameObjectComponent* >(this), &CGameObjectComponent::AreaLoadedCallback));
}

void CTonemapGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildTonemapParams();
  UpdateTonemapRegistration(mgr, IsReallyActive());
}

void CTonemapGOC::RebuildTonemapParams() {
  const SLdrTonemap& properties = Properties< SLdrTonemap >();
  mParams = STonemapParams(properties.xc_, properties.x10_, properties.x14_, properties.x18_, properties.x1c_);
  mEvalParams = NTonemap::build_tonemap_eval_params(mParams);
}

void CTonemapGOC::UpdateTonemapRegistration(CStateManager& mgr, bool active) {
  CPostFXManager* postFXManager = mgr.SceneManager()->PostFXManager();
  if (active) {
    postFXManager->RegisterTonemapObject(*this);
  } else {
    postFXManager->UnregisterTonemapObject(*this);
  }
}

void CTonemapGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateTonemapRegistration(mgr, IsReallyActive());
}

int CTonemapGOC::GetPriority() const { return Properties< SLdrTonemap >().x8_; }

const STonemapParams& CTonemapGOC::GetParams() const { return mParams; }

const STonemapEvalParams& CTonemapGOC::GetEvalParams() const { return mEvalParams; }

COMPONENT_CONSTRUCT(CTonemapGOC)
COMPONENT_SIZE(CTonemapGOC)
