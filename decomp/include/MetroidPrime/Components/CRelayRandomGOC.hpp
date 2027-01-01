#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "types.h"

class CRelayRandomGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayRandomGOC);

  CRelayRandomGOC(SGOComponentInfo& info);
  ~CRelayRandomGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);

  void RelayMessages(CStateManager& mgr, const NScriptMsg::SOriginator& originator);

private:
  rstl::growable_reserved_vector< uint, 16 > mRelayed; // had their turn
  uint mLastRelayed;
};
CHECK_SIZEOF(CRelayRandomGOC, 0xc0);
