#include "Kyoto/Input/CNXJoyCon_NPad.hpp"

#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Input/CVibration.hpp"
#include "Kyoto/Input/CVibrationHelper.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/string.hpp"

// The names of all of these are guesses.
enum { kFirstButton = 0xf, kButtons = 132, kFirstPressedButton = kFirstButton, kEndPressedButton = 0x2d };
enum { kVirtualButtons = 14 };
enum { kStickLeftX, kStickLeftY, kStickRightX, kStickRightY };
enum {
  kC_Connected = 137,
  kC_AnyInput,
  kC_AnyLeftMotion,
  kC_AnyRightMotion,
  kC_LeftSensorConnected,
  kC_RightSensorConnected,
  kC_LeftSensorInterpolated,
  kC_RightSensorInterpolated,
  kC_FullKey,
  kC_Handheld
};
enum { kFramesUntilSupportApplet = 300, kSensorsPerHalf = 2 };

static const nn::hid::NpadIdType skPadIds[CNXJoyCon_NPad::kPads] = {0x20, 0, 1, 2, 3, 4, 5, 6, 7}; // handheld first
// The console's button for each of ours, or -1.
static const int skButtonBits[kButtons] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 13, 15, 12, 14, 0,  1,  3,  2,  6,  7,
    8,  9,  11, 10, -1, -1, 4,  5,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
static const nn::hid::VibrationMixMode skMixModes[] = {nn::hid::VibrationMixMode_Strongest,
                                                       nn::hid::VibrationMixMode_StrongestPerBand,
                                                       nn::hid::VibrationMixMode_Sum};

static const float skStickScale = FastReciprocalF(32767.f);
static int sVibrationUsers;
static CThread sVibrationThread;

CNXJoyCon_NPad::CNXJoyCon_NPad(const COsContext&)
: mMinimumPads(1)
, mMaximumPads(1)
, mLastSupportedId(1)
, mFramesWithoutPads(0)
, mKeepFirstPad(false)
, mAskForPads(true)
, mShouldOpenSupportApplet(false)
, mPadOfController()
, mGamepads()
, mStyles()
, mStates()
, x2098_()
, mSensorHandles()
, mSensorStates()
, mAnalyses()
, mVibrationHandles()
, mVibrations() {
  for (int i = 0; i < kPads; ++i) {
    mPadOfController[i] = i;
  }
  if (__atomic_fetch_add(&sVibrationUsers, 1, __ATOMIC_ACQ_REL) == 0) {
    sVibrationThread.Run(rstl::string_l("VibrationThread"), StaticVibrationThread, nullptr, CThread::kRH_Core0);
  }
}

int CNXJoyCon_NPad::StaticVibrationThread(void*) {
  const uint ms = nn::hid::VibrationNode::DefaultVibrationSampleInterval.GetMilliSeconds();
  while (__atomic_load_n(&sVibrationUsers, __ATOMIC_RELAXED) != 0) {
    CThread::SleepCurrentThread(ms);
    nn::hid::VibrationNode::Update();
  }
  return 0;
}

CNXJoyCon_NPad::~CNXJoyCon_NPad() {
  if (__atomic_sub_fetch(&sVibrationUsers, 1, __ATOMIC_ACQ_REL) == 0) {
    sVibrationThread.Join();
  }
}

