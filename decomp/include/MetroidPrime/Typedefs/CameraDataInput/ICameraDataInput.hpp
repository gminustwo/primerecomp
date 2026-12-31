#pragma once

#include "MetroidPrime/ScriptLoader/SLdrICameraDataInput.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CGameCamera;
class CStateManager;
struct SCameraState;

// A number a camera follows from frame to frame, such as its target's speed.
class ICameraDataInput : public ITypedefInterface {
public:
  ICameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICameraDataInput() override;
  virtual void Initialize(const CStateManager& mgr, const CGameCamera& camera) = 0;
  virtual float ResetValue(const CStateManager& mgr, const CGameCamera& camera,
                           const SCameraState& state) = 0;
  virtual float ComputeValue(const CStateManager& mgr, const CGameCamera& camera,
                             const SCameraState& state, float dt) = 0;
  virtual float GetValue() const = 0;
  virtual void Cleanup(const CStateManager& mgr) = 0;

  TYPEDEF_INTERFACE(CameraDataInput);
};
CHECK_SIZEOF(ICameraDataInput, 0x18);
