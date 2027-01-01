#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CTouchableTriggerGOC;

class CTriggerDeathFallGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTriggerDeathFallGOC);

  CTriggerDeathFallGOC(SGOComponentInfo& info);
  ~CTriggerDeathFallGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ObjectAdded(CStateManager& mgr, const TUniqueId& uniqueId, CTouchableTriggerGOC& touchableTriggerGOC);

private:
  TUniqueId mTriggerId;
  TUniqueId mSpawnPointId;
  rstl::single_ptr< ISlot > mObjectAddedSlot;
};
CHECK_SIZEOF(CTriggerDeathFallGOC, 0x80);