bool CNXJoyCon_NPad::Initialize() {
  nn::hid::InitializeNpad();
  nn::hid::SetNpadJoyHoldType(nn::hid::NpadJoyHoldType_Horizontal);
  for (int i = 0; i < kPads; ++i) {
    mStyles[i] = nn::hid::GetNpadStyleSet(skPadIds[i]);
    if (mStyles[i].IsAnyOn()) {
      ResetSixAxisSensors(i, mStyles[i]);
    }
    const nn::hid::NpadStyleSet style = {{1u << nn::hid::NpadStyleBit_JoyDual}};
    const int count = nn::hid::GetVibrationDeviceHandles(&mVibrationHandles[GetLeft(i)], kHalves, skPadIds[i], style);
    for (int half = 0; half < count; ++half) {
      const nn::hid::VibrationDeviceHandle& handle = mVibrationHandles[GetLeft(i) + half];
      SVibrationData& vibration = mVibrations[GetLeft(i) + half];
      nn::hid::InitializeVibrationDevice(handle);
      vibration.mWriter.Write(nn::hid::VibrationValue::Make());
      vibration.mMixer.SetMixMode(nn::hid::VibrationMixMode_Sum);
      vibration.mWriterToMixer.Connect(&vibration.mWriter, &vibration.mMixer);
      vibration.mMixerToTarget.Connect(&vibration.mMixer, &vibration.mTarget);
      vibration.mTarget.SetVibrationDeviceHandle(handle);
    }
  }
  nn::hid::SetSupportedNpadIdType(skPadIds, mLastSupportedId + 1);
  const nn::hid::NpadStyleSet styles = {{1u << nn::hid::NpadStyleBit_FullKey | 1u << nn::hid::NpadStyleBit_Handheld |
                                         1u << nn::hid::NpadStyleBit_JoyDual}};
  nn::hid::SetSupportedNpadStyleSet(styles);
  ReadPadState();
  return true;
}

void CNXJoyCon_NPad::ResetSixAxisSensors(int pad, const nn::hid::NpadStyleSet& style) {
  nn::hid::SixAxisSensorHandle* const handles = &mSensorHandles[GetLeft(pad)];
  const int count = nn::hid::GetSixAxisSensorHandles(handles, kHalves, skPadIds[pad], style);
  for (int i = 0; i < count && i < kHalves; ++i) {
    nn::hid::StartSixAxisSensor(handles[i]);
    nn::hid::SetGyroscopeZeroDriftMode(handles[i], nn::hid::GyroscopeZeroDriftMode_Tight);
  }
  mAnalyses[pad] = CNXSixAxisAnalysis();
}

void CNXJoyCon_NPad::ReadPadState() {
  for (int i = 0; i < kPads; ++i) {
    const nn::hid::NpadIdType& id = skPadIds[i];
    const nn::hid::NpadStyleSet lastStyle = mStyles[i];
    SGenericNpadState& state = mStates[i];
    CControllerGamepadData& data = mGamepads[i];
    mStyles[i] = nn::hid::GetNpadStyleSet(id);
    state.mAttributes.mStorages[0] = 0;
    state.mLeftAtRest = true;
    state.mRightAtRest = true;

    bool connected = false;
    if (!mStyles[i].IsAnyOn()) {
      state.mButtons.mStorages[0] = 0;
    } else {
      if (lastStyle != mStyles[i]) {
        ResetSixAxisSensors(i, mStyles[i]);
      }
      nn::hid::GetSixAxisSensorState(&mSensorStates[GetLeft(i)], mSensorHandles[GetLeft(i)]);
      state.mLeftAtRest = nn::hid::IsSixAxisSensorAtRest(mSensorHandles[GetLeft(i)]);
      connected = true;
      if (mStyles[i].Test(nn::hid::NpadStyleBit_JoyDual)) {
        nn::hid::GetSixAxisSensorState(&mSensorStates[GetRight(i)], mSensorHandles[GetRight(i)]);
        state.mRightAtRest = nn::hid::IsSixAxisSensorAtRest(mSensorHandles[GetRight(i)]);
        nn::hid::NpadJoyDualState pad;
        nn::hid::GetNpadState(&pad, id);
        state.mSamplingNumber = pad.samplingNumber;
        state.mButtons = pad.buttons;
        state.mLeftStick = pad.analogStickL;
        state.mRightStick = pad.analogStickR;
        state.mAttributes = pad.attributes;
        const uint both = 1u << nn::hid::NpadAttributeBit_IsLeftConnected | 1u << nn::hid::NpadAttributeBit_IsRightConnected;
        connected = (pad.attributes.mStorages[0] & both) == both;
      } else {
        mSensorStates[GetRight(i)] = mSensorStates[GetLeft(i)];
        state.mRightAtRest = state.mLeftAtRest;
      }
      if (mStyles[i].Test(nn::hid::NpadStyleBit_FullKey)) {
        nn::hid::NpadFullKeyState pad;
        nn::hid::GetNpadState(&pad, id);
        state.mSamplingNumber = pad.samplingNumber;
        state.mButtons = pad.buttons;
        state.mLeftStick = pad.analogStickL;
        state.mRightStick = pad.analogStickR;
        state.mAttributes = pad.attributes;
      }
      if (mStyles[i].Test(nn::hid::NpadStyleBit_Handheld)) {
        nn::hid::NpadHandheldState pad;
        nn::hid::GetNpadState(&pad, id);
        state.mSamplingNumber = pad.samplingNumber;
        state.mButtons = pad.buttons;
        state.mLeftStick = pad.analogStickL;
        state.mRightStick = pad.analogStickR;
      }
    }

    bool disconnected = false;
    if (connected != data.GetIsConnected()) {
      data.SetIsConnected(connected);
      if (!connected) {
        data.ClearAxes();
        data.ClearButtonStates();
        data.ClearTouchScreenData();
        disconnected = true;
      }
    }
    data.SetWasDisconnected(disconnected);
  }
}

