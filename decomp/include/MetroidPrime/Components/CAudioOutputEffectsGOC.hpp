#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CAudioOutputEffectsGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioOutputEffectsGOC);

  CAudioOutputEffectsGOC(SGOComponentInfo& info);
  ~CAudioOutputEffectsGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ApplySettings(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryCurrentDevice(CStateManager& mgr, const CScriptMsg& msg);
  void SendEffects();

};
CHECK_SIZEOF(CAudioOutputEffectsGOC, 0x40);
