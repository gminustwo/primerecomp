#include "Kyoto/Input/CVibrationHelper.hpp"

#include "nn/os.hpp"

CVibrationHelper::CVibrationHelper(const uchar* data, int size) : mWasPlaying(false), mPaused(false), mPauses(0) {
  const nn::Result result = mPlayer.Load(data, size);
  if (result.IsFailure()) {
    nn::result::detail::OnUnhandledResult(result);
  }
}

CVibrationHelper::~CVibrationHelper() {
  if (mPlayer.IsPlaying()) {
    mPlayer.Stop();
  }
  if (mLeft.IsConnected()) {
    mLeft.Disconnect();
  }
  if (mRight.IsConnected()) {
    mRight.Disconnect();
  }
  mPlayer.Unload();
  mPauseSlot.reset();
}

void CVibrationHelper::Vibrate(IController::EVibrationType type, nn::hid::VibrationNode& left,
                               nn::hid::VibrationNode& right, TSignalR< void, const bool >& pauseSignal) {
  mLeft.Connect(&mPlayer, &left);
  mRight.Connect(&mPlayer, &right);
  mPlayer.SetLoop(type == 1);
  mPlayer.Play();
  mPauseSlot = pauseSignal.Connect(TFunctorR< void, const bool >(this, &CVibrationHelper::SetPausedFromSignal));
}

void CVibrationHelper::SetPausedFromSignal(bool paused) {
  const bool wasPaused = mPauses > 0;
  mPauses += paused ? 1 : -1;
  if (wasPaused == (mPauses > 0) || mPaused) {
    return;
  }
  if (paused) {
    mWasPlaying = mPlayer.IsPlaying();
    if (mWasPlaying) {
      mPlayer.Stop();
    } else {
      mPauseSlot.reset();
    }
  } else if (mWasPlaying) {
    mPlayer.Play();
  }
}

void CVibrationHelper::SetPaused(bool paused) {
  if (mPaused == paused) {
    return;
  }
  mPaused = paused;
  if (mPauses > 0) {
    return;
  }
  if (paused) {
    mWasPlaying = mPlayer.IsPlaying();
    if (mWasPlaying) {
      mPlayer.Stop();
    }
  } else if (mWasPlaying) {
    mPlayer.Play();
  }
}

void CVibrationHelper::SetModulation(const NController::SLRAState& left, const NController::SLRAState& right) {
  if (mLeft.IsConnected()) {
    const nn::hid::VibrationModulation modulation = {left.mLowAmplitude, left.mLowFrequency, left.mHighAmplitude,
                                                     left.mHighFrequency};
    mLeft.SetModulation(modulation);
  }
  if (mRight.IsConnected()) {
    const nn::hid::VibrationModulation modulation = {right.mLowAmplitude, right.mLowFrequency, right.mHighAmplitude,
                                                     right.mHighFrequency};
    mRight.SetModulation(modulation);
  }
}

bool CVibrationHelper::GetIsPlaying() const { return mPlayer.IsPlaying(); }

float CVibrationHelper::GetCurrentTime() const {
  const float position = mPlayer.GetCurrentPosition();
  return position / mPlayer.GetFileInfo().samplingRate;
}

float CVibrationHelper::GetDuration() const {
  const float samples = mPlayer.GetFileInfo().sampleLength;
  return samples / mPlayer.GetFileInfo().samplingRate;
}
