#pragma once

#include "MetroidPrime/CConditionalTest.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

struct SLdrRelayConditional;

// Passes a message on as one of two events: whether some conditions are met.
class CRelayConditionalGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayConditionalGOC);

  CRelayConditionalGOC(SGOComponentInfo& info);
  ~CRelayConditionalGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  void SetupFromScriptData(const SLdrRelayConditional& data);
  void FindLinkedSource(const CStateManager& mgr);
  void TrySendConditionalScriptMessages(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  TUniqueId GetLinkedSourceValue(const CStateManager& mgr, NScriptMsg::EScriptLink link) const;
  bool CheckConditional(const CStateManager& mgr) const;

private:
  rstl::reserved_vector< CConditionalTest, 4 > mTests;
  bool mSendWhenLoaded;
};
CHECK_SIZEOF(CRelayConditionalGOC, 0x180);
