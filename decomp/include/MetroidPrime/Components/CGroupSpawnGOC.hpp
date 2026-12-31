#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/map.hpp"
#include "types.h"

class CStateManagerObject;

class CGroupSpawnGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGroupSpawnGOC);

  CGroupSpawnGOC(SGOComponentInfo& info);
  ~CGroupSpawnGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_JoinGroup(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void RequestGroupSpawn(CStateManager& mgr, TUniqueId member);
  void RequestGroupDespawn(CStateManager& mgr, TUniqueId member);
  void CancelGroupRequest(CStateManager& mgr, TUniqueId member);
  void ClearMemberState(TUniqueId member);
  void RemoveFromGroup(CStateManager& mgr, TUniqueId member);
  void IgnoreMember(CStateManager& mgr, TUniqueId member);
  bool IsGroupSpawned(const CStateManagerObject& objects, TUniqueId member) const;
  void NotifySpawningObjects(CStateManager& mgr);

  void NotifyRespawner(CStateManagerObject& objects, TUniqueId member);

  void EvaluateGroupSpawn(CStateManager& mgr);

  void EvaluateGroupDespawn(CStateManager& mgr);

private:
  enum ERequestedAction { kRA_None, kRA_Spawn, kRA_Despawn, kRA_Ignored }; // the names of the values are guesses

  rstl::map< TUniqueId, ERequestedAction > mMembers;
};
CHECK_SIZEOF(CGroupSpawnGOC, 0x80);
