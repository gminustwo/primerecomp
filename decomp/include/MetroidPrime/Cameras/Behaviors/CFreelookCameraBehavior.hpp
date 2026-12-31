#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/single_ptr.hpp"

class CVector3f;
class ICameraTargetGOC;
struct SLdrFreelookBehaviorData;

class CFreelookCameraBehavior : public CCameraBehavior {
public:
  CFreelookCameraBehavior(const SLdrFreelookBehaviorData& data);
  ~CFreelookCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SetTransform(const CVector3f& target, SCameraState& state);
  void CheckDeactivateLogic(CStateManager& mgr, const CGameCamera& camera,
                            const ICameraTargetGOC& target, SCameraState& state);

  const SLdrFreelookBehaviorData& mData;
  CVector3f mLookAtOffset; // from the target, before the turn
  CVector3f mDirection;    // from there to the camera
  float mDistance;
  float mYawTime; // since it began to turn
  bool mYawPositive;
  float mPitchTime; // on its curve
  CAbsAngle mYaw;
  CRelAngle mPitch;
  rstl::single_ptr< CConvergence > mDistanceConvergence;
};
CHECK_SIZEOF(CFreelookCameraBehavior, 0x50);
