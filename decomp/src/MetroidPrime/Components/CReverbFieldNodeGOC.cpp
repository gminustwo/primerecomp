#include "MetroidPrime/Components/CReverbFieldNodeGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NAudioEffectParameters.hpp"
#include "MetroidPrime/SGOComponentInstanceData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReverbFieldNode.hpp"

COMPONENT_CASTS_SOURCE(CReverbFieldNodeGOC, 0x712755e8)

COMPONENT_TYPE_SOURCE(CReverbFieldNodeGOC, 0x712755e8)

COMPONENT_INTERFACE_SOURCE(CReverbFieldNodeGOC, 0x712755e8)

void CReverbFieldNodeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2421e3b6:
    OnAction_ApplySettings(mgr, msg);
    break;
  case 0x2cebe0dc:
    OnAction_RemoveSettings(mgr, msg);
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
  }
}

void CReverbFieldNodeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

CReverbFieldNodeGOC::CReverbFieldNodeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mEnabled(Properties< SLdrReverbFieldNode >().x2a0_)
, mApplied(false)
, mReverb(NAudioEffectParameters::ConvertReverbI3DL2(Properties< SLdrReverbFieldNode >().mReverbI3DL2Settings)) {}

CReverbFieldNodeGOC::~CReverbFieldNodeGOC() {}

void CReverbFieldNodeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveSettings(mgr);
}

void CReverbFieldNodeGOC::OnAction_ApplySettings(CStateManager& mgr, const CScriptMsg& msg) {
  mEnabled = true;
  if (IsReallyActive()) {
    ApplySettings(mgr);
  }
}

void CReverbFieldNodeGOC::OnAction_RemoveSettings(CStateManager& mgr, const CScriptMsg& msg) {
  mEnabled = false;
  if (IsReallyActive()) {
    RemoveSettings(mgr);
  }
}

void CReverbFieldNodeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive() && mEnabled) {
    ApplySettings(mgr);
  }
}

void CReverbFieldNodeGOC::ApplySettings(CStateManager& mgr) {
  if (!mApplied) {
    CAudioManager::AddReverbFieldNode(GetUniqueId().Value(), EntityGOC()->GetAreaAssetId(),
                                      EntityGOC()->Placement().mTranslation, mReverb,
                                      EntityGOC()->GetInstanceData().mEditorId);
    mApplied = true;
  }
}

void CReverbFieldNodeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mEnabled) {
      ApplySettings(mgr);
    }
  } else if (!mEnabled) {
    RemoveSettings(mgr);
  }
}

void CReverbFieldNodeGOC::RemoveSettings(CStateManager& mgr) {
  if (mApplied) {
    CAudioManager::RemoveReverbFieldNode(GetUniqueId().Value(), EntityGOC()->GetAreaAssetId());
    mApplied = false;
  }
}

void CReverbFieldNodeGOC::UpdateSettings(CStateManager& mgr) {
  if (mApplied) {
    CAudioManager::UpdateReverbFieldNodePosition(GetUniqueId().Value(), EntityGOC()->GetAreaAssetId(),
                                                 EntityGOC()->Placement().mTranslation);
  }
}

COMPONENT_CONSTRUCT(CReverbFieldNodeGOC)
COMPONENT_SIZE(CReverbFieldNodeGOC)
