#include "Kyoto/Input/CNXTouchScreenAnalysis.hpp"

#include "Kyoto/Basics/COsContext.hpp"

CNXTouchScreenAnalysis::CNXTouchScreenAnalysis() : mSamples(kSamples, SAnalyzedInputData_NXTouchScreen()) {}

CNXTouchScreenAnalysis::~CNXTouchScreenAnalysis() {}

// The finger of the newest of the states that has one; without one it stays where it was.
void SAnalyzedInputData_NXTouchScreen::Update(const nn::hid::TouchScreenState< 16 >* states, CVector2f lastPosition,
                                              uint count, float dt) {
  mInput.mPosition = lastPosition;

  // The newer states count more.
  uint touched = 0;
  bool found = false;
  for (uint i = 0; i < count; ++i) {
    if (states[i].count > 0) {
      if (!found) {
        mInput.mPosition.SetX(
            NGamepadAnalysis::normalize_screen_coordinate(states[i].touches[0].x, COsContext::GetHandheldFullWidth()));
        mInput.mPosition.SetY(
            NGamepadAnalysis::normalize_screen_coordinate(states[i].touches[0].y, COsContext::GetHandheldFullHeight()));
      }
      touched += count - i;
      found = true;
    }
  }
  mInput.mTouched = int(touched) > int((count - 1) * count) >> 1;
  mInput.mTime = dt;
  mState = states[0];
}

void CNXTouchScreenAnalysis::Update(const TState* states, uint count, float dt) {
  const CVector2f lastPosition = mSamples[mCurrent].mInput.mPosition;
  const int current = NGamepadAnalysis::sum_ring_buffer(mCurrent, 1, kSamples);
  mSamples[current].Update(states, lastPosition, count, dt);
  mCurrent = current;
  UpdateGestureData();
}

CControllerGamepadAnalysis::SAnalyzedInputData CNXTouchScreenAnalysis::GetAnalyzedInputData(uint index) const {
  if (index >= kSamples) {
    return SAnalyzedInputData();
  }
  return mSamples[index].mInput;
}

int CNXTouchScreenAnalysis::GetSampleBufferSize() const { return kSamples; }
