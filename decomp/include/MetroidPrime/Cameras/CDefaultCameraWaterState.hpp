#pragma once

#include "MetroidPrime/Cameras/ICameraWaterState.hpp"

// Counts the fluids the camera is in. The names of the members are guesses.
class CDefaultCameraWaterState : public ICameraWaterState {
public:
  CDefaultCameraWaterState();
  ~CDefaultCameraWaterState() override;
  bool IsInsideFluid() const override;
  void IncrementInsideFluidCount() override;
  void DecrementInsideFluidCount() override;
  void Update(CStateManager& mgr) override;
  rstl::single_ptr< ISlot > ConnectInsideFluidStateChangedCallback(
      const TFunctorR< void, CStateManager&, const bool >& callback) override;

private:
  int mInsideFluidCount;
  int mLastInsideFluidCount;
  TSignalR< void, CStateManager&, const bool > mInsideFluidStateChanged;
};
CHECK_SIZEOF(CDefaultCameraWaterState, 0x38);
