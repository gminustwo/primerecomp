#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "types.h"

namespace NGamepadAnalysis {

// The index that many further on (or back) in a ring of so many.
int sum_ring_buffer(int index, int offset, int size);
// From -1 to 1.
float normalize_screen_coordinate(int coordinate, int size);

} // namespace NGamepadAnalysis

// Finds taps and swipes in what a finger did lately. The names of the fields are guesses.
class CControllerGamepadAnalysis {
public:
  struct SAnalyzedInputData {
    inline SAnalyzedInputData() : mTime(-1.f), mTouched(0), mPosition(CVector2f::skZeroVector) {}

    float mTime; // since the one before
    int mTouched;
    CVector2f mPosition;
  };
  enum EGesture { kG_Touch = 0x1, kG_SwipeLeft = 0x2, kG_SwipeRight = 0x4, kG_SwipeDown = 0x8, kG_SwipeUp = 0x10 };
  enum { kGestures = 5 };

  static const float skSwipeTimeMin;
  static const float skSwipeTimeMax;
  static const float skSwipeLengthMin;
  static const float skSwipeLengthMax;
  static const int skGestureButtonMapping[kGestures];

  CControllerGamepadAnalysis();
  virtual ~CControllerGamepadAnalysis();
  virtual int GetSampleBufferSize() const = 0;
  virtual SAnalyzedInputData GetAnalyzedInputData(uint index) const = 0;
  void UpdateGestureData();

  inline SAnalyzedInputData GetCurrentInputData() const { return GetAnalyzedInputData(mCurrent); }
  inline int GetGestures() const { return mGestures; }
  inline const CVector2f& GetSwipe() const { return mSwipe; }

protected:
  uint mCurrent; // the newest sample
  int mGestures;
  CVector2f mSwipe;
};
