#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrResetDetectionCameraBehaviorData;

class CResetDetectionCameraBehavior : public CCameraBehavior {
public:
  CResetDetectionCameraBehavior(const SLdrResetDetectionCameraBehaviorData& data);
  ~CResetDetectionCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  const SLdrResetDetectionCameraBehaviorData& mData;
  TUniqueId mWatchedObject;
};
CHECK_SIZEOF(CResetDetectionCameraBehavior, 0x20);
