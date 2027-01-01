#include "MetroidPrime/Components/CTriggerDamageGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CApplyDamageGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skTriggerLink = {0xc38629c0};

COMPONENT_CASTS_SOURCE(CTriggerDamageGOC, 0xa9584c89)

CTriggerDamageGOC::CTriggerDamageGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mApplyDamageId(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CTriggerDamageGOC, 0xa9584c89)

COMPONENT_INTERFACE_SOURCE(CTriggerDamageGOC, 0xa9584c89)

void CTriggerDamageGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CTriggerDamageGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CTriggerDamageGOC::~CTriggerDamageGOC() {}

void CTriggerDamageGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { mObjectIdleSlot.reset(); }

void CTriggerDamageGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CTriggerDamageGOC::CacheRequiredComponents() {
  mApplyDamageId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0x3175df36));
  return mApplyDamageId != kInvalidUniqueId;
}

void CTriggerDamageGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ConnectLinkedTriggerFunctors(mgr);
}

void CTriggerDamageGOC::ConnectLinkedTriggerFunctors(CStateManager& mgr) {
  const TUniqueId triggerId =
      FindLinkedComponent(mgr.GetObjectManager(), skTriggerLink, EComponentInterfaceType(0x3f069be4));
  if (const CTouchableTriggerGOC* trigger =
          CTouchableTriggerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(triggerId))) {
    mObjectIdleSlot = const_cast< CTouchableTriggerGOC* >(trigger)->AddObjectIdleCallback(
        TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&, const float >(
            this, &CTriggerDamageGOC::OnObjectIdle));
  }
}

const CApplyDamageGOC* CTriggerDamageGOC::GetApplyDamageGOC(const CStateManager& mgr) const {
  return CApplyDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mApplyDamageId));
}

void CTriggerDamageGOC::OnObjectIdle(CStateManager& mgr, const TUniqueId& uniqueId,
                                     CTouchableTriggerGOC& touchableTriggerGOC, const float time) {
  if (IsReallyActive()) {
    const_cast< CApplyDamageGOC* >(GetApplyDamageGOC(mgr))->ApplyDamage(mgr, uniqueId, kInvalidUniqueId, rstl::optional_object< CTransform4f >());
  }
}

COMPONENT_CONSTRUCT(CTriggerDamageGOC)
COMPONENT_SIZE(CTriggerDamageGOC)
