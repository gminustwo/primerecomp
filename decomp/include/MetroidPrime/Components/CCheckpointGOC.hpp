#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CCheckpointGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCheckpointGOC);

  CCheckpointGOC(SGOComponentInfo& info);
  ~CCheckpointGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetAsCheckpoint(CStateManager& mgr, const CScriptMsg& msg);
  void Think(CStateManager& mgr, float dt);
  void SendPrepareMsg(CStateManager& mgr);
  void SpawnPlayer(CStateManager& mgr);
  void FinishRespawn(CStateManager& mgr);
  CTransform4f GetRespawnTransform(CStateManager& mgr) const;
  TUniqueId GetPlayerPathId(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot; // until the player has left
};
CHECK_SIZEOF(CCheckpointGOC, 0x80);
