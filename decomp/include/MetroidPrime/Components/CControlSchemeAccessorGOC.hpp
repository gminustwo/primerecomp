#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrControlSchemeCommandIcon;
struct SLdrDataEnumValueActionPayload;

class CControlSchemeAccessorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControlSchemeAccessorGOC);

  CControlSchemeAccessorGOC(SGOComponentInfo& info);
  ~CControlSchemeAccessorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetCurrentControlScheme(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_OverrideCommandIcon(CStateManager& mgr, const CScriptMsg& msg, const SLdrControlSchemeCommandIcon& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryCurrentControlScheme(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CControlSchemeAccessorGOC, 0x40);
