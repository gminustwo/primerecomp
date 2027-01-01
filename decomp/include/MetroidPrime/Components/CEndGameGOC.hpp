// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CEndGameGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CEndGameGOC);

  CEndGameGOC(SGOComponentInfo& info);
  ~CEndGameGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CompleteGame(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EndGame(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CEndGameGOC, 0x40);
