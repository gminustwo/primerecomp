#include "Kyoto/Input/CNXTouchScreen.hpp"

#include "Kyoto/Input/CFinalInput.hpp"

// Of the axes and controls only the touch screen's.
enum { kTouchX = 8, kTouchY, kSwipeX, kSwipeY };
enum { kTouchUp, kTouchDown, kTouchLeft, kTouchRight, kSwipeUp, kSwipeDown, kSwipeLeft, kSwipeRight };

static const float skTouchThreshold = 0.001f;

CNXTouchScreen::CNXTouchScreen() : mStates(), mStateCount(0) {}

CNXTouchScreen::~CNXTouchScreen() {}

bool CNXTouchScreen::Initialize() {
  nn::hid::InitializeTouchScreen();
  ReadTouchScreenState(0.f);
  return true;
}

void CNXTouchScreen::ReadTouchScreenState(float dt) {
  mStateCount = nn::hid::GetTouchScreenStates(mStates, CNXTouchScreenAnalysis::kTouches);
  mAnalysis.Update(mStates, mStateCount, dt);
  mData.SetIsConnected(true);
}

void CNXTouchScreen::Poll(float dt) {
  ReadTouchScreenState(dt);
  ProcessTouchScreenData(mAnalysis, mData);
}

float CNXTouchScreen::GetAxisRawValue(EAnalogAxis axis, const CNXTouchScreenAnalysis& analysis) {
  switch (int(axis)) {
  case kTouchX: {
    const CNXTouchScreenAnalysis::SAnalyzedInputData data = analysis.GetCurrentInputData();
    return data.mTouched == 1 ? data.mPosition.GetX() : 0.f;
  }
  case kTouchY: {
    const CNXTouchScreenAnalysis::SAnalyzedInputData data = analysis.GetCurrentInputData();
    return data.mTouched == 1 ? data.mPosition.GetY() : 0.f;
  }
  case kSwipeX:
    return analysis.GetSwipe().GetX();
  case kSwipeY:
    return analysis.GetSwipe().GetY();
  default:
    return 0.f;
  }
}

void CNXTouchScreen::ProcessDigitalState(CControllerButton& button, bool held) { button.Update(held); }

void CNXTouchScreen::ProcessAxis(const CNXTouchScreenAnalysis& analysis, CControllerGamepadData& data, EAnalogAxis axis,
                                 EControl negative, EControl positive, float threshold) {
  const float value = GetAxisRawValue(axis, analysis);
  data.Axis(axis).SetValue(value, kRelativeMinimum, kRelativeMaximum);
  data.Button(negative).Update(value <= -threshold);
  data.Button(positive).Update(value >= threshold);
}

void CNXTouchScreen::ProcessTouchScreenData(const CNXTouchScreenAnalysis& analysis, CControllerGamepadData& data) {
  ProcessAxis(analysis, data, EAnalogAxis(kTouchX), EControl(kTouchLeft), EControl(kTouchRight), skTouchThreshold);
  // The game means kTouchDown, but takes the same control again.
  ProcessAxis(analysis, data, EAnalogAxis(kTouchY), EControl(kTouchUp), EControl(kTouchRight), skTouchThreshold);
  ProcessAxis(analysis, data, EAnalogAxis(kSwipeX), EControl(kSwipeLeft), EControl(kSwipeRight),
              CFinalInput::kSwipeDigitalThreshold);
  ProcessAxis(analysis, data, EAnalogAxis(kSwipeY), EControl(kSwipeUp), EControl(kSwipeDown),
              CFinalInput::kSwipeDigitalThreshold);
  for (int i = 0; i < CControllerGamepadAnalysis::kGestures; ++i) {
    const int gesture = CControllerGamepadAnalysis::skGestureButtonMapping[i];
    if (gesture != 0) {
      ProcessDigitalState(data.Touch(i), (analysis.GetGestures() & gesture) == gesture);
    }
  }
}

const CControllerGamepadData& CNXTouchScreen::GetGamepadData(int) const { return mData; }

void CNXTouchScreen::SetGamepadData(const CControllerGamepadData& data, int) { mData = data; }

IController::EDeviceType CNXTouchScreen::GetDeviceType(int) const { return mData.GetIsConnected() ? kCT_One : kCT_None; }

IController::EDeviceType CNXTouchScreen::GetStableDeviceType(int controller) const { return GetDeviceType(controller); }

void CNXTouchScreen::StopVibration(int) {}

void CNXTouchScreen::UpdateVibration() {}

void CNXTouchScreen::AppendLRAStates(int, const NController::SLRAState&, const NController::SLRAState&) {}

void CNXTouchScreen::Vibrate(int, CVibration&, EVibrationType, TSignalR< void, const bool >&) {}

void CNXTouchScreen::SetVibrationMixModes(int, EVibrationMixMode, EVibrationMixMode) {}

void CNXTouchScreen::SetAllowConnection(int, bool) {}

void CNXTouchScreen::ResetLeftCursor(int) {}

void CNXTouchScreen::ResetRightCursor(int) {}

bool CNXTouchScreen::CheckForInput(int) const { return mData.HasAnyPhysicalInput(); }

bool CNXTouchScreen::CheckForButtonInput(int) const { return mStates[0].count > 0; }

int CNXTouchScreen::GetMaximumDeviceCount() const { return 1; }
