#include "MetroidPrime/Components/CControlCommandMappingsDefinitionGOC.hpp"

#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CControlCommandMappingNodeGOC.hpp"
#include "MetroidPrime/Components/CControlSchemesDefinitionGOC.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingNode.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlCommandMappingsDefinition.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/ncrc_ptr.hpp"

static const NScriptMsg::EScriptLink skNodes = {0xdcaee159}; // the name is a guess
static const EComponentInterfaceType kMappingInterface = EComponentInterfaceType(0x9042a665);

COMPONENT_CASTS_SOURCE(CControlCommandMappingsDefinitionGOC, 0x7cdfbc83)

CControlCommandMappingsDefinitionGOC::~CControlCommandMappingsDefinitionGOC() {}

COMPONENT_TYPE_SOURCE(CControlCommandMappingsDefinitionGOC, 0x7cdfbc83)

COMPONENT_INTERFACE_SOURCE(CControlCommandMappingsDefinitionGOC, 0x7cdfbc83)

void CControlCommandMappingsDefinitionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CControlCommandMappingsDefinitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CControlCommandMappingsDefinitionGOC::CControlCommandMappingsDefinitionGOC(SGOComponentInfo& info)

: CGameObjectComponent(info)

, mSchemesDefinitionId(kInvalidUniqueId)

, mWaitingNodeCount(0)

, mNodesReady(false)

, mConstructed(false)

, mInserted(false) {}

void CControlCommandMappingsDefinitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  DestroyControlCommandMappings();
}

void CControlCommandMappingsDefinitionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (!mConstructed) {
    CStateManagerObject& objects = mgr.ObjectManager();
    NGOCIter::CLinkedComponentRange nodes = LinkedComponentRange(objects, skNodes, kMappingInterface, nullptr);
    mMappings = rstl::make_ncrc_ptr< CPlayerControls::TCommandMappings >();
    mMappings->reserve(rstl::distance(nodes.begin(), nodes.end()));
    for (TUniqueId id : nodes) {
      CControlCommandMappingNodeGOC* const node = CControlCommandMappingNodeGOC::CastToPtr(objects.ComponentById(id));
      if (node != nullptr && !node->IsConstructed() &&
          node->SetParentControlCommandMappingsDefinitionId(GetUniqueId())) {
        ++mWaitingNodeCount;
      }
    }
  }
  if (mWaitingNodeCount == 0) {
    mNodesReady = true;
  }
}

void CControlCommandMappingsDefinitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    DestroyControlCommandMappings();
  }
  ConstructControlCommandMappings(mgr);
}

void CControlCommandMappingsDefinitionGOC::ConstructControlCommandMappings(CStateManager& mgr) {
  if (!Properties< SLdrControlCommandMappingsDefinition >().x34_ && !mConstructed && IsReallyActive()) {
    CStateManagerObject& objects = mgr.ObjectManager();
    NGOCIter::CLinkedComponentRange nodes = LinkedComponentRange(objects, skNodes, kMappingInterface, nullptr);
    if (!mMappings) {
      mMappings = rstl::make_ncrc_ptr< CPlayerControls::TCommandMappings >();
      mMappings->reserve(rstl::distance(nodes.begin(), nodes.end()));
    }
    for (TUniqueId id : nodes) {
      CControlCommandMappingNodeGOC* const node = CControlCommandMappingNodeGOC::CastToPtr(objects.ComponentById(id));
      if (node != nullptr && node->IsReallyActive()) {
        mMappings->insert_unique_sorted(node->GetCommand(), node->ConstructControlCommandMapping(mgr));
      }
    }
    mConstructed = true;
  }
}

void CControlCommandMappingsDefinitionGOC::DestroyControlCommandMappings() {
  if (mMappings) {
    if (mInserted) {
      CPlayerControls::RemoveControlCommandMappings(mMappings);
    }
    mMappings.reset();
  }
  mConstructed = false;
  mInserted = false;
}

void CControlCommandMappingsDefinitionGOC::InsertControlCommandMappings(CStateManager& mgr) {
  ConstructControlCommandMappings(mgr);
  if (mConstructed) {
    const SLdrControlCommandMappingsDefinition& properties = Properties< SLdrControlCommandMappingsDefinition >();
    CPlayerControls::InsertControlCommandMappings(properties.mPriority, mMappings,
                                                  properties.x8_);
    mInserted = true;
  }
}

void CControlCommandMappingsDefinitionGOC::NotifyThatChildNodeWasConstructed(CStateManager& mgr) {
  if (--mWaitingNodeCount == 0) {
    mNodesReady = true;
    ConstructControlCommandMappings(mgr);
    if (CControlSchemesDefinitionGOC* const schemes = CControlSchemesDefinitionGOC::CastToPtr(
            mgr.ObjectManager().ComponentById(mSchemesDefinitionId))) {
      schemes->NotifyThatChildMappingDefinitionsWasConstructed(mgr);
    }
    mSchemesDefinitionId = kInvalidUniqueId;
  }
}

bool CControlCommandMappingsDefinitionGOC::ShouldWaitForNotify(const TUniqueId& id) {
  if (IsReallyActive() && !mNodesReady && mSchemesDefinitionId == kInvalidUniqueId) {
    mSchemesDefinitionId = id;
    return true;
  }
  return false;
}

COMPONENT_CONSTRUCT(CControlCommandMappingsDefinitionGOC)
COMPONENT_SIZE(CControlCommandMappingsDefinitionGOC)
