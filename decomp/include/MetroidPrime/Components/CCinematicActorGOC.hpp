#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

struct SLdrPlayAnimByNamePayload;
class ICinematicActorRepresentation;

// An actor of a cinematic: looks like the one it stands for and plays an animation in its place.
class CCinematicActorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCinematicActorGOC);

  CCinematicActorGOC(SGOComponentInfo& info);
  ~CCinematicActorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SyncCharacter(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayAnimByName(CStateManager& mgr, const CScriptMsg& msg, const SLdrPlayAnimByNamePayload& payload);
  void OnAction_ResetToInitialTransform(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetMirrored(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetNotMirrored(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetupCharacter(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptAction GetSetupCharacterAction();
  static NScriptMsg::EScriptAction GetPlayAnimByNameAction();

  void AfterThink(CStateManager& mgr, float dt);

private:
  void SetupCharacter(CStateManager& mgr);
  inline void TellRenderer(NScriptMsg::EScriptAction action);
  inline void StartPlaying(CStateManager& mgr);

  TFrameSignal::slot mAfterThinkSlot;
  rstl::auto_ptr< ICinematicActorRepresentation > mRepresentation;
  bool mMirrored;
  TUniqueId mRenderId;
  TUniqueId mRepresentedId; // whom it stands for
};
CHECK_SIZEOF(CCinematicActorGOC, 0xc0);
