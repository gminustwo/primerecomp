#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetBoundingBoxSizeCameraDataInput.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"

// How large the box around all a side-scroller camera follows is.
class CTargetBoundingBoxSizeCameraDataInput : public ICameraDataInput {
public:
  CTargetBoundingBoxSizeCameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetBoundingBoxSizeCameraDataInput() override;
  void Initialize(const CStateManager& mgr, const CGameCamera& camera) override;
  float ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                   const SCameraState& state) override;
  float ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                     const SCameraState& state, float dt) override;
  float GetValue() const override;
  void Cleanup(const CStateManager& mgr) override;

  TYPEDEF_CLASS(TargetBoundingBoxSizeCameraDataInput);

  const SLdrTargetBoundingBoxSizeCameraDataInput& GetData() const {
    return static_cast< const SLdrTargetBoundingBoxSizeCameraDataInput& >(*mProperties);
  }

private:
  void UpdateValue(const CStateManager& mgr, const CGameCamera& camera);

  float mValue;
};
CHECK_SIZEOF(CTargetBoundingBoxSizeCameraDataInput, 0x20);
