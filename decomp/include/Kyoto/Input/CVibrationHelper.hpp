#pragma once

#include "Kyoto/Input/IController.hpp"
#include "nn/hid.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"

// The console's side of a vibration: plays it on the two halves of a gamepad. The names of the fields are guesses.
class CVibrationHelper {
public:
  CVibrationHelper(const uchar* data, int size);
  ~CVibrationHelper();
  void Vibrate(IController::EVibrationType type, nn::hid::VibrationNode& left, nn::hid::VibrationNode& right,
               TSignalR< void, const bool >& pauseSignal);
  void SetPausedFromSignal(bool paused);
  void SetPaused(bool paused);
  void SetModulation(const NController::SLRAState& left, const NController::SLRAState& right);
  bool GetIsPlaying() const;
  float GetCurrentTime() const;
  float GetDuration() const;

private:
  nn::hid::VibrationPlayer mPlayer;
  nn::hid::VibrationNodeConnection mLeft;
  nn::hid::VibrationNodeConnection mRight;
  bool mWasPlaying; // when it was paused
  bool mPaused;
  int mPauses; // from the signal
  rstl::single_ptr< ISlot > mPauseSlot;
};
CHECK_SIZEOF(CVibrationHelper, 0x150);
