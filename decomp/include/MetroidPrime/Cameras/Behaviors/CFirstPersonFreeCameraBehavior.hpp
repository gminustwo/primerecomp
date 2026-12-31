#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrFirstPersonFreeBehaviorData;

class CFirstPersonFreeCameraBehavior : public CCameraBehavior {
public:
  CFirstPersonFreeCameraBehavior(const SLdrFirstPersonFreeBehaviorData& data);
  ~CFirstPersonFreeCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input, const CGameCamera& camera) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void ClearInput();

  const SLdrFirstPersonFreeBehaviorData& mData;
  CVector3f mVelocity;
  float mYawSpeed;
  float mPitchSpeed;
};
CHECK_SIZEOF(CFirstPersonFreeCameraBehavior, 0x30);
