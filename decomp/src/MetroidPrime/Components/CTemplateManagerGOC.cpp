#include "MetroidPrime/Components/CTemplateManagerGOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCIter.hpp"

static NScriptMsg::EScriptAction skTemplateActivationChanged = {'TACT'}; // the name is a guess
static NScriptMsg::EScriptLink skEntities = {'COMP'};
static const EComponentInterfaceType kEntityInterface = EComponentInterfaceType(0x749749f1);

CTemplateManagerGOC::CTemplateManagerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CTemplateManagerGOC::~CTemplateManagerGOC() {}

COMPONENT_TYPE_SOURCE(CTemplateManagerGOC, 0xd645278a)

COMPONENT_INTERFACE_SOURCE(CTemplateManagerGOC, 0xd645278a)

void CTemplateManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTemplateManagerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (!IsReallyActive()) {
    CTemplateManagerGOC::OnActivationStateChange(mgr, CScriptMsg::Invalid());
  }
}

void CTemplateManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  CStateManagerObject& objects = mgr.ObjectManager();
  NGOCIter::CLinkedComponentRange entities = LinkedComponentRange(objects, skEntities, kEntityInterface, nullptr);
  for (TUniqueId id : entities) {
    CGameObjectComponent* const component = objects.ComponentById(id);
    CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity != nullptr) {
      entity->SetTemplateActive(objects, active);
    }
  }
  // Only once all of them know it.
  for (TUniqueId id : entities) {
    CGameObjectComponent* const component = objects.ComponentById(id);
    CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity != nullptr) {
      entity->OnActivationStateChange(
          mgr, CScriptMsg::Create(skTemplateActivationChanged, GetUniqueId(), id,
                                  rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
    }
  }
}

TUniqueId CTemplateManagerGOC::GetFirstEntityWithFlag(CStateManager& mgr, CEntityGOC::EEntityFlag flag) const {
  CStateManagerObject& objects = mgr.ObjectManager();
  NGOCIter::CLinkedComponentRange entities = LinkedComponentRange(objects, skEntities, kEntityInterface, nullptr);
  for (TUniqueId id : entities) {
    CGameObjectComponent* const component = objects.ComponentById(id);
    CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity != nullptr && entity->HasAnyFlag(1 << flag)) {
      return id;
    }
  }
  return kInvalidUniqueId;
}

void CTemplateManagerGOC::GetAllEntitiesWithFlag(CStateManager& mgr, CEntityGOC::EEntityFlag flag,
                                                 rstl::vector< TUniqueId >& out) const {
  CStateManagerObject& objects = mgr.ObjectManager();
  NGOCIter::CLinkedComponentRange entities = LinkedComponentRange(objects, skEntities, kEntityInterface, nullptr);
  for (TUniqueId id : entities) {
    CGameObjectComponent* const component = objects.ComponentById(id);
    CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity != nullptr && entity->HasAnyFlag(1 << flag)) {
      out.push_back(id);
    }
  }
}

NGeneration::EResetResult CTemplateManagerGOC::ResetForGeneration(CStateManager& mgr,
                                                                  const NGeneration::SGenerateOptions& options) {
  return NGeneration::kRR_Ready;
}

COMPONENT_CONSTRUCT(CTemplateManagerGOC)
COMPONENT_SIZE(CTemplateManagerGOC)
