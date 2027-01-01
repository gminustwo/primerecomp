#include "Kyoto/Input/CFinalInput.hpp"

#include "Kyoto/Input/CCompositeController.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

const float CFinalInput::kAnalogAxisDigitalThreshold = 0.7f;
const float CFinalInput::kSwipeDigitalThreshold = 0.5f;

enum EPart { kP_None, kP_Whole, kP_Positive, kP_Negative, kP_Button };

// What a control is: an axis, half of one, or a button.
struct SControlPart {
  EPart mPart;
  int mAxis;
};

enum { kFirstPadControl = 0xf, kEndPadControl = 0x93 };

static const SControlPart skPadControls[kEndPadControl - kFirstPadControl] = {
    {kP_Whole, 1}, {kP_Positive, 1}, {kP_Negative, 1}, // 0xf
    {kP_Whole, 0}, {kP_Positive, 0}, {kP_Negative, 0}, // 0x12
    {kP_Whole, 3}, {kP_Positive, 3}, {kP_Negative, 3}, // 0x15
    {kP_Whole, 2}, {kP_Positive, 2}, {kP_Negative, 2}, // 0x18
    {kP_Button, 0}, {kP_Button, 0}, {kP_Button, 0}, // 0x1b
    {kP_Button, 0}, {kP_Button, 0}, {kP_Button, 0}, // 0x1e
    {kP_Button, 0}, {kP_Button, 0}, {kP_Button, 0}, // 0x21
    {kP_Button, 0}, {kP_Button, 0}, {kP_Button, 0}, // 0x24
    {kP_Button, 0}, {kP_Button, 0}, {kP_Button, 0}, // 0x27
    {kP_Button, 0}, {kP_None, 0}, {kP_None, 0}, // 0x2a
    {kP_Whole, 16}, {kP_Positive, 16}, {kP_Negative, 16}, // 0x2d
    {kP_Whole, 14}, {kP_Negative, 14}, {kP_Positive, 14}, // 0x30
    {kP_Whole, 15}, {kP_Positive, 15}, {kP_Negative, 15}, // 0x33
    {kP_Whole, 17}, {kP_Positive, 17}, {kP_Negative, 17}, // 0x36
    {kP_Whole, 19}, {kP_Negative, 19}, {kP_Positive, 19}, // 0x39
    {kP_Whole, 18}, {kP_Positive, 18}, {kP_Negative, 18}, // 0x3c
    {kP_Whole, 30}, {kP_Positive, 30}, {kP_Negative, 30}, // 0x3f
    {kP_Whole, 28}, {kP_Negative, 28}, {kP_Positive, 28}, // 0x42
    {kP_Whole, 29}, {kP_Positive, 29}, {kP_Negative, 29}, // 0x45
    {kP_Whole, 31}, {kP_Positive, 31}, {kP_Negative, 31}, // 0x48
    {kP_Whole, 33}, {kP_Negative, 33}, {kP_Positive, 33}, // 0x4b
    {kP_Whole, 32}, {kP_Positive, 32}, {kP_Negative, 32}, // 0x4e
    {kP_Whole, 20}, {kP_Positive, 20}, {kP_Negative, 20}, // 0x51
    {kP_Whole, 21}, {kP_Negative, 21}, {kP_Positive, 21}, // 0x54
    {kP_Whole, 34}, {kP_Positive, 34}, {kP_Negative, 34}, // 0x57
    {kP_Whole, 35}, {kP_Negative, 35}, {kP_Positive, 35}, // 0x5a
    {kP_Whole, 22}, {kP_Negative, 22}, {kP_Positive, 22}, // 0x5d
    {kP_Whole, 23}, {kP_Positive, 23}, {kP_Negative, 23}, // 0x60
    {kP_Whole, 36}, {kP_Negative, 36}, {kP_Positive, 36}, // 0x63
    {kP_Whole, 37}, {kP_Positive, 37}, {kP_Negative, 37}, // 0x66
    {kP_Whole, 4}, {kP_Negative, 4}, {kP_Positive, 4}, // 0x69
    {kP_Whole, 5}, {kP_Positive, 5}, {kP_Negative, 5}, // 0x6c
    {kP_Whole, 6}, {kP_Negative, 6}, {kP_Positive, 6}, // 0x6f
    {kP_Whole, 7}, {kP_Positive, 7}, {kP_Negative, 7}, // 0x72
    {kP_Whole, 26}, {kP_Positive, 26}, {kP_Negative, 26}, // 0x75
    {kP_Whole, 24}, {kP_Negative, 24}, {kP_Positive, 24}, // 0x78
    {kP_Whole, 25}, {kP_Positive, 25}, {kP_Negative, 25}, // 0x7b
    {kP_Whole, 27}, {kP_Whole, 40}, {kP_Positive, 40}, // 0x7e
    {kP_Negative, 40}, {kP_Whole, 38}, {kP_Negative, 38}, // 0x81
    {kP_Positive, 38}, {kP_Whole, 39}, {kP_Positive, 39}, // 0x84
    {kP_Negative, 39}, {kP_Whole, 27}, {kP_Button, 0}, // 0x87
    {kP_Button, 0}, {kP_Button, 0}, {kP_Button, 0}, // 0x8a
    {kP_Button, 0}, {kP_Button, 0}, {kP_Button, 0}, // 0x8d
    {kP_Button, 0}, {kP_Button, 0}, {kP_Button, 0}, // 0x90
};

