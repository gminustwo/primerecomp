#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CTouchableTriggerGOC;
class CApplyDamageGOC;

class CTriggerDamageGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTriggerDamageGOC);

  CTriggerDamageGOC(SGOComponentInfo& info);
  ~CTriggerDamageGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool CacheRequiredComponents();
  void ConnectLinkedTriggerFunctors(CStateManager& mgr);
  void OnObjectIdle(CStateManager& mgr, const TUniqueId& uniqueId, CTouchableTriggerGOC& touchableTriggerGOC,
                    const float time);
  const CApplyDamageGOC* GetApplyDamageGOC(const CStateManager& mgr) const;

private:
  rstl::single_ptr< ISlot > mObjectIdleSlot;
  TUniqueId mApplyDamageId;
};
CHECK_SIZEOF(CTriggerDamageGOC, 0x80);
