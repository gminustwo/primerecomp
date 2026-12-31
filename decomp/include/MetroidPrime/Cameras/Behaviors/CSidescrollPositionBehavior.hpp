#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/NCameraBuilder.hpp"
#include "rstl/reserved_vector.hpp"

class CTransform4f;
struct SLdrSidescrollPositionBehaviorData;

class CSidescrollPositionBehavior : public CCameraBehavior {
public:
  enum EVerticalBehaviorType { kVBT_Default }; // the name is a guess

  CSidescrollPositionBehavior(const SLdrSidescrollPositionBehaviorData& data);
  ~CSidescrollPositionBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SnapToCameraPath(const CStateManager& mgr, const CGameCamera& camera,
                        const CTransform4f& from, SCameraState& state);
  EVerticalBehaviorType DetermineBestBehavior(const CStateManager& mgr, const SCameraState& state,
                                              float dt);
  void SwitchToBehavior(CStateManager& mgr, const CGameCamera& camera,
                        EVerticalBehaviorType type, SCameraState& state);

  const SLdrSidescrollPositionBehaviorData& mData;
  int x18_; // always 0
  TBehaviors mHorizontal;
  EVerticalBehaviorType mVerticalType;
  float mTimeSinceSwitch;
  rstl::reserved_vector< TBehaviors, 1 > mVertical; // one for each type
};
CHECK_SIZEOF(CSidescrollPositionBehavior, 0x50);
