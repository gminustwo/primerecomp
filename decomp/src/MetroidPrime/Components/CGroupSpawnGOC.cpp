#include "MetroidPrime/Components/CGroupSpawnGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRespawnGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGroupSpawn.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_GroupSpawn = {0x050caaa5};
static const NScriptMsg::EScriptEvent skSE_GroupDespawn = {0x2fa7045e};
static const NScriptMsg::EScriptLink skSL_Member = {0x250157ab};
static const EComponentInterfaceType skRespawnInterface = EComponentInterfaceType(0x9373fec0);

COMPONENT_CASTS_SOURCE(CGroupSpawnGOC, 0x2131c235)

COMPONENT_TYPE_SOURCE(CGroupSpawnGOC, 0x2131c235)

COMPONENT_INTERFACE_SOURCE(CGroupSpawnGOC, 0x2131c235)

void CGroupSpawnGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xe32d3255:
    OnAction_JoinGroup(mgr, msg);
    break;
  }
}

void CGroupSpawnGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CGroupSpawnGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CGroupSpawnGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CGroupSpawnGOC::CGroupSpawnGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CGroupSpawnGOC::~CGroupSpawnGOC() {}

void CGroupSpawnGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NotifySpawningObjects(mgr);
}

void CGroupSpawnGOC::NotifySpawningObjects(CStateManager& mgr) {
  rstl::vector< TUniqueId > members;
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Member, skRespawnInterface, members);
  for (const TUniqueId& member : members) {
    NotifyRespawner(mgr.ObjectManager(), member);
  }
}

void CGroupSpawnGOC::NotifyRespawner(CStateManagerObject& objects, TUniqueId member) {
  CRespawnGOC* const respawn = static_cast< CRespawnGOC* >(objects.ComponentById(member));
  if (respawn != nullptr && respawn->SetSpawnGroup(GetUniqueId())) {
    mMembers[member] = respawn->IsReallyActive() ? kRA_None : kRA_Ignored;
    if (Properties< SLdrGroupSpawn >().x34_) {
      respawn->OverrideData(objects, Properties< SLdrGroupSpawn >().mSpawnOverride);
    }
  }
}

void CGroupSpawnGOC::OnAction_JoinGroup(CStateManager& mgr, const CScriptMsg& msg) {
  NotifyRespawner(mgr.ObjectManager(), msg.GetSender());
  EvaluateGroupSpawn(mgr);
  EvaluateGroupDespawn(mgr);
}

void CGroupSpawnGOC::RequestGroupSpawn(CStateManager& mgr, TUniqueId member) {
  mMembers[member] = kRA_Spawn;
  EvaluateGroupSpawn(mgr);
}

void CGroupSpawnGOC::RequestGroupDespawn(CStateManager& mgr, TUniqueId member) {
  mMembers[member] = kRA_Despawn;
  EvaluateGroupDespawn(mgr);
}

void CGroupSpawnGOC::IgnoreMember(CStateManager& mgr, TUniqueId member) {
  mMembers[member] = kRA_Ignored;
  EvaluateGroupSpawn(mgr);
  EvaluateGroupDespawn(mgr);
}

void CGroupSpawnGOC::RemoveFromGroup(CStateManager& mgr, TUniqueId member) {
  mMembers.erase(member);
  EvaluateGroupSpawn(mgr);
  EvaluateGroupDespawn(mgr);
}

void CGroupSpawnGOC::ClearMemberState(TUniqueId member) {
  mMembers[member] = kRA_None;
}

void CGroupSpawnGOC::CancelGroupRequest(CStateManager& mgr, TUniqueId member) {
  mMembers[member] = kRA_None;
  for (const rstl::pair< TUniqueId, ERequestedAction >& other : mMembers) {
    if (CRespawnGOC* const respawn = static_cast< CRespawnGOC* >(mgr.ObjectManager().ComponentById(other.first))) {
      respawn->SetGroupSpawnAllowed(false);
      respawn->SetGroupDespawnAllowed(false);
    }
  }
}

void CGroupSpawnGOC::EvaluateGroupSpawn(CStateManager& mgr) {
  for (const rstl::pair< TUniqueId, ERequestedAction >& member : mMembers) {
    if (member.second != kRA_Spawn && member.second != kRA_Ignored) {
      return;
    }
  }
  QueueScriptMsgs(skSE_GroupSpawn, mgr);
  for (const rstl::pair< TUniqueId, ERequestedAction >& member : mMembers) {
    if (CRespawnGOC* const respawn = static_cast< CRespawnGOC* >(mgr.ObjectManager().ComponentById(member.first))) {
      respawn->SetGroupSpawnAllowed(member.second == kRA_Spawn);
    }
  }
}

void CGroupSpawnGOC::EvaluateGroupDespawn(CStateManager& mgr) {
  for (const rstl::pair< TUniqueId, ERequestedAction >& member : mMembers) {
    if (member.second != kRA_Despawn && member.second != kRA_Ignored) {
      return;
    }
  }
  QueueScriptMsgs(skSE_GroupDespawn, mgr);
  for (const rstl::pair< TUniqueId, ERequestedAction >& member : mMembers) {
    if (CRespawnGOC* const respawn = static_cast< CRespawnGOC* >(mgr.ObjectManager().ComponentById(member.first))) {
      respawn->SetGroupDespawnAllowed(member.second == kRA_Despawn);
    }
  }
}

// Whether all others that aren't waiting for a despawn are there.
bool CGroupSpawnGOC::IsGroupSpawned(const CStateManagerObject& objects, TUniqueId member) const {
  for (const rstl::pair< TUniqueId, ERequestedAction >& other : mMembers) {
    if (other.first != member && uint(other.second) <= kRA_Spawn) {
      const CRespawnGOC* const respawn = static_cast< const CRespawnGOC* >(objects.GetComponentById(other.first));
      if (respawn != nullptr && !respawn->IsSpawned()) {
        return false;
      }
    }
  }
  return true;
}

COMPONENT_CONSTRUCT(CGroupSpawnGOC)
COMPONENT_SIZE(CGroupSpawnGOC)
