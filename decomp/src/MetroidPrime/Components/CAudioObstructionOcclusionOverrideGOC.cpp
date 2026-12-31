#include "MetroidPrime/Components/CAudioObstructionOcclusionOverrideGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioObstructionOcclusionOverride.hpp"

COMPONENT_CASTS_SOURCE(CAudioObstructionOcclusionOverrideGOC, 0x135c010e)

CAudioObstructionOcclusionOverrideGOC::CAudioObstructionOcclusionOverrideGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mObstructionDisabled(false), mOcclusionDisabled(false) {}

CAudioObstructionOcclusionOverrideGOC::~CAudioObstructionOcclusionOverrideGOC() {}

COMPONENT_TYPE_SOURCE(CAudioObstructionOcclusionOverrideGOC, 0x135c010e)

COMPONENT_INTERFACE_SOURCE(CAudioObstructionOcclusionOverrideGOC, 0x135c010e)

void CAudioObstructionOcclusionOverrideGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
void CAudioObstructionOcclusionOverrideGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  Remove();
}

void CAudioObstructionOcclusionOverrideGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  if (IsReallyActive()) {
    Apply();
  }
}

void CAudioObstructionOcclusionOverrideGOC::Apply() {
  const SLdrAudioObstructionOcclusionOverride& properties = Properties< SLdrAudioObstructionOcclusionOverride >();
  if (!mObstructionDisabled && properties.x8_) {
    CAudioManager::IncrementDisableObstruction();
    mObstructionDisabled = true;
  }
  if (!mOcclusionDisabled && Properties< SLdrAudioObstructionOcclusionOverride >().x9_) {
    CAudioManager::IncrementDisableOcclusion();
    mOcclusionDisabled = true;
  }
}

void CAudioObstructionOcclusionOverrideGOC::Remove() {
  if (mObstructionDisabled) {
    CAudioManager::DecrementDisableObstruction();
    mObstructionDisabled = false;
  }
  if (mOcclusionDisabled) {
    CAudioManager::DecrementDisableOcclusion();
    mOcclusionDisabled = false;
  }
}

void CAudioObstructionOcclusionOverrideGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Apply();
  } else {
    Remove();
  }
}
COMPONENT_CONSTRUCT(CAudioObstructionOcclusionOverrideGOC)
COMPONENT_SIZE(CAudioObstructionOcclusionOverrideGOC)
