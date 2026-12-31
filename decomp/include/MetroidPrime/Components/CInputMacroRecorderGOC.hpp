// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CInputMacroRecorderGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CInputMacroRecorderGOC);

  CInputMacroRecorderGOC(SGOComponentInfo& info);
  ~CInputMacroRecorderGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PauseRecording(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BeginRecording(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EndRecording(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CInputMacroRecorderGOC, 0x40);