// One of the real buttons, which come before all others.
static inline bool AnyPressed(const CControllerGamepadData& data) {
  for (int i = kFirstPressedButton; i < kEndPressedButton; ++i) {
    if (data.GetButton(i).IsPressed()) {
      return true;
    }
  }
  return false;
}

void CNXJoyCon_NPad::Poll(float dt) {
  ReadPadState();
  int pressedPad = -1;
  int lastPad = -1;
  uint connected = 0;
  uint others = 0;
  for (uint i = 0; i < kPads; ++i) {
    CControllerGamepadData& data = mGamepads[i];
    ProcessDigitalState(data.Button(kC_Connected), data.GetIsConnected());
    if (!data.GetIsConnected()) {
      continue;
    }
    ProcessInputData(i, dt);
    if (mMaximumPads != 1) {
      continue; // not counted either
    }
    if (!mKeepFirstPad) {
      if (i != uint(mPadOfController[0]) && AnyPressed(data)) {
        pressedPad = i;
      }
    } else if (i != 0) {
      ++others;
    } else if (mPadOfController[0] != 0 && AnyPressed(data)) {
      StopVibration(0);
      mShouldOpenSupportApplet = true;
    }
    ++connected;
    lastPad = i;
  }

  if (mMaximumPads == 1) {
    if (mKeepFirstPad) {
      const bool isFirst = mPadOfController[0] == 0 && mGamepads[0].GetIsConnected();
      if (others > 1 || (others != 0 && isFirst)) {
        StopVibration(0);
        mShouldOpenSupportApplet = true;
      }
    } else if (pressedPad != -1) {
      SetInternalDeviceIdMapping(0, pressedPad);
    } else if (connected == 1 && lastPad != -1) {
      SetInternalDeviceIdMapping(0, lastPad);
    }
  }

  if (mAskForPads && connected < mMinimumPads) {
    if (++mFramesWithoutPads >= kFramesUntilSupportApplet) {
      mFramesWithoutPads = 0;
      mShouldOpenSupportApplet = true;
    }
  } else {
    mFramesWithoutPads = 0;
  }
}

void CNXJoyCon_NPad::ProcessDigitalState(CControllerButton& button, bool held) { button.Update(held); }

