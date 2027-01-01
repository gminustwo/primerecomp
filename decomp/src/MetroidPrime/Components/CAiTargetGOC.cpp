#include "MetroidPrime/Components/CAiTargetGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"

COMPONENT_CASTS_SOURCE(CAiTargetGOC, 0x9e20d0af)

COMPONENT_TYPE_SOURCE(CAiTargetGOC, 0x9e20d0af)

COMPONENT_INTERFACE_SOURCE(CAiTargetGOC, 0x9e20d0af)

CAiTargetGOC::CAiTargetGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mTargetTypes(GetProperties().mAiTargetType.mTypes) {}

CAiTargetGOC::~CAiTargetGOC() {}

void CAiTargetGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive() && mTargetTypes.AnyBitsSet()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_AiTargets)->AddObject(mgr.ObjectManager(), *this, false);
  }
}

void CAiTargetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAiTargetGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive() && mTargetTypes.AnyBitsSet()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_AiTargets)->UpdateObjectInList(mgr.ObjectManager(), *this,
                                                                                         NGameObjectList::kU_OnlyAdd);
  } else {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_AiTargets)->RemoveObject(*this);
  }
}

void CAiTargetGOC::OnAction_Delete(CStateManager&, const CScriptMsg&) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_AiTargets)->RemoveObject(*this);
}

NGeneration::EResetResult CAiTargetGOC::ResetForGeneration(CStateManager&, const NGeneration::SGenerateOptions&) {
  return NGeneration::EResetResult(0);
}

COMPONENT_CONSTRUCT(CAiTargetGOC)
COMPONENT_SIZE(CAiTargetGOC)
