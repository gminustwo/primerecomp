#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDisplacementFromCameraDataInput.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"

// How far one place is from another.
class CDisplacementFromCameraDataInput : public ICameraDataInput {
public:
  CDisplacementFromCameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDisplacementFromCameraDataInput() override;
  void Initialize(const CStateManager& mgr, const CGameCamera& camera) override;
  float ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                   const SCameraState& state) override;
  float ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                     const SCameraState& state, float dt) override;
  float GetValue() const override;
  void Cleanup(const CStateManager& mgr) override;

  TYPEDEF_CLASS(DisplacementFromCameraDataInput);

  const SLdrDisplacementFromCameraDataInput& GetData() const {
    return static_cast< const SLdrDisplacementFromCameraDataInput& >(*mProperties);
  }

private:
  void UpdateValue(const CStateManager& mgr, const CGameCamera& camera, const SCameraState& state);

  float mValue;
};
CHECK_SIZEOF(CDisplacementFromCameraDataInput, 0x20);
