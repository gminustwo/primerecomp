#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

class CSidescrollerTrackingBehavior;
class CVector3f;
struct SLdrHorizontalLeadPositionBehaviorData;

class CHorizontalLeadPositionBehavior : public CCameraBehavior {
public:
  CHorizontalLeadPositionBehavior(const SLdrHorizontalLeadPositionBehaviorData& data);
  ~CHorizontalLeadPositionBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SetPosition(const CStateManager& mgr, SCameraState& state, const CVector3f& position);
  void AdjustOffsetForNewTarget(const CStateManager& mgr, const SCameraState& state,
                                const CVector3f& position);
  void UpdateRightFacingFactor(CStateManager& mgr, const SCameraState& state);

  const SLdrHorizontalLeadPositionBehaviorData& mData;
  float mTime; // on the curve of screen positions
  bool x1c_;   // never true
  const CSidescrollerTrackingBehavior* mTracking;
};
CHECK_SIZEOF(CHorizontalLeadPositionBehavior, 0x28);
