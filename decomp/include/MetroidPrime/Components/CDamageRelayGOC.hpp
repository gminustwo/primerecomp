#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CDamageInfo;
class CDamageResult;

class CDamageRelayGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDamageRelayGOC);

  CDamageRelayGOC(SGOComponentInfo& info);
  ~CDamageRelayGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  void OnDamaged(CStateManager& mgr, const TUniqueId attacker, const CDamageInfo& damage, const CDamageResult& result);
};
CHECK_SIZEOF(CDamageRelayGOC, 0x40);