void CNXJoyCon_NPad::ProcessInputData(uint pad, float dt) {
  const nn::hid::SixAxisSensorState& left = mSensorStates[GetLeft(pad)];
  const nn::hid::SixAxisSensorState& right = mSensorStates[GetRight(pad)];
  const SGenericNpadState& state = mStates[pad];
  CNXSixAxisAnalysis& analysis = mAnalyses[pad];
  CControllerGamepadData& data = mGamepads[pad];
  analysis.Update(left, right, dt);
  data.SetAnyMotion(!state.mLeftAtRest, !state.mRightAtRest);
  ProcessDigitalState(data.Button(kC_AnyLeftMotion), data.HasAnyLeftMotionInput());
  ProcessDigitalState(data.Button(kC_AnyRightMotion), data.HasAnyRightMotionInput());
  ProcessDigitalState(data.Button(kC_LeftSensorConnected),
                      left.attributes.Test(nn::hid::SixAxisSensorAttributeBit_IsConnected));
  ProcessDigitalState(data.Button(kC_RightSensorConnected),
                      right.attributes.Test(nn::hid::SixAxisSensorAttributeBit_IsConnected));
  ProcessDigitalState(data.Button(kC_LeftSensorInterpolated),
                      left.attributes.Test(nn::hid::SixAxisSensorAttributeBit_IsInterpolated));
  ProcessDigitalState(data.Button(kC_RightSensorInterpolated),
                      right.attributes.Test(nn::hid::SixAxisSensorAttributeBit_IsInterpolated));
  ProcessDigitalState(data.Button(kC_FullKey), mStyles[pad].Test(nn::hid::NpadStyleBit_FullKey));
  ProcessDigitalState(data.Button(kC_Handheld), mStyles[pad].Test(nn::hid::NpadStyleBit_Handheld));
  data.SetVirtualButtons(analysis.GetVirtualButtons());

  ProcessStickAxis(state, data, EAnalogAxis(kStickLeftX), EControl(0x14), EControl(0x13), EAnalogAxis(kStickLeftY),
                   EControl(0x11), EControl(0x10), CAbsAngle::FromDegrees(3.f), CRelAngle::FromRadians(0.f));
  ProcessStickAxis(state, data, EAnalogAxis(kStickRightX), EControl(0x1a), EControl(0x19), EAnalogAxis(kStickRightY),
                   EControl(0x17), EControl(0x16), CAbsAngle::FromDegrees(5.f), CRelAngle::FromRadians(0.f));
  ProcessButtons(state, data);

  ProcessAxis(analysis.GetLeftAcceleration().GetX(), data, EAnalogAxis(14));
  ProcessAxis(analysis.GetLeftAcceleration().GetY(), data, EAnalogAxis(15));
  ProcessAxis(analysis.GetLeftAcceleration().GetZ(), data, EAnalogAxis(16));
  ProcessAxis(analysis.GetRightAcceleration().GetX(), data, EAnalogAxis(28));
  ProcessAxis(analysis.GetRightAcceleration().GetY(), data, EAnalogAxis(29));
  ProcessAxis(analysis.GetRightAcceleration().GetZ(), data, EAnalogAxis(30));
  ProcessAxis(analysis.GetLeftAngularVelocity().GetX(), data, EAnalogAxis(17));
  ProcessAxis(analysis.GetLeftAngularVelocity().GetY(), data, EAnalogAxis(18));
  ProcessAxis(-analysis.GetLeftAngularVelocity().GetZ(), data, EAnalogAxis(19));
  ProcessAxis(analysis.GetRightAngularVelocity().GetX(), data, EAnalogAxis(31));
  ProcessAxis(analysis.GetRightAngularVelocity().GetY(), data, EAnalogAxis(32));
  ProcessAxis(-analysis.GetRightAngularVelocity().GetZ(), data, EAnalogAxis(33));
  ProcessAxis(analysis.GetLeftTiltX(), data, EAnalogAxis(21));
  ProcessAxis(analysis.GetLeftTiltY(), data, EAnalogAxis(20));
  ProcessAxis(analysis.GetRightTiltX(), data, EAnalogAxis(35));
  ProcessAxis(analysis.GetRightTiltY(), data, EAnalogAxis(34));
  ProcessAxis(analysis.GetLeftCursor().GetX(), data, EAnalogAxis(22));
  ProcessAxis(analysis.GetLeftCursor().GetY(), data, EAnalogAxis(23));
  ProcessAxis(analysis.GetRightCursor().GetX(), data, EAnalogAxis(36));
  ProcessAxis(analysis.GetRightCursor().GetY(), data, EAnalogAxis(37));
  ProcessAxis(analysis.GetLeftCursorVelocity().GetX(), data, EAnalogAxis(4));
  ProcessAxis(analysis.GetLeftCursorVelocity().GetY(), data, EAnalogAxis(5));
  ProcessAxis(analysis.GetRightCursorVelocity().GetX(), data, EAnalogAxis(6));
  ProcessAxis(analysis.GetRightCursorVelocity().GetY(), data, EAnalogAxis(7));
  ProcessAxis(analysis.GetLeftDown().GetX(), data, EAnalogAxis(24));
  ProcessAxis(analysis.GetLeftDown().GetY(), data, EAnalogAxis(25));
  ProcessAxis(analysis.GetLeftDown().GetZ(), data, EAnalogAxis(26));
  ProcessAxis(analysis.GetLeftRestingAcceleration(), data, EAnalogAxis(27));
  ProcessAxis(analysis.GetRightDown().GetX(), data, EAnalogAxis(38));
  ProcessAxis(analysis.GetRightDown().GetY(), data, EAnalogAxis(39));
  ProcessAxis(analysis.GetRightDown().GetZ(), data, EAnalogAxis(40));
  ProcessAxis(analysis.GetRightRestingAcceleration(), data, EAnalogAxis(41));
  ProcessDigitalState(data.Button(kC_AnyInput), data.HasAnyPhysicalInput());
}

