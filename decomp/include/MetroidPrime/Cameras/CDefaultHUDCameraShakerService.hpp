#pragma once

#include "MetroidPrime/Cameras/IHUDCameraShakerManager.hpp"

// For games whose head-up display never shakes.
class CDefaultHUDCameraShakerService : public IHUDCameraShakerUser, public IHUDCameraShakerManager {
public:
  ~CDefaultHUDCameraShakerService() override {}
  int AddHUDCameraShaker(CStateManager& mgr, const CCameraShakerData& data) override;
  void RemoveHUDCameraShaker(int) override {}
  void EnableHUDCameraShaking(bool) override {}
  float GetShakeThirdPersonPitch() const override { return 0.f; }
  float GetShakeThirdPersonYaw() const override { return 0.f; }
  CVector3f GetShakeThirdPersonTranslation() const override { return CVector3f::skZeroVector; }
  void Update(CStateManager&, float) override {}
  IHUDCameraShakerUser& User() override { return *this; }
  const IHUDCameraShakerUser& GetUser() const override { return *this; }
  void StopCurrentShakers() override {}
};
CHECK_SIZEOF(CDefaultHUDCameraShakerService, 0x10);
