#include "MetroidPrime/Components/CDamageRelayGOC.hpp"

#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageRelay.hpp"

// The names of the links are guesses.
static const NScriptMsg::EScriptLink skSL_DamageSource = {0x477e68c3};
static const NScriptMsg::EScriptLink skSL_DamageTarget = {0x57b63a2c};

COMPONENT_CASTS_SOURCE(CDamageRelayGOC, 0x75c4e493)

CDamageRelayGOC::CDamageRelayGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CDamageRelayGOC::~CDamageRelayGOC() {}

COMPONENT_TYPE_SOURCE(CDamageRelayGOC, 0x75c4e493)

COMPONENT_INTERFACE_SOURCE(CDamageRelayGOC, 0x75c4e493)

void CDamageRelayGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  for (const TUniqueId& id : LinkedComponentRange(mgr.GetObjectManager(), skSL_DamageSource,
                                                  EComponentInterfaceType(0xbde4ab05), nullptr)) {
    if (CTakeDamageGOC* const damage = CTakeDamageGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      damage->ConnectDamaged(CTakeDamageGOC::TDamagedCallback(this, &CDamageRelayGOC::OnDamaged));
    }
  }
}

// Hands the damage on to others, more or less of it.
void CDamageRelayGOC::OnDamaged(CStateManager& mgr, const TUniqueId attacker, const CDamageInfo& damage,
                                const CDamageResult&) {
  if (!IsReallyActive()) {
    return;
  }
  CDamageInfo relayed(damage);
  if (!(__builtin_fabsf(Properties< SLdrDamageRelay >().x8_ - 1.f) < 1e-05f)) {
    NDamageType::TDamageAmount amount = relayed.GetDamageAmount();
    NDamageType::ScaleDamageTypeAmount(amount, Properties< SLdrDamageRelay >().x8_);
    relayed.SetDamageAmount(amount);
  }
  if (Properties< SLdrDamageRelay >().x10_) {
    relayed.SetRadius(AsReal(Properties< SLdrDamageRelay >().xc_));
  }
  for (const TUniqueId& id : LinkedObjectRange(mgr.GetObjectManager(), skSL_DamageTarget, nullptr)) {
    NDamageUtil::ApplyDamage(mgr, attacker, id, relayed, NDamageUtil::TDamageCallback(), NDamageUtil::TIgnoreList());
  }
}

void CDamageRelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CDamageRelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CDamageRelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CDamageRelayGOC)
COMPONENT_SIZE(CDamageRelayGOC)
