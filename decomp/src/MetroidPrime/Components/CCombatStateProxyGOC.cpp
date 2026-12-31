#include "MetroidPrime/Components/CCombatStateProxyGOC.hpp"

#include "MetroidPrime/CCombatStateManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatStateConditionCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatStateProxy.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skCombatStarted = {0xd4d0ec5b};
static const NScriptMsg::EScriptEvent skCombatEnded = {0xb0961b8a};
static const NScriptMsg::EScriptEvent skConditionMet = {0xc7a2994c};
static const NScriptMsg::EScriptEvent skConditionNotMet = {0x4035b519};
static const ETypedefInterfaceType skConditionCriteria = ETypedefInterfaceType(0xa62a133d);

COMPONENT_CASTS_SOURCE(CCombatStateProxyGOC, 0x1a4bc6bd)

COMPONENT_TYPE_SOURCE(CCombatStateProxyGOC, 0x1a4bc6bd)

COMPONENT_INTERFACE_SOURCE(CCombatStateProxyGOC, 0x1a4bc6bd)

void CCombatStateProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xaa72abe:
    OnAction_ForceUpdateCombatState(mgr, msg);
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
  case 0xf180776d:
    OnAction_SetExitedCombatArea(mgr, msg);
    break;
  case 0xf20d4ba4:
    OnAction_SetEnteredCombatArea(mgr, msg);
    break;
  }
}

CCombatStateProxyGOC::CCombatStateProxyGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CCombatStateProxyGOC::Think)
, mInCombat(false) {
  const SLdrCombatStateProxy& properties = Properties< SLdrCombatStateProxy >();
  mConditionStates.reserve(properties.x8_.size());
  mConditionStates.assign(properties.x8_.size(), false);
  mConditions.reserve(properties.x8_.size());
  for (int i = 0; i < properties.x8_.size(); ++i) {
    mConditions.push_back(ICombatStateCondition::BuildFromScriptData(properties.x8_[i]));
  }
}

CCombatStateProxyGOC::~CCombatStateProxyGOC() {}

void CCombatStateProxyGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCombatStateProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() && mInCombat) {
    QueueScriptMsgs(skCombatEnded, mgr);
    mInCombat = false;
  }
  mThinkSlot.SetActive(IsReallyActive());
}

void CCombatStateProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CCombatStateProxyGOC::OnAction_SetEnteredCombatArea(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.GameData()->CombatStateManager()->SetInCombatArea(true);
  }
}

void CCombatStateProxyGOC::OnAction_SetExitedCombatArea(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.GameData()->CombatStateManager()->SetInCombatArea(false);
  }
}

void CCombatStateProxyGOC::OnAction_ForceUpdateCombatState(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    UpdateCombatState(mgr);
  }
}

void CCombatStateProxyGOC::Think(CStateManager& mgr, float dt) {
  UpdateCombatState(mgr);
}

void CCombatStateProxyGOC::UpdateCombatState(CStateManager& mgr) {
  const bool inCombat = mgr.GameData()->GetCombatStateManager()->IsInCombat();
  if (mInCombat != inCombat) {
    QueueScriptMsgs(inCombat ? skCombatStarted : skCombatEnded, mgr);
    mInCombat = inCombat;
  }
  CheckCombatStateConditions(mgr);
}

void CCombatStateProxyGOC::CheckCombatStateConditions(CStateManager& mgr) {
  for (int i = 0; i < mConditions.size(); ++i) {
    const ICombatStateCondition* const condition = mConditions[i].get();
    if (condition == nullptr) {
      continue;
    }
    const bool before = mConditionStates[i];
    const bool passes = condition->Passes(mgr);
    if (before == passes) {
      continue;
    }
    const NScriptMsg::SOriginator originator(GetUniqueId(), EntityGOC()->Placement().mTransform);
    const SConnectionRange connections =
        GetConnectionRange(passes ? skConditionMet : skConditionNotMet, skConditionCriteria);
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (condition->GetCommonData().x0_.GetId() ==
          static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId()) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
    mConditionStates[i] = passes;
  }
}

COMPONENT_CONSTRUCT(CCombatStateProxyGOC)
COMPONENT_SIZE(CCombatStateProxyGOC)
