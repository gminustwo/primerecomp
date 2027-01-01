#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "rstl/single_ptr.hpp"

class CDetectTargetInCombatCameraBehavior;
class CTargetWhiskersCameraBehavior;
class CTransform4f;
class CVector3f;
class ICameraTargetGOC;
struct SLdrFrameTargetBoundsPositionBehaviorData;

class CFrameTargetBoundsPositionBehavior : public CCameraBehavior {
public:
  CFrameTargetBoundsPositionBehavior(const SLdrFrameTargetBoundsPositionBehaviorData& data);
  ~CFrameTargetBoundsPositionBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  CVector3f GetDesiredOffset(const CStateManager& mgr, const CTransform4f& xf,
                             const ICameraTargetGOC& target,
                             NCameraTarget::EIncludePlatformMotion platform) const;
  void DeterminePosition(CStateManager& mgr, const CGameCamera& camera, float dt,
                         SCameraState& state);
  CAABox GetCameraSpaceTargetBounds(const CStateManager& mgr, const SCameraState& state) const;
  float GetCameraDistanceForSecondaryTargets(const CStateManager& mgr, const CVector3f& focus,
                                             const CTransform4f& xf, const CAbsAngle& verticalFov,
                                             TUniqueId watched) const;

  const SLdrFrameTargetBoundsPositionBehaviorData& mData;
  CAABox mBounds;  // of the target
  CVector3f mLead; // where the target goes next, from it
  rstl::single_ptr< CConvergence > mLeadConvergence; // none when it does not lead
  rstl::single_ptr< CConvergence > mDistanceConvergence;
  const CDetectTargetInCombatCameraBehavior* mCombat;
  const CTargetWhiskersCameraBehavior* mWhiskers;
};
CHECK_SIZEOF(CFrameTargetBoundsPositionBehavior, 0x60);
