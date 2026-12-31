#pragma once

#include "MetroidPrime/ScriptLoader/SLdrAccumulatedTimeCameraDataInput.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"

// Counts the seconds, up to a limit or around it.
class CAccumulatedTimeCameraDataInput : public ICameraDataInput {
public:
  CAccumulatedTimeCameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAccumulatedTimeCameraDataInput() override;
  void Initialize(const CStateManager& mgr, const CGameCamera& camera) override;
  float ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                   const SCameraState& state) override;
  float ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                     const SCameraState& state, float dt) override;
  float GetValue() const override;
  void Cleanup(const CStateManager& mgr) override;

  TYPEDEF_CLASS(AccumulatedTimeCameraDataInput);

  const SLdrAccumulatedTimeCameraDataInput& GetData() const {
    return static_cast< const SLdrAccumulatedTimeCameraDataInput& >(*mProperties);
  }

private:
  float mTime;
};
CHECK_SIZEOF(CAccumulatedTimeCameraDataInput, 0x20);
