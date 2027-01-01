#pragma once

#include "Kyoto/Input/CNXTouchScreenAnalysis.hpp"
#include "Kyoto/Input/IController.hpp"

enum EAnalogAxis : int;
enum EControl : int;

// The console's touch screen. The names of the fields are guesses.
class CNXTouchScreen : public IController {
public:
  CNXTouchScreen();
  ~CNXTouchScreen() override;
  bool Initialize() override;
  void Poll(float dt) override;
  int GetMaximumDeviceCount() const override;
  const CControllerGamepadData& GetGamepadData(int controller) const override;
  void SetGamepadData(const CControllerGamepadData& data, int controller) override;
  EDeviceType GetDeviceType(int controller) const override;
  EDeviceType GetStableDeviceType(int controller) const override;
  void StopVibration(int controller) override;
  void UpdateVibration() override;
  void AppendLRAStates(int controller, const NController::SLRAState& left,
                       const NController::SLRAState& right) override;
  void Vibrate(int controller, CVibration& vibration, EVibrationType type,
               TSignalR< void, const bool >& pauseSignal) override;
  void SetVibrationMixModes(int controller, EVibrationMixMode first, EVibrationMixMode second) override;
  void SetAllowConnection(int controller, bool allow) override;
  void ResetLeftCursor(int controller) override;
  void ResetRightCursor(int controller) override;
  bool CheckForInput(int controller) const override;
  bool CheckForButtonInput(int controller) const override;

private:
  void ReadTouchScreenState(float dt);
  void ProcessTouchScreenData(const CNXTouchScreenAnalysis& analysis, CControllerGamepadData& data);
  void ProcessAxis(const CNXTouchScreenAnalysis& analysis, CControllerGamepadData& data, EAnalogAxis axis,
                   EControl negative, EControl positive, float threshold);
  void ProcessDigitalState(CControllerButton& button, bool held);
  float GetAxisRawValue(EAnalogAxis axis, const CNXTouchScreenAnalysis& analysis);

  CControllerGamepadData mData;
  uint x374_;
  CNXTouchScreenAnalysis::TState mStates[CNXTouchScreenAnalysis::kTouches];
  uint mStateCount;
  CNXTouchScreenAnalysis mAnalysis;
};
CHECK_SIZEOF(CNXTouchScreen, 0x20528);
