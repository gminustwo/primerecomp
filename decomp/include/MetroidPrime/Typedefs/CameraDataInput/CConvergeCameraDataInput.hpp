#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergeCameraDataInput.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"
#include "rstl/single_ptr.hpp"

// Follows another number at its own pace.
class CConvergeCameraDataInput : public ICameraDataInput {
public:
  CConvergeCameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CConvergeCameraDataInput() override;
  void Initialize(const CStateManager& mgr, const CGameCamera& camera) override;
  float ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                   const SCameraState& state) override;
  float ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                     const SCameraState& state, float dt) override;
  float GetValue() const override;
  void Cleanup(const CStateManager& mgr) override;

  TYPEDEF_CLASS(ConvergeCameraDataInput);

  const SLdrConvergeCameraDataInput& GetData() const {
    return static_cast< const SLdrConvergeCameraDataInput& >(*mProperties);
  }

private:
  rstl::auto_ptr< ICameraDataInput > mInput;
  rstl::single_ptr< CConvergence > mConvergence;
};
CHECK_SIZEOF(CConvergeCameraDataInput, 0x30);
