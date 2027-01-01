#include "MetroidPrime/Typedefs/GameTriggerLogic/CGenericTriggerLogic.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/NActorUtils.hpp"

static bool IsProjectile(const CEntityGOC& entity, const CStateManagerObject& objects) {
  return entity.GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x49ad3e69)) != kInvalidUniqueId;
}

CGenericTriggerLogic::CGenericTriggerLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameTriggerLogic(properties)
, mDetectionStates(GetData().mTriggerDetectionStatesGroup)
, mWantsAnything(false)
, mWantsPlayer(false) {}

CGenericTriggerLogic::~CGenericTriggerLogic() {}

TYPEDEF_CLASS_SOURCE(GenericTriggerLogic, 0x14d66eed)
TYPEDEF_CLASS_BUILDS(GenericTriggerLogic, GameTriggerLogic)

void CGenericTriggerLogic::Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) {
  if (GetData().mTriggerDetectionObjectTypes.mProjectile) {
    trigger.TouchedByTags().TrySetBitValue(mgr.TouchManager()->ProjectileTag(), true);
  }
  if (GetData().mTriggerDetectionObjectTypes.mCamera) {
    trigger.TouchedByTags().TrySetBitValue(mgr.TouchManager()->CameraTag(), true);
  }
  if (GetData().mTriggerDetectionObjectTypes.mWatchedObject) {
    trigger.TouchedByTags().TrySetBitValue(mgr.TouchManager()->WatchedTag(), true);
  }
  if (GetData().mTriggerDetectionObjectTypes.x5_) {
    trigger.TouchedByTags().TrySetBitValue(mgr.TouchManager()->GetTag2(), true);
  }
  if (GetData().mTriggerDetectionObjectTypes.mPlayer) {
    trigger.TouchedByTags().TrySetBitValue(mgr.TouchManager()->PlayerTag(), true);
  }
  if (GetData().mTriggerDetectionObjectTypes.mAi) {
    trigger.TouchedByTags().TrySetBitValue(mgr.TouchManager()->AiTag(), true);
  }
  if (GetData().mTriggerDetectionObjectTypes.mPickup) {
    trigger.TouchedByTags().TrySetBitValue(mgr.TouchManager()->PickupTag(), true);
  }
}

NTouchableTriggerUtils::EInhabitantType
CGenericTriggerLogic::PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                       NTouchableTriggerUtils::EInhabitantContext context) const {
  const CEntityGOC& entity = *other.EntityGOC();
  const NTouchableTriggerUtils::EInhabitantType type = PassesObjectTypeLogic(mgr, other, context);
  if (type == NTouchableTriggerUtils::kIT_None || !mDetectionStates.EntityPassesDetectionLogic(mgr, entity)) {
    return NTouchableTriggerUtils::kIT_None;
  }
  return type;
}

bool CGenericTriggerLogic::CheckSpecialInhabitants(const CStateManager& mgr,
                                                   const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants,
                                                   uint& count, uint& total) const {
  if (!GetData().mTriggerDetectionObjectTypes.mPlayer) {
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

void CGenericTriggerLogic::UpdateOptimizations(CStateManager& mgr) {
  mWantsPlayer = GetData().mTriggerDetectionObjectTypes.mPlayer;
  mWantsAnything = GetData().mTriggerDetectionObjectTypes.mPlayer ||
                   GetData().mTriggerDetectionObjectTypes.mWatchedObject ||
                   GetData().mTriggerDetectionObjectTypes.mAi || GetData().mTriggerDetectionObjectTypes.mCamera ||
                   GetData().mTriggerDetectionObjectTypes.mProjectile || GetData().mTriggerDetectionObjectTypes.x5_ ||
                   GetData().mTriggerDetectionObjectTypes.mPickup;
}

NTouchableTriggerUtils::EInhabitantType
CGenericTriggerLogic::PassesObjectTypeLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                            NTouchableTriggerUtils::EInhabitantContext context) const {
  if (!mWantsAnything) {
    return NTouchableTriggerUtils::kIT_None;
  }
  const CEntityGOC& entity = *other.EntityGOC();
  if (GetData().mTriggerDetectionObjectTypes.mWatchedObject &&
      mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->IsWatchedObject(mgr, entity.GetUniqueId())) {
    return NTouchableTriggerUtils::kIT_Watched;
  }
  if (GetData().mTriggerDetectionObjectTypes.mAi && NActorUtils::is_ai_actor(entity)) {
    return NTouchableTriggerUtils::kIT_Object;
  }
  if (GetData().mTriggerDetectionObjectTypes.mCamera &&
      entity.GetUniqueId() == mgr.DisplayManager()->GetCameraManager()->GetCurrentCameraId()) {
    return NTouchableTriggerUtils::kIT_Camera;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (GetData().mTriggerDetectionObjectTypes.mProjectile &&
      (IsProjectile(entity, objects) || IsProjectile(entity, objects))) { // the game asks twice
    return NTouchableTriggerUtils::kIT_Object;
  }
  if (mWantsPlayer && entity.IsPlayer()) {
    return NTouchableTriggerUtils::kIT_Object;
  }
  if (GetData().mTriggerDetectionObjectTypes.x5_ && entity.GetBit9()) {
    return NTouchableTriggerUtils::kIT_Object;
  }
  if (GetData().mTriggerDetectionObjectTypes.mPickup) {
    const TUniqueId pickup = entity.GetFirstComponentByComponentType(EGOComponentType(0x481ea5af));
    if (pickup != kInvalidUniqueId &&
        const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(pickup) != nullptr) {
      return NTouchableTriggerUtils::kIT_Object;
    }
  }
  return NTouchableTriggerUtils::kIT_None;
}
