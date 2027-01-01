#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDelayDecreaseCameraDataInput.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"
#include "rstl/single_ptr.hpp"

// Follows another number up at once, but down only after a while and at its own pace.
class CDelayDecreaseCameraDataInput : public ICameraDataInput {
public:
  CDelayDecreaseCameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDelayDecreaseCameraDataInput() override;
  void Initialize(const CStateManager& mgr, const CGameCamera& camera) override;
  float ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                   const SCameraState& state) override;
  float ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                     const SCameraState& state, float dt) override;
  float GetValue() const override;
  void Cleanup(const CStateManager& mgr) override;

  TYPEDEF_CLASS(DelayDecreaseCameraDataInput);

  const SLdrDelayDecreaseCameraDataInput& GetData() const {
    return static_cast< const SLdrDelayDecreaseCameraDataInput& >(*mProperties);
  }

private:
  rstl::auto_ptr< ICameraDataInput > mInput;
  rstl::single_ptr< CConvergence > mConvergence;
  float mDelayTimer;
  float mValue;
};
CHECK_SIZEOF(CDelayDecreaseCameraDataInput, 0x38);
