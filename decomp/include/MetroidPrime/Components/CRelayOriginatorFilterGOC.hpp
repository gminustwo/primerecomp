#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Passes a message on as one of two events: whether it began with an object that is wanted.
class CRelayOriginatorFilterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayOriginatorFilterGOC);

  CRelayOriginatorFilterGOC(SGOComponentInfo& info);
  ~CRelayOriginatorFilterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool IsLinkedTo(const CStateManager& mgr, const CEntityGOC& entity) const; // the name is a guess; the game inlines it
};
CHECK_SIZEOF(CRelayOriginatorFilterGOC, 0x40);