// The controller that had the gamepad gets the other one, and the motors go with them.
void CNXJoyCon_NPad::SetInternalDeviceIdMapping(int controller, int pad) {
  const int lastPad = mPadOfController[controller];
  if (lastPad == pad) {
    return;
  }
  int other = 0;
  while (other < kPads - 1 && mPadOfController[other] != pad) {
    ++other;
  }
  mPadOfController[controller] = pad;
  mPadOfController[other] = lastPad;
  mVibrations[controller * kHalves].mTarget.SetVibrationDeviceHandle(mVibrationHandles[pad * kHalves]);
  mVibrations[controller << 1 | 1].mTarget.SetVibrationDeviceHandle(mVibrationHandles[pad << 1 | 1]);
  mVibrations[other * kHalves].mTarget.SetVibrationDeviceHandle(mVibrationHandles[lastPad * kHalves]);
  mVibrations[other << 1 | 1].mTarget.SetVibrationDeviceHandle(mVibrationHandles[lastPad << 1 | 1]);
}

int CNXJoyCon_NPad::GetAxisRawValue(EAnalogAxis axis, const SGenericNpadState& state) {
  switch (int(axis)) {
  case kStickLeftX:
    return state.mLeftStick.x;
  case kStickLeftY:
    return state.mLeftStick.y;
  case kStickRightX:
    return state.mRightStick.x;
  case kStickRightY:
    return state.mRightStick.y;
  default:
    return 0;
  }
}

void CNXJoyCon_NPad::ProcessStickAxis(const SGenericNpadState& state, CControllerGamepadData& data, EAnalogAxis axisX,
                                      EControl negativeX, EControl positiveX, EAnalogAxis axisY, EControl negativeY,
                                      EControl positiveY, CAbsAngle deadAngle, CRelAngle turn) {
  const CVector2f raw(float(GetAxisRawValue(axisX, state)), float(GetAxisRawValue(axisY, state)));
  const CVector2f stick =
      NController::ApplyDeadZoneToStick(raw * skStickScale, 0.05f, 0.96f, 0.96f, deadAngle, turn);
  data.Axis(axisX).SetValue(stick.GetX(), kRelativeMinimum, kRelativeMaximum);
  data.Button(negativeX).Update(stick.GetX() <= -CFinalInput::kAnalogAxisDigitalThreshold);
  data.Button(positiveX).Update(stick.GetX() >= CFinalInput::kAnalogAxisDigitalThreshold);
  data.Axis(axisY).SetValue(stick.GetY(), kRelativeMinimum, kRelativeMaximum);
  data.Button(negativeY).Update(stick.GetY() <= -CFinalInput::kAnalogAxisDigitalThreshold);
  data.Button(positiveY).Update(stick.GetY() >= CFinalInput::kAnalogAxisDigitalThreshold);
}

void CNXJoyCon_NPad::ProcessButtons(const SGenericNpadState& state, CControllerGamepadData& data) {
  for (int i = 0; i < kButtons; ++i) {
    const int bit = skButtonBits[i];
    if (bit != -1) {
      data.Button(kFirstButton + i).Update(state.mButtons.Test(bit));
    }
  }
  const uint virtualButtons = data.GetVirtualButtons();
  for (int i = 0; i < kVirtualButtons; ++i) {
    data.VirtualButton(i).Update((virtualButtons & 2u << i) != 0);
  }
}

