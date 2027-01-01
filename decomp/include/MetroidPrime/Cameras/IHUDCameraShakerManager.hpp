#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CCameraShakerData;
class CStateManager;

// Shakes the head-up display. The names of these two are guesses, but for the second one's.
class IHUDCameraShakerUser {
public:
  virtual ~IHUDCameraShakerUser() {}
  virtual int AddHUDCameraShaker(CStateManager& mgr, const CCameraShakerData& data) = 0;
  virtual void RemoveHUDCameraShaker(int id) = 0;
  virtual void EnableHUDCameraShaking(bool enable) = 0;
  virtual float GetShakeThirdPersonPitch() const = 0;
  virtual float GetShakeThirdPersonYaw() const = 0;
  virtual CVector3f GetShakeThirdPersonTranslation() const = 0;
};

class IHUDCameraShakerManager {
public:
  virtual ~IHUDCameraShakerManager() {}
  virtual void Update(CStateManager& mgr, float dt) = 0;
  virtual IHUDCameraShakerUser& User() = 0;
  virtual const IHUDCameraShakerUser& GetUser() const = 0;
  virtual void StopCurrentShakers() = 0;
};
