#include "MetroidPrime/ScriptObjects/CScriptPickupGeneratorMP1.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/NScriptObjectHelper.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPickupMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

#include <float.h>

static NScriptMsg::EScriptAction skGenerate = {'GRNL'};

CScriptPickupGeneratorMP1::CScriptPickupGeneratorMP1(const CEntityInfoMP1& info, const CVector3f& offset,
                                                     float frequency)
: CEntityMP1(info), mOffset(offset), mFrequency(frequency), mCounter(0.f), mNumLoaded(0) {
  ResetSpawnNothingCounter();
}

void CScriptPickupGeneratorMP1::ResetSpawnNothingCounter() {
  const float possibility = GetNothingPossibility();
  if (possibility > 0.f) {
    mCounter += 100.f / possibility;
  } else {
    mCounter = FLT_MAX;
  }
}

CScriptPickupGeneratorMP1::~CScriptPickupGeneratorMP1() {}

void CScriptPickupGeneratorMP1::GetTargets(CStateManager& mgr, TUniqueId sender,
                                           rstl::vector< TUniqueId >& targets) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  targets.reserve(rstl::max_val(1, GetConnectionList().size()));
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Zero, kSM_Follow, true)) {
      continue;
    }
    const TUniqueId id = logic.GetIdForScript(it->GetTarget());
    if (id != kInvalidUniqueId) {
      if (const CEntityMP1* const entity = logic.GetObjectById(id)) {
        if (entity->GetActive()) {
          targets.push_back(id);
        }
      }
    }
  }
  if (targets.empty()) {
    targets.push_back(sender);
  }
}

float CScriptPickupGeneratorMP1::GetSpawnablePickups(CStateManager& mgr,
                                                     rstl::vector< rstl::pair< float, CGuid > >& pickups) {
  float total = 0.f;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  pickups.reserve(GetConnectionList().size());
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!(it->mEvent == TranslateScriptStateToEvent(kSS_Zero, true)) || !(it->mAction == skGenerate)) {
      continue;
    }
    const TUniqueId id = logic.GetIdForScript(it->GetTarget());
    if (id == kInvalidUniqueId) {
      continue;
    }
    if (const CScriptPickupMP1* const pickup = TCastToConstPtr< CScriptPickupMP1 >(logic.GetObjectById(id))) {
      const CPlayerStateMP1::EItemType item = pickup->GetItem();
      float possibility = pickup->GetPossibility();
      float factor = 1.f;
      bool always = false;
      bool sometimes = false;
      switch (item) {
      case CPlayerStateMP1::kIT_Missiles:
        if (state.HasPowerUp(CPlayerStateMP1::kIT_Missiles)) {
          if (state.GetItemAmount(CPlayerStateMP1::kIT_Missiles) <
              state.GetItemCapacity(CPlayerStateMP1::kIT_Missiles)) {
            always = true;
          } else {
            sometimes = true;
          }
        }
        break;
      case CPlayerStateMP1::kIT_PowerBombs:
        factor = 0.3f;
        if (state.HasPowerUp(CPlayerStateMP1::kIT_PowerBombs)) {
          if (state.GetItemAmount(CPlayerStateMP1::kIT_PowerBombs) <
              state.GetItemCapacity(CPlayerStateMP1::kIT_PowerBombs)) {
            always = true;
            if (state.GetItemAmount(CPlayerStateMP1::kIT_PowerBombs) < 2 && possibility >= 10.f &&
                possibility < 25.f) {
              factor = 0.6f;
            }
          } else {
            sometimes = true;
          }
        }
        break;
      case CPlayerStateMP1::kIT_HealthRefill:
        factor = 0.7f;
        if (state.GetHealthInfo().GetHP() < state.GetMaxHealth()) {
          always = true;
        } else {
          sometimes = true;
        }
        break;
      default:
        always = true;
        break;
      }
      const bool chance = Area()->Random().Float() < 0.3f;
      if (always || (sometimes && chance)) {
        possibility *= factor;
        if (possibility > 0.f) {
          total += possibility;
          pickups.push_back(rstl::pair< float, CGuid >(possibility, it->GetTarget().mEditorId));
        }
      }
    }
  }
  return total;
}

void CScriptPickupGeneratorMP1::SpawnPickup(CStateManager& mgr, CGuid pickupId, TUniqueId targetId,
                                            TUniqueId sender) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CEntityMP1* const original = logic.ObjectById(mgr.GetObjectManager().GetUniqueIdForEditorId(pickupId));
  CEntityMP1* const target = logic.ObjectById(targetId);
  if (original == nullptr || target == nullptr) {
    return;
  }
  const TUniqueId id = NScriptObjectHelper::LoadScriptObject< IMP1EntityBaseGOC >(
      mgr, *GetOwnerGOC(), pickupId, sender, mNumLoaded++, CVector3f::skZeroVector, 1.f, 1.f, true);
  if (id == kInvalidUniqueId) {
    return;
  }
  CEntityMP1* const entity = logic.ObjectById(id);
  CActorMP1* const actor = TCastToPtr< CActorMP1 >(entity);
  CScriptPickupMP1* const pickup = TCastToPtr< CScriptPickupMP1 >(entity);
  const CActorMP1* const targetActor = TCastToPtr< CActorMP1 >(target);
  const CWallCrawlerSwarmMP1* const swarm = TCastToPtr< CWallCrawlerSwarmMP1 >(target);
  if (actor != nullptr && swarm != nullptr) {
    actor->SetTranslation(swarm->GetLastKilledOffset() + mOffset);
  } else if (actor != nullptr && targetActor != nullptr) {
    actor->SetTranslation(targetActor->GetTranslation() + mOffset);
  }
  if (pickup != nullptr) {
    pickup->SetWasGenerated();
  }
  logic.DeliverScriptMsg(entity, GetUniqueId(), kSM_Activate);
}

float CScriptPickupGeneratorMP1::GetNothingPossibility() const { return rstl::min_val(mFrequency, 100.f); }

void CScriptPickupGeneratorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  if (msg == kSM_SetToZero && GetActive() && GetNothingPossibility() != 100.f) {
    mCounter -= 1.f;
    if (mCounter < 0.00001f) {
      ResetSpawnNothingCounter();
    } else {
      rstl::vector< TUniqueId > targets;
      GetTargets(mgr, sender, targets);
      rstl::vector< rstl::pair< float, CGuid > > pickups;
      const float total = GetSpawnablePickups(mgr, pickups);
      if (!pickups.empty()) {
        const float chosen = Area()->Random().RangeF(0.f, total);
        float sum = 0.f;
        int i = 0;
        for (; i < pickups.size(); ++i) {
          const float previous = sum;
          sum += pickups[i].first;
          if (chosen >= previous && chosen <= sum) {
            break;
          }
        }
        if (i != pickups.size()) {
          const CGuid pickupId = pickups[i].second;
          SpawnPickup(mgr, pickupId, targets[int(Area()->Random().Float() * targets.size() * 0.99f)], sender);
        }
      }
    }
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}
