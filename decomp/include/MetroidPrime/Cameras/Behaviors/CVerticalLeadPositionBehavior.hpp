#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

class CSidescrollerTrackingBehavior;
struct SLdrVerticalLeadPositionBehaviorData;

class CVerticalLeadPositionBehavior : public CCameraBehavior {
public:
  CVerticalLeadPositionBehavior(const SLdrVerticalLeadPositionBehaviorData& data);
  ~CVerticalLeadPositionBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SetPosition(const CStateManager& mgr, SCameraState& state);
  void AdjustOffsetForNewTarget(const CStateManager& mgr, const SCameraState& state, TUniqueId id);
  void UpdateScreenPositionFactor(CStateManager& mgr, const SCameraState& state);

  const SLdrVerticalLeadPositionBehaviorData& mData;
  float mTime; // on the curve of screen positions
  float mTargetHeight;
  bool mWasOnGround;
  const CSidescrollerTrackingBehavior* mTracking;
};
CHECK_SIZEOF(CVerticalLeadPositionBehavior, 0x30);
