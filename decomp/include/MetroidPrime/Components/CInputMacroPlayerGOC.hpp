#pragma once

#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CInputMacro;
class CObjectId;

// // Plays a recording of a controller's buttons. Without its recorder the game does nothing with it any more.
class CInputMacroPlayerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CInputMacroPlayerGOC);

  CInputMacroPlayerGOC(SGOComponentInfo& info);
  ~CInputMacroPlayerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_UnpauseMacro(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PauseMacro(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopMacro(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PlayMacro(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  float GetInputMacroDuration() const;

  void UpdateInputMacroToken();

  void OnMacroPlaybackStopped(const CObjectId& macro);

private:
  bool mStopped;
  rstl::single_ptr< ISlot > mPlaybackSlot; // the name is a guess
  rstl::optional_object< TLockedToken< CInputMacro > > mMacro;
  TFrameSignal::slot mThinkSlot;
};
CHECK_SIZEOF(CInputMacroPlayerGOC, 0xc0);
