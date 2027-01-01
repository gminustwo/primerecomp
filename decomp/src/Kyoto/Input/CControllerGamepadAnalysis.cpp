#include "Kyoto/Input/CControllerGamepadAnalysis.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"

const float CControllerGamepadAnalysis::skSwipeTimeMin = 0.2f;
const float CControllerGamepadAnalysis::skSwipeTimeMax = 0.5f;
const float CControllerGamepadAnalysis::skSwipeLengthMin = 0.5f;
const float CControllerGamepadAnalysis::skSwipeLengthMax = 1.f;
const int CControllerGamepadAnalysis::skGestureButtonMapping[kGestures] = {kG_Touch, kG_SwipeLeft, kG_SwipeRight,
                                                                           kG_SwipeDown, kG_SwipeUp};

int NGamepadAnalysis::sum_ring_buffer(int index, int offset, int size) {
  int result = (offset + index) % size - size;
  do {
    result += size;
  } while (result < 0);
  return result;
}

float NGamepadAnalysis::normalize_screen_coordinate(int coordinate, int size) {
  return float(coordinate) * FastReciprocalF(float(size) * 0.5f) - 1.f;
}

CControllerGamepadAnalysis::CControllerGamepadAnalysis() : mCurrent(0), mGestures(0), mSwipe(CVector2f::skZeroVector) {}

CControllerGamepadAnalysis::~CControllerGamepadAnalysis() {}

// A swipe ends when the finger is lifted: how long it was down and how far it got decide.
void CControllerGamepadAnalysis::UpdateGestureData() {
  mGestures = 0;
  mSwipe = CVector2f::skZeroVector;
  if (GetAnalyzedInputData(mCurrent).mTouched == 1) {
    mGestures |= kG_Touch;
    return;
  }

  int index = NGamepadAnalysis::sum_ring_buffer(mCurrent, -1, GetSampleBufferSize());
  const SAnalyzedInputData last = GetAnalyzedInputData(index);
  if (last.mTouched != 1) {
    return;
  }
  float time = last.mTime;
  const CVector2f end = GetAnalyzedInputData(index).mPosition;
  CVector2f start = CVector2f::skZeroVector;
  index = NGamepadAnalysis::sum_ring_buffer(index, -1, GetSampleBufferSize());
  while (time <= skSwipeTimeMax) {
    if (uint(index) != mCurrent) {
      const SAnalyzedInputData data = GetAnalyzedInputData(index);
      if (data.mTouched == 1) {
        index = NGamepadAnalysis::sum_ring_buffer(index, -1, GetSampleBufferSize());
        time += data.mTime;
        continue;
      }
      start = GetAnalyzedInputData(NGamepadAnalysis::sum_ring_buffer(index, 1, GetSampleBufferSize())).mPosition;
    }

    if (time >= skSwipeTimeMin) {
      const CVector2f swipe(end.GetX() - start.GetX(), end.GetY() - start.GetY());
      if (swipe.Magnitude() >= skSwipeLengthMin) {
        const EGesture sideways = swipe.GetX() >= 0.f ? kG_SwipeRight : kG_SwipeLeft;
        const EGesture upOrDown = swipe.GetY() >= 0.f ? kG_SwipeUp : kG_SwipeDown;
        mGestures |= __builtin_fabsf(swipe.GetX()) >= __builtin_fabsf(swipe.GetY()) ? sideways : upOrDown;
        mSwipe = swipe;
      }
    }
    return;
  }
}
