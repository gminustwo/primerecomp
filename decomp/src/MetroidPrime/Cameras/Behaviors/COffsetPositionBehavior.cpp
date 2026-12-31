#include "MetroidPrime/Cameras/Behaviors/COffsetPositionBehavior.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOffsetPositionBehaviorData.hpp"

// What the offset is relative to. The names are guesses.
enum EOffsetType {
  kOT_World,
  kOT_TargetHeading, // its turn about the up axis only
  kOT_Target,
  kOT_Camera,
  kOT_OrbitOrTarget, // toward what the target circles, if anything
  kOT_OrbitOrTargetHeading,
};

static CVector3f RotateToHeading(const CTransform4f& xf, const CVector3f& offset) {
  const CVector3f heading(xf.Get(0, 2), 0.f, xf.Get(2, 2));
  if (!heading.IsNormalizable()) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  return CTransform4f::LookAt(CVector3f::skZeroVector, heading, CVector3f::skUpVector,
                              1.9073486e-6f)
      .Rotate(offset);
}

COffsetPositionBehavior::COffsetPositionBehavior(const SLdrOffsetPositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_OffsetPosition), mData(data) {}

COffsetPositionBehavior::~COffsetPositionBehavior() {}

void COffsetPositionBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                     SCameraState& state) {
  TUniqueId id = state.mWatchedObject;
  if (const CCameraHintGOC* hint = CCameraHintGOC::CastToConstPtr(
          mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId()))) {
    const TUniqueId object = hint->GetComparisonObject(mgr, CCameraHintGOC::kCO_Position);
    if (object != kInvalidUniqueId) {
      id = object;
    }
  }
  const ICameraTargetGOC* target = CGameCamera::GetWatchedObjectById(mgr, id);
  if (target == nullptr) {
    return;
  }
  const CVector3f position = target->GetLookAtPosition(mgr, camera);
  CVector3f offset(0.f, 0.f, 0.f);
  switch (EOffsetType(mData.mPositionOffsetType)) {
  case kOT_World:
    offset = mData.mOffset;
    break;
  case kOT_TargetHeading:
    offset = RotateToHeading(target->GetTransform(mgr), mData.mOffset);
    break;
  case kOT_Target:
    offset = target->GetTransform(mgr).Rotate(mData.mOffset);
    break;
  case kOT_Camera:
    offset = state.mTransform.Rotate(mData.mOffset);
    break;
  case kOT_OrbitOrTarget: {
    const rstl::optional_object< CVector3f > orbit = target->GetOrbitLookAtPosition(mgr);
    if (orbit.valid()) {
      offset = CTransform4f::LookAt(target->GetLookAtPosition(mgr, camera), *orbit,
                                    CVector3f::skUpVector, 1.9073486e-6f)
                   .Rotate(mData.mOffset);
    } else {
      offset = target->GetTransform(mgr).Rotate(mData.mOffset);
    }
    break;
  }
  case kOT_OrbitOrTargetHeading: {
    const rstl::optional_object< CVector3f > orbit = target->GetOrbitLookAtPosition(mgr);
    if (orbit.valid()) {
      offset = CTransform4f::LookAt(target->GetLookAtPosition(mgr, camera), *orbit,
                                    CVector3f::skUpVector, 1.9073486e-6f)
                   .Rotate(mData.mOffset);
    } else {
      offset = RotateToHeading(target->GetTransform(mgr), mData.mOffset);
    }
    break;
  }
  }
  NCameraState::set_translation_adjust_for_look_at(position + offset, state,
                                                   CVector3f::skUpVector);
}

void COffsetPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                    SCameraState& state) {
  Update(mgr, 0.f, camera, state);
}

void COffsetPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                        const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}
