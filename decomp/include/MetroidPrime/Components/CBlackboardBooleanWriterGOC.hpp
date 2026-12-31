#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

class CBlackboardBooleanWriterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBlackboardBooleanWriterGOC);

  CBlackboardBooleanWriterGOC(SGOComponentInfo& info);
  ~CBlackboardBooleanWriterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetState(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
};
CHECK_SIZEOF(CBlackboardBooleanWriterGOC, 0x40);
