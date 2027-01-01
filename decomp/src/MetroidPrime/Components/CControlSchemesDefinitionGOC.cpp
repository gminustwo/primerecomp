#include "MetroidPrime/Components/CControlSchemesDefinitionGOC.hpp"

#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CControlCommandMappingsDefinitionGOC.hpp"
#include "MetroidPrime/Components/CControlSplineMappingsDefinitionGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlSchemesDefinition.hpp"

// The names are guesses.
constexpr NScriptMsg::EScriptLink kCommandMappings = {0x8f846a83};
constexpr NScriptMsg::EScriptLink kSplineMappings = {0x82d863c2};
constexpr EComponentInterfaceType kCommandMappingsInterface = EComponentInterfaceType(0x7cdfbc83);
constexpr EComponentInterfaceType kSplineMappingsInterface = EComponentInterfaceType(0x00682591);

COMPONENT_CASTS_SOURCE(CControlSchemesDefinitionGOC, 0x637e29a)

CControlSchemesDefinitionGOC::CControlSchemesDefinitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mControls(nullptr)
, mWaitingMappingCount(0) {}

CControlSchemesDefinitionGOC::~CControlSchemesDefinitionGOC() {}

COMPONENT_TYPE_SOURCE(CControlSchemesDefinitionGOC, 0x637e29a)

COMPONENT_INTERFACE_SOURCE(CControlSchemesDefinitionGOC, 0x637e29a)

void CControlSchemesDefinitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlSchemesDefinitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mControls != nullptr) {
    DestroyControlSchemes(mgr);
  }
}

void CControlSchemesDefinitionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    ConnectWithControlCommandMappingDefinitions(mgr);
  }
}

void CControlSchemesDefinitionGOC::ConnectWithControlCommandMappingDefinitions(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  NGOCIter::CLinkedComponentRange mappings =
      LinkedComponentRange(objects, kCommandMappings, kCommandMappingsInterface, nullptr);
  for (TUniqueId id : mappings) {
    CControlCommandMappingsDefinitionGOC* const mapping =
        CControlCommandMappingsDefinitionGOC::CastToPtr(objects.ComponentById(id));
    if (mapping != nullptr && mapping->ShouldWaitForNotify(GetUniqueId())) {
      ++mWaitingMappingCount;
    }
  }
  if (mWaitingMappingCount == 0) {
    InitializeControlSchemes(mgr);
  }
}

void CControlSchemesDefinitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mControls == nullptr) {
      InitializeControlSchemes(mgr);
    }
  } else if (mControls != nullptr) {
    DestroyControlSchemes(mgr);
  }
}

void CControlSchemesDefinitionGOC::InitializeControlSchemes(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  {
    NGOCIter::CLinkedComponentRange mappings =
        LinkedComponentRange(objects, kCommandMappings, kCommandMappingsInterface, nullptr);
    for (TUniqueId id : mappings) {
      if (CControlCommandMappingsDefinitionGOC* const mapping =
              CControlCommandMappingsDefinitionGOC::CastToPtr(objects.ComponentById(id))) {
        mapping->InsertControlCommandMappings(mgr);
      }
    }
  }
  const SLdrControlSchemesDefinition& properties = Properties< SLdrControlSchemesDefinition >();
  mControls = &properties.mGameControlsContainer;
  CPlayerControls::InsertGameControlsContainer(AsReal(properties.x58_), properties.mGameControlsContainer);
  NGOCIter::CLinkedComponentRange splines =
      LinkedComponentRange(objects, kSplineMappings, kSplineMappingsInterface, nullptr);
  for (TUniqueId id : splines) {
    if (CControlSplineMappingsDefinitionGOC* const mapping =
            CControlSplineMappingsDefinitionGOC::CastToPtr(objects.ComponentById(id))) {
      mapping->UpdateControlSplines(mgr);
    }
  }
}

void CControlSchemesDefinitionGOC::DestroyControlSchemes(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  NGOCIter::CLinkedComponentRange mappings =
      LinkedComponentRange(objects, kCommandMappings, kCommandMappingsInterface, nullptr);
  for (TUniqueId id : mappings) {
    if (CControlCommandMappingsDefinitionGOC* const mapping =
            CControlCommandMappingsDefinitionGOC::CastToPtr(objects.ComponentById(id))) {
      mapping->DestroyControlCommandMappings();
    }
  }
  CPlayerControls::RemoveGameControlsContainer(*mControls);
  mControls = nullptr;
}

void CControlSchemesDefinitionGOC::NotifyThatChildMappingDefinitionsWasConstructed(CStateManager& mgr) {
  if (--mWaitingMappingCount == 0) {
    InitializeControlSchemes(mgr);
  }
}

COMPONENT_CONSTRUCT(CControlSchemesDefinitionGOC)
COMPONENT_SIZE(CControlSchemesDefinitionGOC)
