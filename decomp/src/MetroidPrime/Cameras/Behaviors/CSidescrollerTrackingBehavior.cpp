#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSidescrollerTrackingBehaviorData.hpp"

CSidescrollerTrackingBehavior::CMultiplayerInfo::CMultiplayerInfo(bool useSecondaryBounds,
                                                                  bool ignorePrimary)
: mHasOtherTargets(false)
, mSideOffset(0.f)
, mLastSideOffset(0.f)
, mHeightOffset(0.f)
, mLastHeightOffset(0.f)
, mBounds(CAABox::skInvertedBox)
, mUseSecondaryBounds(useSecondaryBounds)
, mIgnorePrimary(ignorePrimary) {}

CSidescrollerTrackingBehavior::CMultiplayerInfo::~CMultiplayerInfo() {}

void CSidescrollerTrackingBehavior::CMultiplayerInfo::Reset(CStateManager& mgr,
                                                            const CGameCamera& camera,
                                                            TUniqueId watched) {
  mHasOtherTargets = false;
  mGroundHeight.clear();
  mSideOffset = 0.f;
  mLastSideOffset = 0.f;
  mHeightOffset = 0.f;
  mLastHeightOffset = 0.f;
  UpdateInfo(mgr, camera, watched);
}

// The point below the target, or where it is if that's lower.
static inline CVector3f GetGroundPosition(const ICameraTargetGOC& target,
                                          const CVector3f& position) {
  return CVector3f(position.GetX(),
                   CMath::FastMin(position.GetY(), target.GetTargetMotion().GetGroundHeight()),
                   position.GetZ());
}

void CSidescrollerTrackingBehavior::CMultiplayerInfo::UpdateInfo(CStateManager& mgr,
                                                                 const CGameCamera& camera,
                                                                 TUniqueId watched) {
  const bool hadOtherTargets = mHasOtherTargets;
  mLastSideOffset = mSideOffset;
  mSideOffset = 0.f;
  mLastHeightOffset = mHeightOffset;
  mHeightOffset = 0.f;
  mHasOtherTargets = false;
  mBounds = CAABox::skInvertedBox;
  const ICameraTargetGOC* lead = CGameCamera::GetWatchedObjectById(mgr, watched);
  if (lead != nullptr) {
    rstl::vector< const ICameraTargetGOC* > primary;
    camera.GetPrimaryCameraTargets(mgr, primary);
    const CVector3f leadPosition =
        GetGroundPosition(*lead, lead->GetLookAtPosition(mgr, camera));
    rstl::optional_object< float > groundHeight;
    for (const ICameraTargetGOC* target : primary) {
      const CVector3f lookAt = target->GetLookAtPosition(mgr, camera);
      const CVector3f position = GetGroundPosition(*target, lookAt);
      if (!mIgnorePrimary) {
        mBounds.AccumulateBounds(lookAt);
        mBounds.AccumulateBounds(position);
      }
      if (target->GetUniqueId() != lead->GetUniqueId()) {
        mHasOtherTargets = true;
        const CVector3f offset =
            camera.GetPlacement().mTransform.Rotate(position - leadPosition);
        mSideOffset = -offset.GetX();
        mHeightOffset = offset.GetY();
        const float height = target->GetTargetMotion().GetGroundHeight();
        groundHeight =
            groundHeight.valid() ? CMath::FastMax(*groundHeight, height) : height;
      }
    }
    mGroundHeight = groundHeight;

    rstl::vector< const ICameraTargetGOC* > secondary;
    camera.GetSecondaryCameraTargets(mgr, secondary);
    for (const ICameraTargetGOC* target : secondary) {
      if (target->GetUniqueId() != watched) {
        mHasOtherTargets = true;
      }
      const rstl::optional_object< CAABox > bounds = target->GetBounds(mgr);
      if (mUseSecondaryBounds && bounds.valid()) {
        mBounds.AccumulateBounds(bounds->GetMinPoint());
        mBounds.AccumulateBounds(bounds->GetMaxPoint());
      } else {
        mBounds.AccumulateBounds(target->GetLookAtPosition(mgr, camera));
      }
    }
  }
  if (!hadOtherTargets && mHasOtherTargets) {
    mLastSideOffset = mSideOffset;
    mLastHeightOffset = mHeightOffset;
  }
}

void CSidescrollerTrackingBehavior::CMultiplayerInfo::Update(CStateManager& mgr,
                                                             const CGameCamera& camera, float dt,
                                                             TUniqueId watched) {
  UpdateInfo(mgr, camera, watched);
}

CSidescrollerTrackingBehavior::CSidescrollerTrackingBehavior(
    const SLdrSidescrollerTrackingBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_SidescrollerTracking)
, mData(data)
, mMultiplayerInfo(data.mUseSecondaryBounds, data.mIgnorePrimaryTargets)
, mWatchedObjectChanged(false) {}

CSidescrollerTrackingBehavior::~CSidescrollerTrackingBehavior() {}

void CSidescrollerTrackingBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  const CCameraHintGOC* hint = CCameraHintGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId()));
  if (hint != nullptr) {
    hint->FindLinkedComponents(mgr.GetObjectManager(),
                               CCameraHintGOC::GetPreventTargetTriggerLink(),
                               EComponentInterfaceType(0x3f069be4), mPreventTargetTriggers);
  }
}

void CSidescrollerTrackingBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                          SCameraState& state) {
  SelectWatchedObject(mgr, camera, state);
  ResetInformation(mgr, camera, state);
}

void CSidescrollerTrackingBehavior::SelectWatchedObject(CStateManager& mgr,
                                                        const CGameCamera& camera,
                                                        SCameraState& state) {
  mWatchedObjectChanged = false;
  TUniqueId id = SelectLeadTarget(mgr, camera, state.mWatchedObject);
  if (id == kInvalidUniqueId) {
    id = SelectTargetByPriority(mgr, camera);
  }
  SetWatchedObject(mgr, id, state);
}

void CSidescrollerTrackingBehavior::ResetInformation(CStateManager& mgr, const CGameCamera& camera,
                                                     SCameraState& state) {
  mMultiplayerInfo.Reset(mgr, camera, state.mWatchedObject);
}

void CSidescrollerTrackingBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                              const CGameCamera& camera, SCameraState& state) {
  state.mWatchedObject = from.GetWatchedObjectId();
  Reset(mgr, camera, state);
}

void CSidescrollerTrackingBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                           SCameraState& state) {
  SelectWatchedObject(mgr, camera, state);
  mMultiplayerInfo.Update(mgr, camera, dt, state.mWatchedObject);
}

// The one farthest along: to the right, left, top or bottom of the screen.
TUniqueId CSidescrollerTrackingBehavior::SelectLeadTarget(const CStateManager& mgr,
                                                          const CGameCamera& camera,
                                                          TUniqueId current) const {
  CVector3f axis;
  float sign = 1.f;
  switch (int(mData.mSidescrollTrackingPriority)) {
  default:
    axis = -camera.GetPlacement().mTransform.GetColumn(0);
    break;
  case 1:
    axis = -camera.GetPlacement().mTransform.GetColumn(0);
    sign = -1.f;
    break;
  case 2:
    axis = camera.GetPlacement().mTransform.GetColumn(1);
    break;
  case 3:
    axis = camera.GetPlacement().mTransform.GetColumn(1);
    sign = -1.f;
    break;
  }

  TUniqueId best = kInvalidUniqueId;
  float bestDistance = -3.4028235e38f;
  bool bestAllowed = false;
  rstl::vector< const ICameraTargetGOC* > targets;
  camera.GetPrimaryCameraTargets(mgr, targets);
  for (const ICameraTargetGOC* target : targets) {
    const bool isCurrent = target->GetUniqueId() == current;
    const CVector3f position =
        GetGroundPosition(*target, target->GetLookAtPosition(mgr, camera));
    float distance =
        sign * CVector3f::Dot(axis, position - camera.GetPlacement().mTranslation);
    if (isCurrent) {
      distance += 0.05f;
    }
    const bool allowed =
        (isCurrent || target->GetTargetPriority(mgr) != ICameraTargetGOC::kTP_Primary) &&
        !IsInPreventTargetTrigger(mgr, target->GetEntityUniqueId());
    if ((allowed && !bestAllowed) || (bestDistance < distance && allowed == bestAllowed)) {
      best = target->GetUniqueId();
      bestDistance = distance;
      bestAllowed = allowed;
    }
  }
  return best;
}

TUniqueId CSidescrollerTrackingBehavior::SelectTargetByPriority(const CStateManager& mgr,
                                                                const CGameCamera& camera) const {
  TUniqueId id = kInvalidUniqueId;
  const ICameraTargetGOC* target = camera.GetFirstPrimaryCameraTarget(mgr);
  if (target != nullptr) {
    id = target->GetUniqueId();
  }
  return id;
}

void CSidescrollerTrackingBehavior::SetWatchedObject(CStateManager& mgr, TUniqueId id,
                                                     SCameraState& state) {
  const TUniqueId last = state.mWatchedObject;
  if (last != id) {
    state.mWatchedObject = id;
    if (last != kInvalidUniqueId) {
      mWatchedObjectChanged = true;
    }
  }
}

bool CSidescrollerTrackingBehavior::IsInPreventTargetTrigger(const CStateManager& mgr,
                                                             TUniqueId id) const {
  for (const TUniqueId& trigger : mPreventTargetTriggers) {
    const CTouchableTriggerGOC* component = CTouchableTriggerGOC::CastToConstPtr(
        mgr.GetObjectManager().GetComponentById(trigger));
    if (component != nullptr && component->IsReallyActive() && component->HasInhabitant(id)) {
      return true;
    }
  }
  return false;
}