static inline float TakePart(EPart part, float value) {
  switch (part) {
  case kP_Whole:
    return value;
  case kP_Positive:
    return value > 0.f ? value : 0.f;
  case kP_Negative:
    return value < 0.f ? -value : 0.f;
  default:
    return 0.f;
  }
}

static inline bool IsPadControl(EControl control) {
  return control >= kFirstPadControl && control < kEndPadControl;
}

// Whether a gamepad of that kind has the control.
static inline bool HasControl(IController::EControllerType type, EControl control) {
  switch (type) {
  case IController::kCT_Pad:
  case IController::kCT_Two:
    return IsPadControl(control);
  case IController::kCT_One:
    return control >= 0 && control < 8;
  default:
    return false;
  }
}

CFinalInput::CFinalInput(int index, float dt, IController* controller)
: mDeltaTime(dt)
, mControllerIndex(index)
, mControllerType(controller != nullptr ? controller->GetStableDeviceType(index) : IController::kCT_None)
, mGamepad(controller != nullptr ? CControllerGamepadData(controller->GetGamepadData(index))
                                 : CControllerGamepadData())
, mController(controller) {}

CFinalInput::CFinalInput(int index, float dt, IController::EControllerType type, const CControllerGamepadData& gamepad)
: mDeltaTime(dt), mControllerIndex(index), mControllerType(type), mGamepad(gamepad), mController(nullptr) {}

CFinalInput CFinalInput::NoInput(int index, float dt, IController* controller) {
  return CFinalInput(index, dt, controller);
}

bool CFinalInput::GetKnownDeviceIsPresent() const { return uint(mControllerType) < 3; }

bool CFinalInput::HasAnyInput() const {
  return mGamepad.HasAnyPhysicalInput() || mGamepad.HasAnyLeftMotionInput() || mGamepad.HasAnyRightMotionInput();
}

bool CFinalInput::HasAnyPhysicalInput() const { return mGamepad.HasAnyPhysicalInput(); }

bool CFinalInput::HasAnyLeftMotionInput() const { return mGamepad.HasAnyLeftMotionInput(); }

bool CFinalInput::HasAnyRightMotionInput() const { return mGamepad.HasAnyRightMotionInput(); }

bool CFinalInput::CheckValidControl(EControl control) const {
  if (mControllerType == IController::kCT_Three) {
    return control >= 8 && control < 0xf;
  }
  return HasControl(mControllerType, control);
}

float CFinalInput::GetAnalog(EControl control) const {
  if (!HasControl(mControllerType, control) || !IsPadControl(control)) {
    return 0.f;
  }
  const SControlPart& part = skPadControls[control - kFirstPadControl];
  if (part.mPart == kP_Button) {
    return mGamepad.GetButton(control).IsHeld() ? 1.f : 0.f;
  }
  return TakePart(part.mPart, mGamepad.GetAxis(part.mAxis).GetValue());
}

float CFinalInput::GetPreviousAnalog(EControl control) const {
  if (!HasControl(mControllerType, control) || !IsPadControl(control)) {
    return 0.f;
  }
  const SControlPart& part = skPadControls[control - kFirstPadControl];
  if (part.mPart == kP_Button) {
    const CControllerButton& button = mGamepad.GetButton(control);
    return button.IsHeld() || button.IsReleased() ? 1.f : 0.f;
  }
  return TakePart(part.mPart, mGamepad.GetAxis(part.mAxis).GetPreviousValue());
}

bool CFinalInput::GetDigitalHeld(EControl control) const {
  return HasControl(mControllerType, control) && mGamepad.GetButton(control).IsHeld();
}

bool CFinalInput::GetDigitalPressed(EControl control) const {
  return HasControl(mControllerType, control) && mGamepad.GetButton(control).IsPressed();
}

bool CFinalInput::GetDigitalReleased(EControl control) const {
  return HasControl(mControllerType, control) && mGamepad.GetButton(control).IsReleased();
}

CVector2f CFinalInput::GetTouchScreenPosition(const CTransform4f* transform) const {
  if (GetKnownDeviceIsPresent() && mController != nullptr) {
    // Whoever makes an input gives it the composite controller.
    const IController* touchScreen =
        static_cast< const CCompositeController* >(mController)->GetController(CCompositeController::kC_TouchScreen);
    if (touchScreen != nullptr) {
      const CControllerGamepadData& data = touchScreen->GetGamepadData(0);
      const CVector2f position(data.GetAxis(8).GetValue(), data.GetAxis(9).GetValue());
      if (transform != nullptr) {
        const CVector3f moved = *transform * CVector3f(position.GetX(), position.GetY(), 0.f);
        return CVector2f(moved.GetX(), moved.GetY());
      }
      return position;
    }
  }
  return CVector2f::skZeroVector;
}

CVector2f CFinalInput::GetCursorPosition() const {
  return GetKnownDeviceIsPresent() ? mGamepad.GetCursorPosition() : CVector2f::skZeroVector;
}

void CFinalInput::AddExtraInputsBeforeProcessing(const CFinalInput& other) {
  mDeltaTime = other.mDeltaTime;
  mGamepad.Follow(other.mGamepad);
}

void CFinalInput::ClearButtonEvents() { mGamepad.ClearButtonEvents(); }
