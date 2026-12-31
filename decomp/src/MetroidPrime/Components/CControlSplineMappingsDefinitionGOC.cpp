#include "MetroidPrime/Components/CControlSplineMappingsDefinitionGOC.hpp"

#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlSplineMappingsDefinition.hpp"

COMPONENT_CASTS_SOURCE(CControlSplineMappingsDefinitionGOC, 0x682591)

CControlSplineMappingsDefinitionGOC::CControlSplineMappingsDefinitionGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CControlSplineMappingsDefinitionGOC::~CControlSplineMappingsDefinitionGOC() {}

COMPONENT_TYPE_SOURCE(CControlSplineMappingsDefinitionGOC, 0x682591)

COMPONENT_INTERFACE_SOURCE(CControlSplineMappingsDefinitionGOC, 0x682591)

void CControlSplineMappingsDefinitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CControlSplineMappingsDefinitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

// First what the mappings are based on, then their own splines. The name is a guess.
static void ApplyControlSplineMappings(CPlayerControls& controls, const SLdrControlSplineMappings& mappings,
                                       const TSLdrVector< SLdrControlSplineMappings >& all, int depth) {
  if (depth >= all.size()) {
    return; // they are based on each other
  }
  for (const CStringCRC32& base : mappings.x8_) {
    for (const SLdrControlSplineMappings& other : all) {
      if (other.x0_ == base) {
        ApplyControlSplineMappings(controls, other, all, depth + 1);
        break;
      }
    }
  }
  for (const SLdrControlSplineMapping& mapping : mappings.x30_) {
    if (int(mapping.mControlSpline) != -1) {
      controls.ControlSpline(NControlCommands::EControlSpline(mapping.mControlSpline)) = mapping.mSpline;
    }
  }
}

void CControlSplineMappingsDefinitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateControlSplines(mgr);
}

void CControlSplineMappingsDefinitionGOC::UpdateControlSplines(CStateManager& mgr) {
  if (IsReallyActive()) {
    for (const SLdrControlSplineMappings& mappings : Properties< SLdrControlSplineMappingsDefinition >().x8_) {
      for (const CDataEnumValue& scheme : mappings.x58_) {
        ApplyControlSplineMappings(CPlayerControls::PlayerControlsForControlScheme(scheme), mappings,
                                   Properties< SLdrControlSplineMappingsDefinition >().x8_, 0);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CControlSplineMappingsDefinitionGOC)
COMPONENT_SIZE(CControlSplineMappingsDefinitionGOC)
