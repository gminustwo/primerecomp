#pragma once

#include "Kyoto/Input/CControllerGamepadData.hpp"
#include "Kyoto/Input/IController.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "types.h"

class CTransform4f;
enum EControl : int;

// One controller's input for a frame.
class CFinalInput {
public:
  // From where on an axis counts as a held button.
  static const float kAnalogAxisDigitalThreshold;
  static const float kSwipeDigitalThreshold;

  CFinalInput(int index, float dt, IController* controller);
  CFinalInput(int index, float dt, IController::EControllerType type, const CControllerGamepadData& gamepad);
  static CFinalInput NoInput(int index, float dt, IController* controller);
  bool GetKnownDeviceIsPresent() const;
  bool HasAnyInput() const;
  bool HasAnyPhysicalInput() const;
  bool HasAnyLeftMotionInput() const;
  bool HasAnyRightMotionInput() const;
  bool CheckValidControl(EControl control) const;
  void AddExtraInputsBeforeProcessing(const CFinalInput& other);
  void ClearButtonEvents();
  float GetAnalog(EControl control) const;
  float GetPreviousAnalog(EControl control) const;
  bool GetDigitalHeld(EControl control) const;
  bool GetDigitalPressed(EControl control) const;
  bool GetDigitalReleased(EControl control) const;
  CVector2f GetTouchScreenPosition(const CTransform4f* transform) const;
  CVector2f GetCursorPosition() const;

  inline float GetDeltaTime() const { return mDeltaTime; }
  inline int GetControllerIndex() const { return mControllerIndex; }
  inline IController* GetController() const { return mController; }

private:
  float mDeltaTime;
  int mControllerIndex;
  IController::EControllerType mControllerType;
  CControllerGamepadData mGamepad;
  IController* mController;
};
CHECK_SIZEOF(CFinalInput, 0x380);
