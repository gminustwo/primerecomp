#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CChar;
class CRenderGOC;

class CPlayerActorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerActorGOC);

  CPlayerActorGOC(SGOComponentInfo& info);
  ~CPlayerActorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetNotMirrored(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetupRepresentPlayer(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetMirrored(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SyncPlayer(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetupUsingOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterThink(CStateManager& mgr, float dt);
  void SetupPlayer(CStateManager& mgr);

  void MatchPlayerState(CStateManager& mgr, const CEntityGOC& player, CRenderGOC& render, CChar& character);

private:
  // The names are guesses.
  enum { kF_Set = 1 };

  TFrameSignal::slot mAfterThinkSlot;
  uchar mReady;   // kF_Set once the player's state was copied
  uchar mPlaying; // the same while its animation plays
  bool mMirrored;
};
CHECK_SIZEOF(CPlayerActorGOC, 0xc0);
