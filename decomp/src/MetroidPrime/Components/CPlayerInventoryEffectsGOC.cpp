#include "MetroidPrime/Components/CPlayerInventoryEffectsGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CExplosionGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerInventoryEffects.hpp"

COMPONENT_CASTS_SOURCE(CPlayerInventoryEffectsGOC, 0xc338fd04)

COMPONENT_TYPE_SOURCE(CPlayerInventoryEffectsGOC, 0xc338fd04)

COMPONENT_INTERFACE_SOURCE(CPlayerInventoryEffectsGOC, 0xc338fd04)

void CPlayerInventoryEffectsGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CPlayerInventoryEffectsGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlayerInventoryEffectsGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CPlayerInventoryEffectsGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CPlayerInventoryEffectsGOC::CPlayerInventoryEffectsGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPlayerInventoryEffectsGOC::Think) {
  mWaitTimes.assign(Properties< SLdrPlayerInventoryEffects >().x8_.size(), 0.f);
}

CPlayerInventoryEffectsGOC::~CPlayerInventoryEffectsGOC() {}

void CPlayerInventoryEffectsGOC::Think(CStateManager& mgr, float dt) {
  bool waiting = false;
  for (float& time : mWaitTimes) {
    time = CMath::FastMax(0.f, time - dt);
    waiting |= time > 0.f;
  }
  if (!waiting) {
    mThinkSlot.SetActive(false);
  }
}

void CPlayerInventoryEffectsGOC::PlayEffectsForAcquiredItemType(CStateManager& mgr, const CDataEnumValue& type,
                                                                const CTransform4f& xf) {
  if (!IsReallyActive()) {
    return;
  }
  const TSLdrVector< SLdrPlayerInventoryEffect >& effects = Properties< SLdrPlayerInventoryEffects >().x8_;
  const SLdrPlayerInventoryEffect* effect = effects.data();
  const SLdrPlayerInventoryEffect* const end = effects.data() + effects.size();
  while (effect != end && !(effect->x0_ == type)) {
    ++effect;
  }
  if (effect == end) {
    return;
  }
  const int index = int(effect - effects.data());
  if (mWaitTimes[index] <= 0.f) {
    CExplosionGOC::CreateExplosion(mgr, GetUniqueId(), EntityGOC()->GetAreaId(), xf, EntityGOC()->Placement().mScale,
                                   effect->mExplosionData, rstl::optional_object< CModelLightingData >(),
                                   EntityGOC()->GetUniqueId());
    const float waitTime = effect->x3c_;
    if (waitTime > 0.f) {
      mWaitTimes[index] = waitTime;
      mThinkSlot.SetActive(true);
    }
  }
}

COMPONENT_CONSTRUCT(CPlayerInventoryEffectsGOC)
COMPONENT_SIZE(CPlayerInventoryEffectsGOC)
