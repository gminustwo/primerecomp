#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NPathBehavior.hpp"
#include "rstl/rc_ptr.hpp"

class CPathControlGOC;
class CVector3f;
class ICameraTargetGOC;
struct SLdrOrientationPathBehaviorData;

class COrientationPathBehavior : public CCameraBehavior {
public:
  COrientationPathBehavior(const SLdrOrientationPathBehaviorData& data);
  ~COrientationPathBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void ResetFromCameraState(CStateManager& mgr, const SCameraState& from,
                            const CGameCamera& camera, SCameraState& state);
  bool UpdateComparePercentageAndCheckFinished(const CStateManager& mgr,
                                               const CGameCamera& camera, float dt,
                                               const SCameraState& state);
  const ICameraTargetGOC* GetCompareTarget(const CStateManager& mgr,
                                           const SCameraState& state) const;
  float GetDesiredPathPosition(const CStateManager& mgr, const CGameCamera& camera) const;
  void SetCameraLookAt(const CStateManager& mgr, const CGameCamera& camera, SCameraState& state);
  void AdjustLookAtByWaypointTransform(const CStateManager& mgr, const CPathControlGOC& path,
                                       CVector3f& position);

  const SLdrOrientationPathBehaviorData& mData;
  TUniqueId mCompareId; // instead of the watched object, if it is one
  float mPosition;      // along the path
  float mPercentage;    // of what the comparison goes through
  float mRange;
  rstl::ncrc_ptr< CConvergence > mConvergence;
  NPathBehavior::CPathOffset mOffset;
  bool mForward;
};
CHECK_SIZEOF(COrientationPathBehavior, 0x88);
