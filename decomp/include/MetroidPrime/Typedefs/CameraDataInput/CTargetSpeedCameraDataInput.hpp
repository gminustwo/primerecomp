#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSpeedCameraDataInput.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"

// How fast what the camera looks at moves.
class CTargetSpeedCameraDataInput : public ICameraDataInput {
public:
  CTargetSpeedCameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSpeedCameraDataInput() override;
  void Initialize(const CStateManager& mgr, const CGameCamera& camera) override;
  float ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                   const SCameraState& state) override;
  float ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                     const SCameraState& state, float dt) override;
  float GetValue() const override;
  void Cleanup(const CStateManager& mgr) override;

  TYPEDEF_CLASS(TargetSpeedCameraDataInput);

  const SLdrTargetSpeedCameraDataInput& GetData() const {
    return static_cast< const SLdrTargetSpeedCameraDataInput& >(*mProperties);
  }

private:
  void UpdateValue(const CStateManager& mgr, const CGameCamera& camera, const SCameraState& state);

  float mValue;
};
CHECK_SIZEOF(CTargetSpeedCameraDataInput, 0x20);
