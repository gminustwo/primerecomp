#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

class CBoolToRealMapGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBoolToRealMapGOC);

  CBoolToRealMapGOC(SGOComponentInfo& info);
  ~CBoolToRealMapGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_BoolInput(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CBoolToRealMapGOC, 0x40);