void CNXJoyCon_NPad::ProcessAxis(float value, CControllerGamepadData& data, EAnalogAxis axis) {
  data.Axis(axis).SetValue(value);
}

int CNXJoyCon_NPad::GetMaximumDeviceCount() const { return kPads; }

const CControllerGamepadData& CNXJoyCon_NPad::GetGamepadData(int controller) const {
  if (uint(controller) >= kPads) {
    static const CControllerGamepadData skNothing;
    return skNothing;
  }
  return mGamepads[mPadOfController[controller]];
}

void CNXJoyCon_NPad::SetGamepadData(const CControllerGamepadData& data, int controller) {
  if (uint(controller) < kPads) {
    mGamepads[mPadOfController[controller]] = data;
  }
}

IController::EDeviceType CNXJoyCon_NPad::GetDeviceType(int controller) const {
  if (uint(controller) >= kPads) {
    return kCT_None;
  }
  return mGamepads[mPadOfController[controller]].GetIsConnected() ? kCT_Pad : kCT_None;
}

IController::EDeviceType CNXJoyCon_NPad::GetStableDeviceType(int controller) const { return GetDeviceType(controller); }

void CNXJoyCon_NPad::StopVibration(int controller) {
  if (uint(controller) >= kPads) {
    return;
  }
  const int pad = mPadOfController[controller];
  const nn::hid::VibrationValue value = nn::hid::VibrationValue::Make();
  nn::hid::SendVibrationValue(mVibrationHandles[GetLeft(pad)], value);
  nn::hid::SendVibrationValue(mVibrationHandles[GetRight(pad)], value);
}

// Frequencies that were added up are still weighed by their amplitudes.
static inline float GetFrequency(float amplitude, float frequency, float restingFrequency,
                                 nn::hid::VibrationMixMode mode) {
  if (amplitude <= 0.f) {
    return restingFrequency;
  }
  return mode == nn::hid::VibrationMixMode_Sum ? frequency / amplitude : frequency;
}

void CNXJoyCon_NPad::UpdateVibration() {
  for (SVibrationData& vibration : mVibrations) {
    NController::SLRAState& state = vibration.mState;
    const nn::hid::VibrationMixMode mode = vibration.mMixer.GetMixMode();
    const nn::hid::VibrationValue value = {
        state.mLowAmplitude, GetFrequency(state.mLowAmplitude, state.mLowFrequency, 160.f, mode), state.mHighAmplitude,
        GetFrequency(state.mHighAmplitude, state.mHighFrequency, 320.f, mode)};
    state = NController::SLRAState();
    vibration.mWriter.Write(value);
  }
}

static void AppendLRAState(NController::SLRAState& to, const NController::SLRAState& from,
                           nn::hid::VibrationMixMode mode) {
  switch (mode) {
  case nn::hid::VibrationMixMode_Last:
    to = from;
    break;
  case nn::hid::VibrationMixMode_Strongest:
    if ((from.mLowAmplitude > to.mLowAmplitude && from.mLowAmplitude > to.mHighAmplitude) ||
        (from.mHighAmplitude > to.mLowAmplitude && from.mHighAmplitude > to.mHighAmplitude)) {
      to = from;
    }
    break;
  case nn::hid::VibrationMixMode_StrongestPerBand:
    if (from.mLowAmplitude > to.mLowAmplitude) {
      to.mLowAmplitude = from.mLowAmplitude;
      to.mLowFrequency = from.mLowFrequency;
    }
    if (from.mHighAmplitude > to.mHighAmplitude) {
      to.mHighAmplitude = from.mHighAmplitude;
      to.mHighFrequency = from.mHighFrequency;
    }
    break;
  case nn::hid::VibrationMixMode_Sum:
    to.mLowAmplitude += from.mLowAmplitude;
    to.mLowFrequency += from.mLowFrequency * from.mLowAmplitude;
    to.mHighAmplitude += from.mHighAmplitude;
    to.mHighFrequency += from.mHighFrequency * from.mHighAmplitude;
    break;
  }
}

