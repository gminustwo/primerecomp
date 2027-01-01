#pragma once

#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"
#include "rstl/auto_ptr.hpp"

struct SLdrFOVInputBehaviorData;

class CFOVInputCameraBehavior : public CCameraBehavior {
public:
  CFOVInputCameraBehavior(const SLdrFOVInputBehaviorData& data);
  ~CFOVInputCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void Cleanup(CStateManager& mgr, const CGameCamera& camera) override;

private:
  void ComputeFOV(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) const;

  const SLdrFOVInputBehaviorData& mData;
  rstl::auto_ptr< ICameraDataInput > mInput;
};
CHECK_SIZEOF(CFOVInputCameraBehavior, 0x28);
