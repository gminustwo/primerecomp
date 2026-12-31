#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "rstl/single_ptr.hpp"

class ICameraTargetGOC;
struct SLdrMotionPredictiveOrientationBehaviorData;

class CMotionPredictiveOrientationBehavior : public CCameraBehavior {
public:
  CMotionPredictiveOrientationBehavior(const SLdrMotionPredictiveOrientationBehaviorData& data);
  ~CMotionPredictiveOrientationBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  CVector3f GetDesiredLookAtOffset(const ICameraTargetGOC& target,
                                   NCameraTarget::EIncludePlatformMotion platform) const;
  CVector3f GetLastLookAtPosition() const;

  const SLdrMotionPredictiveOrientationBehaviorData& mData;
  TUniqueId mWatchedObject; // the camera hint's, if it has one
  CVector3f mOffset;
  CVector3f mLookAt; // without the offset
  rstl::single_ptr< CConvergence > mConvergence;
};
CHECK_SIZEOF(CMotionPredictiveOrientationBehavior, 0x40);
