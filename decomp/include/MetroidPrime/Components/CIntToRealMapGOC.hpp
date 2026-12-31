#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrIntActionPayload;

// Turns a whole number into another number along a curve.
class CIntToRealMapGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CIntToRealMapGOC);

  CIntToRealMapGOC(SGOComponentInfo& info);
  ~CIntToRealMapGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_IntInput(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CIntToRealMapGOC, 0x40);
