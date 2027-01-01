#include "MetroidPrime/Components/CConditionGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NScriptCondition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCondition.hpp"
#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"

// The names are guesses.
static NScriptMsg::EScriptEvent skSE_Failed = {0xc4d56fde};
static NScriptMsg::EScriptEvent skSE_Passed = {0xf88877b9};
static NScriptMsg::EScriptLink skSL_Entity = {0x27631da3};
static NScriptMsg::EScriptLink skSL_OtherEntity = {0xe097f154};

COMPONENT_CASTS_SOURCE(CConditionGOC, 0x76025bb8)

COMPONENT_TYPE_SOURCE(CConditionGOC, 0x76025bb8)

COMPONENT_INTERFACE_SOURCE(CConditionGOC, 0x76025bb8)

void CConditionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x9ea6d8e1:
    OnAction_Query(mgr, msg);
    break;
  }
}

void CConditionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CConditionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CConditionGOC::CConditionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {
  const SLdrCondition& properties = Properties< SLdrCondition >();
  mConditions.reserve(properties.x8_.size());
  for (const rstl::rc_ptr< SLdrIScriptCondition >& condition : properties.x8_) {
    mConditions.push_back(IScriptCondition::BuildFromScriptData(condition));
  }
}

CConditionGOC::~CConditionGOC() {}

void CConditionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NScriptCondition::InitializeConditionList(mgr, *EntityGOC(), mConditions);
}

void CConditionGOC::OnAction_Query(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const SLdrCondition& properties = Properties< SLdrCondition >();
  const CEntityGOC* const entity =
      FindConditionEntity(mgr, NConditionGOC::EConditionEntity(properties.x30_), skSL_Entity, msg);
  if (entity != nullptr) {
    const CEntityGOC* const other =
        FindConditionEntity(mgr, NConditionGOC::EConditionEntity(properties.x34_), skSL_OtherEntity, msg);
    QueueScriptMsgs(EvaluateConditions(mgr, *entity, other) ? skSE_Passed : skSE_Failed, mgr, msg.GetOriginator());
  }
}

const CEntityGOC* CConditionGOC::FindConditionEntity(const CStateManager& mgr, NConditionGOC::EConditionEntity which,
                                                     NScriptMsg::EScriptLink link, const CScriptMsg& msg) const {
  const CGameObjectComponent* component = nullptr;
  switch (which) {
  case NConditionGOC::kCE_Linked:
    return NGOCUtils::GetRepresentativeEntity(FindLinkedObject(mgr.GetObjectManager(), link), mgr);
  case NConditionGOC::kCE_Player:
    return mgr.GameData()->GetPlayer();
  case NConditionGOC::kCE_Sender:
    component = mgr.GetObjectManager().GetComponentById(msg.GetSender());
    break;
  case NConditionGOC::kCE_Originator:
    component = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
    break;
  default:
    return nullptr;
  }
  return component != nullptr ? component->EntityGOC() : nullptr;
}

bool CConditionGOC::EvaluateConditions(CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) {
  for (const rstl::auto_ptr< IScriptCondition >& condition : mConditions) {
    if (condition.get() != nullptr && !condition->Passes(mgr, entity, other)) {
      return false;
    }
  }
  return true;
}

COMPONENT_CONSTRUCT(CConditionGOC)
COMPONENT_SIZE(CConditionGOC)
