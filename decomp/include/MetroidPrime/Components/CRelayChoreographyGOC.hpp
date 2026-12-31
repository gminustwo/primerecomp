#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IChoreographyResponderGOC.hpp"
#include "types.h"

struct SLdrChoreographyColorPayload;
class SConnectionRange;

namespace NScriptMsg {

struct SOriginator;

} // namespace NScriptMsg

// Passes a choreography's colors on to those whose connection asks for that color.
class CRelayChoreographyGOC : public IChoreographyResponderGOC {
public:
  COMPONENT_CASTS(CRelayChoreographyGOC);

  CRelayChoreographyGOC(SGOComponentInfo& info);
  ~CRelayChoreographyGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void Action(CStateManager& mgr, NChoreography::EColor color) override;

  void OnAction_ActionByColor(CStateManager& mgr, const CScriptMsg& msg, const SLdrChoreographyColorPayload& payload);
  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ProcessConnectionRange(CStateManager& mgr, NChoreography::EColor color,
                              const NScriptMsg::SOriginator& originator, const SConnectionRange& connections);
};
CHECK_SIZEOF(CRelayChoreographyGOC, 0x40);
