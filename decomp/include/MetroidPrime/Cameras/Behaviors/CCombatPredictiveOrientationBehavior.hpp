#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CGaussianConvergenceCVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraBehaviorUtils.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

class CVector3f;
class CVector4f;
class ICameraTargetGOC;
struct SLdrCombatPredictiveOrientationBehaviorData;

class CCombatPredictiveOrientationBehavior : public CCameraBehavior {
public:
  CCombatPredictiveOrientationBehavior(const SLdrCombatPredictiveOrientationBehaviorData& data);
  ~CCombatPredictiveOrientationBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  CVector3f GetDesiredLookAtOffset(const ICameraTargetGOC& target,
                                   NCameraTarget::EIncludePlatformMotion platform) const;
  CVector3f GetDesiredCombatOffset(const CStateManager& mgr, rstl::vector< CVector4f >& targets,
                                   const CVector3f& cameraPosition, const CVector3f& lookAt,
                                   const SCameraState& state);

  const SLdrCombatPredictiveOrientationBehaviorData& mData;
  TUniqueId mWatchedObject; // the camera hint's, if it has one
  CVector3f mOffset;
  CVector3f mLookAt; // without the offset
  rstl::single_ptr< CConvergence > mConvergence;
  CGaussianConvergenceCVector3f mCombatLookAt;
  NCameraBehaviorUtils::SEnemyProximityData mProximity;
};
CHECK_SIZEOF(CCombatPredictiveOrientationBehavior, 0xb0);
