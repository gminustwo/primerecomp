#include "MetroidPrime/Cameras/Behaviors/CTransformCameraHintBehavior.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTransformCameraHintBehaviorData.hpp"

CTransformCameraHintBehavior::CTransformCameraHintBehavior(
    const SLdrTransformCameraHintBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_TransformCameraHint), mData(data) {}

CTransformCameraHintBehavior::~CTransformCameraHintBehavior() {}

void CTransformCameraHintBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                         SCameraState& state) {
  SetupFromCameraHint(mgr, camera, state);
}

void CTransformCameraHintBehavior::SetupFromCameraHint(const CStateManager& mgr,
                                                       const CGameCamera& camera,
                                                       SCameraState& state) {
  const CGameObjectComponent* hint =
      mgr.GetObjectManager().GetComponentById(camera.GetCameraHintId());
  if (hint == nullptr) {
    return;
  }
  const CEntityGOC* entity = hint->EntityGOC();
  if (entity == nullptr) {
    return;
  }
  if (mData.mAdoptPosition && mData.mAdoptOrientation) {
    state.mTransform = entity->Placement().mTransform;
  } else if (mData.mAdoptPosition) {
    state.mTransform.SetTranslation(entity->Placement().mTranslation);
  } else if (mData.mAdoptOrientation) {
    state.mTransform.SetRotation(entity->Placement().mTransform);
  }
}

void CTransformCameraHintBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                             const CGameCamera& camera, SCameraState& state) {
  SetupFromCameraHint(mgr, camera, state);
}

void CTransformCameraHintBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                          SCameraState& state) {
  SetupFromCameraHint(mgr, camera, state);
}
