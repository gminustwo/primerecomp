#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"

struct SLdrTransformCameraHintBehaviorData;

class CTransformCameraHintBehavior : public CCameraBehavior {
public:
  CTransformCameraHintBehavior(const SLdrTransformCameraHintBehaviorData& data);
  ~CTransformCameraHintBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void SetupFromCameraHint(const CStateManager& mgr, const CGameCamera& camera,
                           SCameraState& state);

  const SLdrTransformCameraHintBehaviorData& mData;
};
CHECK_SIZEOF(CTransformCameraHintBehavior, 0x18);
