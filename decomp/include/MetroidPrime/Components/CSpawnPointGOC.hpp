#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Typedefs/SpawnPointBehavior/ISpawnPointBehavior.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrSpawnActionPayload;

namespace NSpawnPointGOC {
enum ESpawnType : int { kST_Respawn, kST_Teleport };
} // namespace NSpawnPointGOC

class ISlot;

class CSpawnPointGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSpawnPointGOC);

  CSpawnPointGOC(SGOComponentInfo& info);
  ~CSpawnPointGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaLoadedCallback(CStateManager& mgr) override;

  void OnAction_SetAsRespawnPoint(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetAsDeathFallSpawnPoint(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Spawn(CStateManager& mgr, const CScriptMsg& msg, const SLdrSpawnActionPayload& payload);

  NScriptMsg::EScriptAction GetSpawnAction();
  NScriptMsg::EScriptEvent GetRespawnedFromDeathEvent();
  void SetupSpawn(CStateManager& mgr, const NSpawnPointGOC::ESpawnType& spawnType);
  rstl::single_ptr< ISlot > ConnectToOnSpawnSignal(const TFunctorR< void, CStateManager& >& callback);
  TUniqueId GetLookAtPointEntityId(const CStateManager& mgr) const;
  void DoRespawn(CStateManager& mgr);
  void DoTeleportSpawn(CStateManager& mgr);
  void DoSpawn(CStateManager& mgr, const NSpawnPointGOC::ESpawnType& spawnType);
  void PostSpawn(CStateManager& mgr);

private:
  rstl::auto_ptr< ISpawnPointBehavior > mBehavior;
  TSignalR< void, CStateManager& > mOnSpawn;
};
CHECK_SIZEOF(CSpawnPointGOC, 0x80);
