#include "MetroidPrime/Components/CRumbleSensoryDefinitionGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRumbleSensoryDefinition.hpp"

COMPONENT_CASTS_SOURCE(CRumbleSensoryDefinitionGOC, 0x1f0afab0)

COMPONENT_TYPE_SOURCE(CRumbleSensoryDefinitionGOC, 0x1f0afab0)

COMPONENT_INTERFACE_SOURCE(CRumbleSensoryDefinitionGOC, 0x1f0afab0)

void CRumbleSensoryDefinitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CRumbleSensoryDefinitionGOC::CRumbleSensoryDefinitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CRumbleSensoryDefinitionGOC::~CRumbleSensoryDefinitionGOC() {}

void CRumbleSensoryDefinitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  DestroyRumbleSensoryDefinition(mgr);
}

void CRumbleSensoryDefinitionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  if (IsReallyActive()) {
    ConstructRumbleSensoryDefinition(mgr);
  }
}

void CRumbleSensoryDefinitionGOC::ConstructRumbleSensoryDefinition(CStateManager& mgr) {
  const SLdrRumbleSensoryDefinition& data = Properties< SLdrRumbleSensoryDefinition >();
  typedef rstl::rc_ptr_private::rc_ptr_emplace_control_block< CRumbleManager::SSensoryDefinition > TBlock;
  TBlock* const block = NEW TBlock(1, data.x8_, data.x40_, data.x78_, data.xb0_, data.xec_, data.xf0_);
  mDefinition = rstl::rc_ptr< CRumbleManager::SSensoryDefinition >(block->get_object(), block);
  mgr.RumbleManagers()->AddSensoryDefinition(NPlayerState::kPI_First,
                                             Properties< SLdrRumbleSensoryDefinition >().xe8_, mDefinition);
}

void CRumbleSensoryDefinitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ConstructRumbleSensoryDefinition(mgr);
  } else {
    DestroyRumbleSensoryDefinition(mgr);
  }
}

void CRumbleSensoryDefinitionGOC::DestroyRumbleSensoryDefinition(CStateManager& mgr) {
  if (mDefinition.get() != nullptr) {
    mgr.RumbleManagers()->RemoveSensoryDefinition(NPlayerState::kPI_First, mDefinition);
    mDefinition = rstl::rc_ptr< CRumbleManager::SSensoryDefinition >();
  }
}

COMPONENT_CONSTRUCT(CRumbleSensoryDefinitionGOC)
COMPONENT_SIZE(CRumbleSensoryDefinitionGOC)
