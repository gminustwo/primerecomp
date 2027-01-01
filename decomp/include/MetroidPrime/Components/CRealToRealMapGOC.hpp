#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrRealActionPayload;

// Turns a number into another along a curve.
class CRealToRealMapGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRealToRealMapGOC);

  CRealToRealMapGOC(SGOComponentInfo& info);
  ~CRealToRealMapGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_RealInput(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CRealToRealMapGOC, 0x40);
