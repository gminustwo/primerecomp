#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/optional_object.hpp"

class CSidescrollerTrackingBehavior;
struct SLdrFrameGroundPositionBehaviorData;

class CFrameGroundPositionBehavior : public CCameraBehavior {
public:
  CFrameGroundPositionBehavior(const SLdrFrameGroundPositionBehaviorData& data);
  ~CFrameGroundPositionBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void ComputeDesiredPosition(CStateManager& mgr, const CGameCamera& camera, SCameraState& state);
  CVector3f GetPathComparisonPosition(const CStateManager& mgr, const SCameraState& state) const;

  const SLdrFrameGroundPositionBehaviorData& mData;
  const CSidescrollerTrackingBehavior* mTracking;
  rstl::optional_object< float > mBottom; // of the frame, as it was last
};
CHECK_SIZEOF(CFrameGroundPositionBehavior, 0x28);
