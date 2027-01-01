#include "MetroidPrime/Cameras/Behaviors/CFirstPersonFreeCameraBehavior.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFirstPersonFreeBehaviorData.hpp"

CFirstPersonFreeCameraBehavior::CFirstPersonFreeCameraBehavior(
    const SLdrFirstPersonFreeBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FirstPersonFree)
, mData(data)
, mVelocity(0.f, 0.f, 0.f)
, mYawSpeed(0.f)
, mPitchSpeed(0.f) {}

CFirstPersonFreeCameraBehavior::~CFirstPersonFreeCameraBehavior() {}

void CFirstPersonFreeCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                           SCameraState& state) {
  ClearInput();
}

void CFirstPersonFreeCameraBehavior::ClearInput() {
  mVelocity = CVector3f(0.f, 0.f, 0.f);
  mYawSpeed = 0.f;
  mPitchSpeed = 0.f;
}

void CFirstPersonFreeCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                               const CGameCamera& camera, SCameraState& state) {
  ClearInput();
}

void CFirstPersonFreeCameraBehavior::ProcessInput(CStateManager& mgr, const CFinalInput& input,
                                                  const CGameCamera& camera) {
  CCameraBehavior::ProcessInput(mgr, input, camera);
  ClearInput();
  const CCommandFrame& commands = mgr.GetCommandFrame(camera.GetPlayerIndex());
  const bool up =
      commands.GetDigitalHeldInput(mData.mUpModifierCommand, input, CCommandFrame::kFM_Filtered);
  const bool fast =
      commands.GetDigitalHeldInput(mData.mFastCommand, input, CCommandFrame::kFM_Filtered);
  const float speed = fast ? mData.mFastSpeed : mData.mSpeed;
  const float forward =
      speed * commands.GetAnalogInput(mData.mForwardCommand, input, CCommandFrame::kFM_Filtered);
  if (up) {
    mVelocity.SetY(forward);
  } else {
    mVelocity.SetZ(forward);
  }
  mVelocity.SetX(speed *
                 commands.GetAnalogInput(mData.mSideCommand, input, CCommandFrame::kFM_Filtered));
  mYawSpeed = CRelAngle::FromDegrees(mData.mYawSpeed).AsRadians() *
              commands.GetAnalogInput(mData.mYawCommand, input, CCommandFrame::kFM_Filtered);
  mPitchSpeed = CRelAngle::FromDegrees(mData.mPitchSpeed).AsRadians() *
                commands.GetAnalogInput(mData.mPitchCommand, input, CCommandFrame::kFM_Filtered);

  // No further once it looks straight up or down.
  const CVector3f direction = camera.GetPlacement().mTransform.GetColumn(2);
  if (direction.IsNormalizable()) {
    const float height = CVector3f::Dot(direction, CVector3f(0.f, 1.f, 0.f));
    if (height > 0.99f && mPitchSpeed > 0.f) {
      mPitchSpeed = 0.f;
    }
    if (height < -0.99f && mPitchSpeed < 0.f) {
      mPitchSpeed = 0.f;
    }
  } else {
    mPitchSpeed = 0.f;
  }
}

void CFirstPersonFreeCameraBehavior::Update(CStateManager& mgr, float dt,
                                            const CGameCamera& camera, SCameraState& state) {
  CTransform4f xf = state.mTransform;
  const CVector3f position = xf.GetColumn(3);
  xf.RotateLocalX(CRelAngle::FromRadians(-mPitchSpeed * dt));
  xf = CTransform4f::RotateY(CRelAngle::FromRadians(mYawSpeed * dt)) * xf;
  xf.SetTranslation(position + xf.Rotate(mVelocity * dt));
  state.mTransform = xf;
  ClearInput();
}
