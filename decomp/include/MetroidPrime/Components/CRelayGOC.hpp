#pragma once

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/deque.hpp"
#include "types.h"

// Passes a message on to everyone it is connected to.
class CRelayGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayGOC);

  CRelayGOC(SGOComponentInfo& info);
  ~CRelayGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Action_SetSenderAsOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Action_SetLinkedAsOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  void SendRelayEvent(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void ProcessAction(CStateManager& mgr, const NScriptMsg::SOriginator& originator);

private:
  bool mSent;
  rstl::deque< NScriptMsg::SOriginator > mWaiting; // for its layer to become active
};
CHECK_SIZEOF(CRelayGOC, 0x80);
