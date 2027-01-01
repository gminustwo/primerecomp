#pragma once

#include "rstl/TSignal.hpp"
#include "rstl/functional.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CStateManager;

// Whether the camera is in water, lava or the like.
class ICameraWaterState {
public:
  ICameraWaterState();
  virtual ~ICameraWaterState();
  virtual bool IsInsideFluid() const = 0;
  virtual void IncrementInsideFluidCount() = 0;
  virtual void DecrementInsideFluidCount() = 0;
  virtual void Update(CStateManager& mgr) = 0;
  virtual rstl::single_ptr< ISlot > ConnectInsideFluidStateChangedCallback(
      const TFunctorR< void, CStateManager&, const bool >& callback) = 0;
};
