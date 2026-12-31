#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Starts and stops the music.
class CMusicSystemTransportGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMusicSystemTransportGOC);

  CMusicSystemTransportGOC(SGOComponentInfo& info);
  ~CMusicSystemTransportGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_FadeOutAndPause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_FadeOutAndReset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);

  void NotifyActionCompleted(CStateManager& mgr);

private:
  NScriptMsg::EScriptEvent mWhenCompleted;
};
CHECK_SIZEOF(CMusicSystemTransportGOC, 0x80);
