#include "MetroidPrime/Typedefs/GameTriggerLogic/CTouchTagsTriggerLogic.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTouchTagsTriggerLogic::CTouchTagsTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameTriggerLogic(properties), mDetectionStates(GetData().mTriggerDetectionStatesGroup) {}

CTouchTagsTriggerLogic::~CTouchTagsTriggerLogic() {}

TYPEDEF_CLASS_SOURCE(TouchTagsTriggerLogic, 0x41a28134)
TYPEDEF_CLASS_BUILDS(TouchTagsTriggerLogic, GameTriggerLogic)

void CTouchTagsTriggerLogic::Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) {
  trigger.TouchedByTags() = GetData().mTags;
}

NTouchableTriggerUtils::EInhabitantType
CTouchTagsTriggerLogic::PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                         NTouchableTriggerUtils::EInhabitantContext context) const {
  if (!other.GetSelfTouchTags().AnyMatchingSetBits(GetData().mTags) ||
      other.GetSelfTouchTags().AnyMatchingSetBits(GetData().mExcludedTags)) {
    return NTouchableTriggerUtils::kIT_None;
  }
  const CEntityGOC& entity = *other.EntityGOC();
  if (!mDetectionStates.EntityPassesDetectionLogic(mgr, entity)) {
    return NTouchableTriggerUtils::kIT_None;
  }
  if (GetData().mTags.IsBitSet(mgr.TouchManager()->WatchedTag()) &&
      mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->IsWatchedObject(mgr, entity.GetUniqueId())) {
    return NTouchableTriggerUtils::kIT_Watched;
  }
  if (GetData().mTags.IsBitSet(mgr.TouchManager()->CameraTag()) &&
      entity.GetUniqueId() == mgr.DisplayManager()->GetCameraManager()->GetCurrentCameraId()) {
    return NTouchableTriggerUtils::kIT_Camera;
  }
  if (GetData().mTags.IsBitSet(mgr.TouchManager()->PlayerTag()) && context != NTouchableTriggerUtils::kIC_Unknown1 &&
      entity.IsPlayer()) {
    NActorTargeting::IsAlive(mgr, entity); // the answer changes nothing
  }
  return NTouchableTriggerUtils::kIT_Object;
}

bool CTouchTagsTriggerLogic::CheckSpecialInhabitants(
    const CStateManager& mgr, const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants, uint& count,
    uint& total) const {
  if (!GetData().mTags.IsBitSet(mgr.TouchManager()->PlayerTag())) {
    return false;
  }
  uint players = 0;
  for (const CTouchableTriggerGOC::SInhabitant& inhabitant : inhabitants) {
    players += inhabitant.mIsPlayer;
  }
  count = players;
  total = players;
  return true;
}

void CTouchTagsTriggerLogic::UpdateOptimizations(CStateManager& mgr) {}
