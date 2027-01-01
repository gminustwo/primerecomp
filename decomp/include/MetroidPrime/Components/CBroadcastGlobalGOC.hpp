#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IBroadcasterGOC.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;

class CBroadcastGlobalGOC : public IBroadcasterGOC {
public:
  COMPONENT_CASTS(CBroadcastGlobalGOC);

  CBroadcastGlobalGOC(SGOComponentInfo& info);
  ~CBroadcastGlobalGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BroadcastValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_BroadcastDeprecated(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CBroadcastGlobalGOC, 0x40);
