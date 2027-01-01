#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"

struct SLdrPanTiltBehaviorData;

class CPanTiltCameraBehavior : public CCameraBehavior {
public:
  CPanTiltCameraBehavior(const SLdrPanTiltBehaviorData& data);
  ~CPanTiltCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input, const CGameCamera& camera) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrPanTiltBehaviorData& mData;
  rstl::optional_object< CVector2f > mInput;
  rstl::single_ptr< CConvergence > mPan;
  float mPanWait; // until it goes back, or skNoWait
  rstl::single_ptr< CConvergence > mTilt;
  float mTiltWait;
};
CHECK_SIZEOF(CPanTiltCameraBehavior, 0x48);
