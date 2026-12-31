#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CBlackboardRealNumberWriterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBlackboardRealNumberWriterGOC);

  CBlackboardRealNumberWriterGOC(SGOComponentInfo& info);
  ~CBlackboardRealNumberWriterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CBlackboardRealNumberWriterGOC, 0x40);
