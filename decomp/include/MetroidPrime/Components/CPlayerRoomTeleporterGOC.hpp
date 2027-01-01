#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CPlayerRoomTeleporterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerRoomTeleporterGOC);

  CPlayerRoomTeleporterGOC(SGOComponentInfo& info);
  ~CPlayerRoomTeleporterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Teleport(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool IsDestinationValid(const CStateManager& mgr) const;

  bool IsDestinationLoaded(const CStateManager& mgr) const;

  const CPlayerRoomTeleporterGOC* GetDestinationTeleporter(const CStateManager& mgr) const;

  CPlayerRoomTeleporterGOC* DestinationTeleporter(const CStateManager& mgr);

  void BeginLoadingDestination(CStateManager& mgr) const;

  void SpawnPlayer(CStateManager& mgr);

private:
  // The names of the values are guesses.
  enum ETeleporterState { kTS_None, kTS_Loading, kTS_Waiting, kTS_Teleporting, kTS_Arrived };

  void SetTeleporterState(ETeleporterState state);

  TFrameSignal::slot mThinkSlot;
  ETeleporterState mState;
  float mTime;
  CObjectId mRoomToUnload;
};
CHECK_SIZEOF(CPlayerRoomTeleporterGOC, 0xc0);
