#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;

class CEnumToRealMapGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CEnumToRealMapGOC);

  CEnumToRealMapGOC(SGOComponentInfo& info);
  ~CEnumToRealMapGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_EnumInput(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CEnumToRealMapGOC, 0x40);