void CNXJoyCon_NPad::AppendLRAStates(int controller, const NController::SLRAState& left,
                                     const NController::SLRAState& right) {
  if (uint(controller) >= kPads) {
    return;
  }
  SVibrationData& leftVibration = mVibrations[GetLeft(controller)];
  AppendLRAState(leftVibration.mState, left, leftVibration.mMixer.GetMixMode());
  SVibrationData& rightVibration = mVibrations[GetRight(controller)];
  AppendLRAState(rightVibration.mState, right, rightVibration.mMixer.GetMixMode());
}

void CNXJoyCon_NPad::Vibrate(int controller, CVibration& vibration, EVibrationType type,
                             TSignalR< void, const bool >& pauseSignal) {
  if (uint(controller) < kPads) {
    vibration.VibrationHelper()->Vibrate(type, mVibrations[GetLeft(controller)].mMixer,
                                         mVibrations[GetRight(controller)].mMixer, pauseSignal);
  }
}

void CNXJoyCon_NPad::SetVibrationMixModes(int controller, EVibrationMixMode first, EVibrationMixMode second) {
  if (uint(controller) < kPads) {
    mVibrations[GetLeft(controller)].mMixer.SetMixMode(skMixModes[first]);
    mVibrations[GetRight(controller)].mMixer.SetMixMode(skMixModes[second]);
  }
}

void CNXJoyCon_NPad::SetAllowConnection(int, bool) {}

void CNXJoyCon_NPad::ResetLeftCursor(int controller) {
  if (uint(controller) < kPads) {
    mAnalyses[mPadOfController[controller]].ResetLeftCursor();
  }
}

void CNXJoyCon_NPad::ResetRightCursor(int controller) {
  if (uint(controller) < kPads) {
    mAnalyses[mPadOfController[controller]].ResetRightCursor();
  }
}

bool CNXJoyCon_NPad::CheckForInput(int controller) const {
  if (uint(controller) >= kPads) {
    return false;
  }
  const CControllerGamepadData data = mGamepads[mPadOfController[controller]];
  return data.HasAnyPhysicalInput() || data.HasAnyLeftMotionInput() || data.HasAnyRightMotionInput();
}

bool CNXJoyCon_NPad::CheckForButtonInput(int controller) const {
  if (uint(controller) >= kPads) {
    return false;
  }
  return mStates[mPadOfController[controller]].mButtons.IsAnyOn();
}

bool CNXJoyCon_NPad::ShouldOpenControllerSupportApplet() const { return mShouldOpenSupportApplet; }

// The console's own screen for choosing the gamepads. It says which one a single player took.
void CNXJoyCon_NPad::OpenControllerSupportApplet() {
  mShouldOpenSupportApplet = false;
  nn::hid::ControllerSupportArg arg;
  arg.playerCountMin = mMinimumPads;
  arg.playerCountMax = mMaximumPads;
  arg.enableTakeOverConnection = true;
  arg.enableLeftJustify = true;
  arg.enablePermitJoyDual = true;
  arg.enableSingleMode = mMaximumPads == 1;
  arg.enableIdentificationColor = true;
  arg.enableExplainText = false;
  nn::hid::ControllerSupportResultInfo info;
  nn::hid::ShowControllerSupport(&info, arg);

  if (mMaximumPads != 1 && info.playerCount != 1) {
    for (int i = 0; i < kPads - 1; ++i) {
      SetInternalDeviceIdMapping(i, i + 1);
    }
    SetInternalDeviceIdMapping(kPads - 1, 0);
    return;
  }
  switch (info.selectedId) {
  case 0:
    SetInternalDeviceIdMapping(0, 1);
    break;
  case 1:
    SetInternalDeviceIdMapping(0, 2);
    break;
  case 2:
    SetInternalDeviceIdMapping(0, 3);
    break;
  case 3:
    SetInternalDeviceIdMapping(0, 4);
    break;
  case 4:
    SetInternalDeviceIdMapping(0, 5);
    break;
  case 5:
    SetInternalDeviceIdMapping(0, 6);
    break;
  case 6:
    SetInternalDeviceIdMapping(0, 7);
    break;
  case 7:
    SetInternalDeviceIdMapping(0, 8);
    break;
  case 0x20:
    SetInternalDeviceIdMapping(0, 0);
    break;
  }
}
