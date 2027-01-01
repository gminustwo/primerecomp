#include "MetroidPrime/Cameras/Behaviors/CLoopedMotionCameraBehavior.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoopedMotionBehaviorData.hpp"

CLoopedMotionCameraBehavior::CLoopedMotionCameraBehavior(const SLdrLoopedMotionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_LoopedMotion), mData(data), mTime(0.f) {}

CLoopedMotionCameraBehavior::~CLoopedMotionCameraBehavior() {}

void CLoopedMotionCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                        SCameraState& state) {
  mTime = 0.f;
}

void CLoopedMotionCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                            const CGameCamera& camera, SCameraState& state) {
  mTime = 0.f;
}

void CLoopedMotionCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                         SCameraState& state) {
  mTime += dt;
  const CVector3f moved = camera.GetState().mTransform.GetColumn(3) -
                          camera.GetPreviousState().mTransform.GetColumn(3);
  const float speed = moved.Magnitude() * FastReciprocalF(dt);
  const float scale = mData.mSpeedScale.EvaluateAt(speed, nullptr);
  const float side = mData.mSideMotion.EvaluateAt(mTime, nullptr);
  const float up = mData.mUpMotion.EvaluateAt(mTime, nullptr);
  const float forward = mData.mForwardMotion.EvaluateAt(mTime, nullptr);
  const CVector3f motion =
      state.mTransform.Rotate(CVector3f(scale * -side, scale * forward, scale * up));
  state.mTransform.AddTranslation(motion * dt);
}
