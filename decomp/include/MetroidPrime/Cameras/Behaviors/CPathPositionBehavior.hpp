#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NPathBehavior.hpp"
#include "rstl/rc_ptr.hpp"

class ICameraTargetGOC;
struct SLdrPathPositionBehaviorData;

class CPathPositionBehavior : public CCameraBehavior {
public:
  CPathPositionBehavior(const SLdrPathPositionBehaviorData& data);
  ~CPathPositionBehavior() override;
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
  void UpdatePerpendicularDistanceScalar(CStateManager& mgr, const CGameCamera& camera,
                                         SCameraState& state);
  float GetDesiredPathPosition(const CStateManager& mgr, const CGameCamera& camera) const;
  void SetCameraPosition(const CStateManager& mgr, const CGameCamera& camera, SCameraState& state);

  const SLdrPathPositionBehaviorData& mData;
  TUniqueId mCompareId; // instead of the watched object, if it is one
  float mPosition;      // along the path
  float mPercentage;    // of what the comparison goes through
  float mRange;
  rstl::ncrc_ptr< CConvergence > mConvergence;
  NPathBehavior::CPathOffset mOffset;
  bool mForward;
  float mOffsetScale;
};
CHECK_SIZEOF(CPathPositionBehavior, 0x88);
