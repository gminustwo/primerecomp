#include "MetroidPrime/Cameras/Behaviors/CDetectTargetInCombatCameraBehavior.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "MetroidPrime/CCombatStateManager.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CScorableTargetGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDetectTargetInCombatBehaviorData.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"

CDetectTargetInCombatCameraBehavior::CDetectTargetInCombatCameraBehavior(
    const SLdrDetectTargetInCombatBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_DetectTargetInCombat)
, mData(data)
, mTime(data.mDelay)
, mInCombat(false) {}

CDetectTargetInCombatCameraBehavior::~CDetectTargetInCombatCameraBehavior() {}

void CDetectTargetInCombatCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                                SCameraState& state) {
  mCenter.clear();
  mTime = mData.mDelay;
  mInCombat = false;
  Update(mgr, 0.f, camera, state);
}

void CDetectTargetInCombatCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                                    const CGameCamera& camera,
                                                    SCameraState& state) {
  Reset(mgr, camera, state);
}

// Combat lasts a while longer than it has targets.
void CDetectTargetInCombatCameraBehavior::Update(CStateManager& mgr, float dt,
                                                 const CGameCamera& camera, SCameraState& state) {
  if (CheckIsTargetInCombat(mgr, state.mWatchedObject, mCenter)) {
    mInCombat = true;
    mTime = 0.f;
  } else {
    mTime += dt;
    if (mTime >= mData.mDelay) {
      mInCombat = false;
      mTime = mData.mDelay;
    }
  }
  state.mTargetInCombat = mInCombat;
}

// Whether there is a fight around the target; with the middle of what is there to be hit.
bool CDetectTargetInCombatCameraBehavior::CheckIsTargetInCombat(
    const CStateManager& mgr, const TUniqueId& watched,
    rstl::optional_object< CVector3f >& center) const {
  center.clear();
  if (!mgr.GameData()->GetCombatStateManager()->IsInCombat()) {
    return false;
  }
  const ICameraTargetGOC* watchedTarget = CGameCamera::GetWatchedObjectById(mgr, watched);
  if (watchedTarget == nullptr) {
    return true;
  }
  const float minDistance = mData.mMinDistance;
  const float maxDistance = mData.mMaxDistance;
  const CVector3f position = watchedTarget->GetTransform(mgr).GetTranslation();
  CVector3f sum = CVector3f::skZeroVector;
  float count = 0.f;
  const CAABox box = CSphere(position, mData.mMaxDistance).CalculateAABox();
  rstl::growable_reserved_vector< TUniqueId, 128 > ids;
  mgr.GameData()->GetComponentSpatialLookupManager()->GetComponentsInAABox(
      mgr, skScorableTargetLookup, box, ids);
  const float minSquared = minDistance * minDistance;
  const float maxSquared = maxDistance * maxDistance;
  for (const TUniqueId& id : ids) {
    const CScorableTargetGOC* target =
        CScorableTargetGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
    if (target == nullptr) {
      continue;
    }
    const CDataEnumValue& type = target->GetScorableType(mgr);
    if (rstl::find(mData.mScorableTypes.begin(), mData.mScorableTypes.end(), type) ==
        mData.mScorableTypes.end()) {
      continue;
    }
    const rstl::ncrc_ptr< TPrimitiveShapeList > shapes = target->GetShapes();
    if (shapes.get() == nullptr) {
      continue;
    }
    const NTouchableUtils::SShapeTransformData xf(target->GetShapesTransform(mgr));
    for (const rstl::ncrc_ptr< IPrimitiveShapeData >& shape : *shapes) {
      if (shape.get() == nullptr) {
        continue;
      }
      const CVector3f point = NTouchableUtils::ClampPointToShape(position, shape.get(), xf);
      const float distance = (point - position).MagSquared();
      if (minSquared <= distance && distance <= maxSquared) {
        count += 1.f;
        sum = sum + point;
      }
    }
  }
  if (count > 0.f) {
    center = sum * (1.f / count);
  }
  return true;
}
