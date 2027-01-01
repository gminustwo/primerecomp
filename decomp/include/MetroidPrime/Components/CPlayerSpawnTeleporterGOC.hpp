#pragma once

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Takes the player to a spawn point in another room.
class CPlayerSpawnTeleporterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerSpawnTeleporterGOC);

  CPlayerSpawnTeleporterGOC(SGOComponentInfo& info);
  ~CPlayerSpawnTeleporterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Teleport(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptLink GetSpawnPointLink();
  void QueueTeleporterReachedMsg(CStateManager& mgr);

private:
  CGuid mSpawnPoint;
};
CHECK_SIZEOF(CPlayerSpawnTeleporterGOC, 0x80);
