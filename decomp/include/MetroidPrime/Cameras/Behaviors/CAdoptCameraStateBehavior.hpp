#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrAdoptCameraStateBehaviorData;

class CAdoptCameraStateBehavior : public CCameraBehavior {
public:
  CAdoptCameraStateBehavior(const SLdrAdoptCameraStateBehaviorData& data);
  ~CAdoptCameraStateBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SetupFromState(const SCameraState& from, SCameraState& state);

  const SLdrAdoptCameraStateBehaviorData& mData;
};
CHECK_SIZEOF(CAdoptCameraStateBehavior, 0x18);
