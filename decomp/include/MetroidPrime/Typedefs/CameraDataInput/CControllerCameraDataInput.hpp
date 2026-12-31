#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControllerCameraDataInput.hpp"
#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"
#include "rstl/optional_object.hpp"

// Goes from -1 to 1 and back with an input, with sounds.
class CControllerCameraDataInput : public ICameraDataInput {
public:
  CControllerCameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CControllerCameraDataInput() override;
  void Initialize(const CStateManager& mgr, const CGameCamera& camera) override;
  float ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                   const SCameraState& state) override;
  float ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                     const SCameraState& state, float dt) override;
  float GetValue() const override;
  void Cleanup(const CStateManager& mgr) override;

  TYPEDEF_CLASS(ControllerCameraDataInput);

  const SLdrControllerCameraDataInput& GetData() const {
    return static_cast< const SLdrControllerCameraDataInput& >(*mProperties);
  }

private:
  float mValue;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mIncreaseSound;
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mDecreaseSound;
  CAudioHandle mIncreaseSoundHandle;
  CAudioHandle mDecreaseSoundHandle;
};
CHECK_SIZEOF(CControllerCameraDataInput, 0x60);
