#pragma once

#include "Kyoto/Input/CNXSixAxisAnalysis.hpp"
#include "Kyoto/Input/IController.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "nn/hid.hpp"
#include "rstl/array.hpp"

class COsContext;
enum EAnalogAxis : int;
enum EControl : int;

// The console's gamepads. The names of the fields are guesses.
class CNXJoyCon_NPad : public IController {
public:
  enum { kPads = 9, kHalves = 2 };

  explicit CNXJoyCon_NPad(const COsContext& context);
  ~CNXJoyCon_NPad() override;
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

  bool ShouldOpenControllerSupportApplet() const;
  void OpenControllerSupportApplet();

private:
  // What the console says about a gamepad, whatever its style.
  struct SGenericNpadState {
    inline SGenericNpadState() = default;

    long mSamplingNumber;
    nn::hid::NpadButtonSet mButtons;
    nn::hid::AnalogStickState mLeftStick;
    nn::hid::AnalogStickState mRightStick;
    nn::hid::NpadAttributesSet mAttributes;
    bool mLeftAtRest;
    bool mRightAtRest;
  };
  CHECK_SIZEOF(SGenericNpadState, 0x28);

  // A motor: what it is to do in this frame, and what the running vibrations make of it.
  struct SVibrationData {
    NController::SLRAState mState;
    nn::hid::VibrationTarget mTarget;
    nn::hid::VibrationWriter mWriter;
    nn::hid::VibrationMixer mMixer;
    nn::hid::VibrationNodeConnection mWriterToMixer;
    nn::hid::VibrationNodeConnection mMixerToTarget;
  };
  CHECK_SIZEOF(SVibrationData, 0x158);

  static int StaticVibrationThread(void* arg);
  static inline uint GetLeft(uint pad) { return pad * kHalves; }
  static inline uint GetRight(uint pad) { return pad * kHalves + 1; }

  void ResetSixAxisSensors(int pad, const nn::hid::NpadStyleSet& style);
  void ReadPadState();
  void ProcessDigitalState(CControllerButton& button, bool held);
  void ProcessInputData(uint pad, float dt);
  void SetInternalDeviceIdMapping(int controller, int pad);
  void ProcessStickAxis(const SGenericNpadState& state, CControllerGamepadData& data, EAnalogAxis axisX,
                        EControl negativeX, EControl positiveX, EAnalogAxis axisY, EControl negativeY,
                        EControl positiveY, CAbsAngle deadAngle, CRelAngle turn);
  void ProcessButtons(const SGenericNpadState& state, CControllerGamepadData& data);
  void ProcessAxis(float value, CControllerGamepadData& data, EAnalogAxis axis);
  int GetAxisRawValue(EAnalogAxis axis, const SGenericNpadState& state);

  uint mMinimumPads;
  uint mMaximumPads; // with 1 the first controller is whichever gamepad was used last
  uint mLastSupportedId;
  uint mFramesWithoutPads;
  bool mKeepFirstPad;
  bool mAskForPads;
  bool mShouldOpenSupportApplet;
  rstl::array< int, kPads > mPadOfController;
  rstl::array< CControllerGamepadData, kPads > mGamepads;
  rstl::array< nn::hid::NpadStyleSet, kPads > mStyles;
  rstl::array< SGenericNpadState, kPads > mStates;
  rstl::array< SGenericNpadState, kPads > x2098_;
  rstl::array< nn::hid::SixAxisSensorHandle, kPads * kHalves > mSensorHandles;
  rstl::array< nn::hid::SixAxisSensorState, kPads * kHalves > mSensorStates;
  rstl::array< CNXSixAxisAnalysis, kPads > mAnalyses;
  rstl::array< nn::hid::VibrationDeviceHandle, kPads * kHalves > mVibrationHandles;
  rstl::array< SVibrationData, kPads * kHalves > mVibrations;
};
CHECK_SIZEOF(CNXJoyCon_NPad, 0x4960);
