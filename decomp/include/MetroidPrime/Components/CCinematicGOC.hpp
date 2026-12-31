#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// A cinematic: shots, one after the other, and the actors in them.
class CCinematicGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCinematicGOC);

  CCinematicGOC(SGOComponentInfo& info);
  ~CCinematicGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_BookmarkCinematicShot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartOrRestartCinematic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartCinematic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceCurrentShotComplete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestartCinematic(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RestartCinematicShot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BreakCinematicLoop(CStateManager& mgr, const CScriptMsg& msg);

  void NotifyShotActive(CStateManager& mgr, TUniqueId shotId);
  void NotifyShotInactive(CStateManager& mgr, TUniqueId shotId);
  void NotifyShotOver(CStateManager& mgr, TUniqueId shotId);
  void GetCinematicActorIds(const CStateManager& mgr, rstl::vector< TUniqueId >& ids) const;

private:
  // The names of these are guesses.
  TUniqueId GetFirstShotId(const CStateManager& mgr) const;
  void PlayFirstShot(TUniqueId shotId);

  TUniqueId mCurrentShotId;
  bool mLoop; // starts over with the first shot after the last one
};
CHECK_SIZEOF(CCinematicGOC, 0x80);
