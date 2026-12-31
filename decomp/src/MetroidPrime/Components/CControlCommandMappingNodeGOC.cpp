#include "MetroidPrime/Components/CControlCommandMappingNodeGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CControlCommandMappingsDefinitionGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingNode.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlReference.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlReference.hpp"

static const NScriptMsg::EScriptLink skControl = {0xbdeaa539}; // the name is a guess

COMPONENT_CASTS_SOURCE(CControlCommandMappingNodeGOC, 0xecdce2e3)

CControlCommandMappingNodeGOC::~CControlCommandMappingNodeGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingNodeGOC, 0xecdce2e3)

void CControlCommandMappingNodeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControlCommandMappingNodeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CControlCommandMappingNodeGOC::CControlCommandMappingNodeGOC(SGOComponentInfo& info)

: IControlCommandMappingGOC(info)

, mDefinitionId(kInvalidUniqueId)

, mConstructed(false) {}

void CControlCommandMappingNodeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mControl.reset();
}

void CControlCommandMappingNodeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ConstructControlCommandMapping(mgr);
}

rstl::rc_ptr< IDynamicControl > CControlCommandMappingNodeGOC::ConstructControlCommandMapping(CStateManager& mgr) {
  if (!mConstructed) {
    mConstructed = true;
    CStateManagerObject& objects = mgr.ObjectManager();
    const TUniqueId id = FindLinkedComponent_if(objects, skControl, EComponentInterfaceType(0x9042a665),
                                                NGOCUtils::CIsActiveGOCPredicate());
    if (const IControlCommandMappingGOC* mapping =
            static_cast< const IControlCommandMappingGOC* >(objects.ComponentById(id))) {
      mControl = mapping->ConstructDynamicControl(mgr);
    }
    if (CControlCommandMappingsDefinitionGOC* definition =
            CControlCommandMappingsDefinitionGOC::CastToPtr(objects.ComponentById(mDefinitionId))) {
      definition->NotifyThatChildNodeWasConstructed(mgr);
    }
    mDefinitionId = kInvalidUniqueId;
  }
  return mControl;
}

rstl::rc_ptr< IDynamicControl >
CControlCommandMappingNodeGOC::ConstructDynamicControl(CStateManager& mgr) const {
  const rstl::ncrc_ptr< SLdrDynamicControlReference > data = rstl::make_ncrc_ptr< SLdrDynamicControlReference >();
  data->mCommand = Properties< SLdrControlCommandMappingNode >().x8_;
  return rstl::make_ncrc_ptr< CDynamicControlReference >(rstl::rc_ptr< STypedefInterfaceProperties >(data));
}

bool CControlCommandMappingNodeGOC::SetParentControlCommandMappingsDefinitionId(const TUniqueId& id) {
  if (mDefinitionId == kInvalidUniqueId) {
    mDefinitionId = id;
    return true;
  }
  return false;
}

COMPONENT_CONSTRUCT(CControlCommandMappingNodeGOC)
COMPONENT_SIZE(CControlCommandMappingNodeGOC)
