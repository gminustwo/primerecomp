#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraInterpolation.hpp"

class CPathControlGOC;

// Takes the view from one camera to another, which may move meanwhile.
class CInterpolationCameraBehavior : public CCameraBehavior {
public:
  CInterpolationCameraBehavior(const CGameCamera& from, const CGameCamera& to,
                               const NCameraInterpolation::SInterpolationData& data);
  ~CInterpolationCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SetupMotionInterpolationPath(const CGameCamera& from, const CGameCamera& to,
                                    const CPathControlGOC* path);
  void SetupMotionSpline(const CMotionSpline& spline);
  void SetupOrientationSpline(const CMotionSpline& spline);
  bool ReachedDuration() const;

  CVector3f InterpolatePosition(float dt, const CGameCamera& camera, const SCameraState& state,
                                const CGameCamera& to);
  CVector3f LinearInterpolatePositionByTime(const CVector3f& from, const CVector3f& to) const;
  CVector3f SplineInterpolatePositionByTime(const CVector3f& from, const CVector3f& to);
  CVector3f RampUpInterpolatePositionByTime(const CVector3f& from, const CVector3f& to) const;
  CVector3f VelocityInterpolatePositionByTime(const CVector3f& from, const CVector3f& to) const;
  CVector3f ConvergeToPosition(float dt, const CVector3f& from, const CVector3f& to) const;
  // The game inlines it; the name is a guess.
  inline CVector3f RotateInterpolatePositionByTime(const CVector3f& from, const CVector3f& to) const;

  void InterpolateOrientation(const CStateManager& mgr, float dt, const CGameCamera& camera,
                              const CGameCamera& to, SCameraState& state);
  CTransform4f OrientationInterpolateByAngle(const SCameraState& state, const CVector3f& direction,
                                             NCameraInterpolation::EOrientationType type);
  CVector3f SplineInterpolateOrientationByTime(const CVector3f& lookAt) const;
  CTransform4f ConvergeToOrientation(float dt, const CTransform4f& from, const CTransform4f& to) const;
  CVector3f ConvergeLookAtPosition(float dt, const CVector3f& from, const CVector3f& to) const;
  float InterpolateFieldOfView(const SCameraState& state, float fov) const;

  TUniqueId mFromHintId;
  TUniqueId mToCameraId;
  NCameraInterpolation::SMotionInterpolationData mMotion;
  NCameraInterpolation::SOrientationInterpolationData mOrientation;
  NCameraInterpolation::SFOVInterpolationData mFov;
  CVector3f mVelocity;
  CVector3f mLookAtVelocity;
  float mStartDistance;
  CRelAngle mStartAngle;
  CAbsAngle mStartFov;
  CMotionSpline mMotionSpline;
  CMotionSpline mOrientationSpline;
  float x2f8_;
  CVector2f mRotationPoint; // seen from above
  bool mAligned;            // it looks where it should

  friend struct SInterpolationCameraBehaviorLayout;
};
CHECK_SIZEOF(CInterpolationCameraBehavior, 0x308);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SInterpolationCameraBehaviorLayout {
  CHECK_OFFSETOF(CInterpolationCameraBehavior, mMotion, 0x18);
  CHECK_OFFSETOF(CInterpolationCameraBehavior, mOrientation, 0x80);
  CHECK_OFFSETOF(CInterpolationCameraBehavior, mFov, 0xe8);
  CHECK_OFFSETOF(CInterpolationCameraBehavior, mVelocity, 0x140);
  CHECK_OFFSETOF(CInterpolationCameraBehavior, mMotionSpline, 0x168);
  CHECK_OFFSETOF(CInterpolationCameraBehavior, mAligned, 0x304);
};
#pragma clang diagnostic pop
