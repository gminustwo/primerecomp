#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CDynamicControlScriptedRealDefinitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDynamicControlScriptedRealDefinitionGOC);

  CDynamicControlScriptedRealDefinitionGOC(SGOComponentInfo& info);
  ~CDynamicControlScriptedRealDefinitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetDefaultValueOnceIfActive(CStateManager& mgr);
  void SetValue(CStateManager& mgr, float value);

private:
  bool mDefaultWasSet;
};
CHECK_SIZEOF(CDynamicControlScriptedRealDefinitionGOC, 0x80);
