#include "MetroidPrime/Cameras/CDefaultCameraWaterState.hpp"

CDefaultCameraWaterState::CDefaultCameraWaterState() : mInsideFluidCount(0), mLastInsideFluidCount(0) {}

CDefaultCameraWaterState::~CDefaultCameraWaterState() {}

void CDefaultCameraWaterState::IncrementInsideFluidCount() { ++mInsideFluidCount; }

void CDefaultCameraWaterState::DecrementInsideFluidCount() { --mInsideFluidCount; }

void CDefaultCameraWaterState::Update(CStateManager& mgr) {
  if (mInsideFluidCount != mLastInsideFluidCount && (mInsideFluidCount == 0 || mLastInsideFluidCount == 0)) {
    mInsideFluidStateChanged.Send(mgr, mInsideFluidCount != 0);
  }
  mLastInsideFluidCount = mInsideFluidCount;
}

rstl::single_ptr< ISlot > CDefaultCameraWaterState::ConnectInsideFluidStateChangedCallback(
    const TFunctorR< void, CStateManager&, const bool >& callback) {
  return mInsideFluidStateChanged.Connect(callback);
}

bool CDefaultCameraWaterState::IsInsideFluid() const { return mInsideFluidCount != 0; }
