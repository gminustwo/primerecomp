#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"
#include "rstl/auto_ptr.hpp"

struct SLdrSurfaceInputBehaviorData;

class CSurfaceInputCameraBehavior : public CCameraBehavior {
public:
  CSurfaceInputCameraBehavior(const SLdrSurfaceInputBehaviorData& data);
  ~CSurfaceInputCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void Cleanup(CStateManager& mgr, const CGameCamera& camera) override;

private:
  void ComputeTransform(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) const;
  CVector2f GetNormalizedPoint() const;

  const SLdrSurfaceInputBehaviorData& mData;
  rstl::auto_ptr< ICameraDataInput > mHorizontal;
  rstl::auto_ptr< ICameraDataInput > mVertical;
};
CHECK_SIZEOF(CSurfaceInputCameraBehavior, 0x38);
