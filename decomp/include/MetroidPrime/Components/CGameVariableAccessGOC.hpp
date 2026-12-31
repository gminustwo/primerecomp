#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CGameVariableAccessGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGameVariableAccessGOC);

  CGameVariableAccessGOC(SGOComponentInfo& info);
  ~CGameVariableAccessGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

private:
  TFrameSignal::slot mThinkSlot;
};
CHECK_SIZEOF(CGameVariableAccessGOC, 0x80);
