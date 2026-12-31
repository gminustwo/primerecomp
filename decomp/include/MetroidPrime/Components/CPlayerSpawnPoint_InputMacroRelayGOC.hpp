#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CPlayerSpawnPoint_InputMacroRelayGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerSpawnPoint_InputMacroRelayGOC);

  CPlayerSpawnPoint_InputMacroRelayGOC(SGOComponentInfo& info);
  ~CPlayerSpawnPoint_InputMacroRelayGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TeleportAndStartPlayback(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TeleportAndStartRecording(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CPlayerSpawnPoint_InputMacroRelayGOC, 0x40);
