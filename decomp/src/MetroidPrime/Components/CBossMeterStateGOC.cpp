#include "MetroidPrime/Components/CBossMeterStateGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CPlayerInstanceStateMPT.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CHealthPhasesGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBossMeterState.hpp"

COMPONENT_CASTS_SOURCE(CBossMeterStateGOC, 0xd4ac7206)

CBossMeterStateGOC::CBossMeterStateGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mHealthPhasesId(kInvalidUniqueId)
, mTakeDamageId(kInvalidUniqueId) {}

CBossMeterStateGOC::~CBossMeterStateGOC() {}

COMPONENT_TYPE_SOURCE(CBossMeterStateGOC, 0xd4ac7206)

COMPONENT_INTERFACE_SOURCE(CBossMeterStateGOC, 0xd4ac7206)

void CBossMeterStateGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CBossMeterStateGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  if (IsReallyActive()) {
    if (NGameInstanceState::IPlayerInstanceState* const player =
            mgr.GameInstanceState()->PlayerInstanceStateInterface(mgr)) {
      player->SetBossName(Properties< SLdrBossMeterState >().x8_);
    }
  }
}

bool CBossMeterStateGOC::CacheRequiredComponents() {
  const CEntityGOC& entity = *EntityGOC();
  mTakeDamageId = entity.GetFirstComponentByComponentType(EGOComponentType(0xbde4ab05));
  const bool found = mTakeDamageId != kInvalidUniqueId;
  mHealthPhasesId = entity.GetFirstComponentByComponentType(EGOComponentType(0xe7c5ba34));
  return found;
}

void CBossMeterStateGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  mEndFrameSlot = mgr.Signals().mEndFrame.Connect(
      TFunctorR< void, CStateManager&, CGameInstanceState& >(this, &CBossMeterStateGOC::UpdateGameInstanceState));
}

// How much of its health the boss has left.
void CBossMeterStateGOC::UpdateGameInstanceState(CStateManager& mgr, CGameInstanceState& state) const {
  const CTakeDamageGOC* const damage =
      CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTakeDamageId));
  const int health = damage->GetRemainingHP(mgr);
  const int maxHealth = damage->GetMaxHP(mgr);
  const CHealthPhasesGOC* const phases =
      CHealthPhasesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHealthPhasesId));
  const float total = phases != nullptr ? phases->GetTotalHealth() : float(maxHealth);
  if (NGameInstanceState::IPlayerInstanceState* const player = state.PlayerInstanceStateInterface(mgr)) {
    player->SetBossHealth(total > 0.f ? float(health) / total : 0.f);
  }
}

void CBossMeterStateGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  if (NGameInstanceState::IPlayerInstanceState* const player =
          mgr.GameInstanceState()->PlayerInstanceStateInterface(mgr)) {
    if (IsReallyActive()) {
      player->SetBossName(Properties< SLdrBossMeterState >().x8_);
    } else {
      player->SetBossName(rstl::string());
    }
  }
}

void CBossMeterStateGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  mEndFrameSlot.reset(nullptr);
  if (NGameInstanceState::IPlayerInstanceState* const player =
          mgr.GameInstanceState()->PlayerInstanceStateInterface(mgr)) {
    player->SetBossName(rstl::string());
  }
}

const CTakeDamageGOC* CBossMeterStateGOC::GetTakeDamageGOC(const CStateManager& mgr) const {
  return CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTakeDamageId));
}

const CHealthPhasesGOC* CBossMeterStateGOC::GetHealthPhasesComponent(const CStateManager& mgr) const {
  return CHealthPhasesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHealthPhasesId));
}

COMPONENT_CONSTRUCT(CBossMeterStateGOC)
COMPONENT_SIZE(CBossMeterStateGOC)
