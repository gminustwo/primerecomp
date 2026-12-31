#pragma once

#include "Kyoto/Input/CControllerGamepadAnalysis.hpp"
#include "nn/hid.hpp"
#include "rstl/reserved_vector.hpp"

// A frame of the touch screen.
struct SAnalyzedInputData_NXTouchScreen {
  inline SAnalyzedInputData_NXTouchScreen() : mInput(), mState() {}
  // Several states may have come since the last frame.
  void Update(const nn::hid::TouchScreenState< 16 >* states, CVector2f lastPosition, uint count, float dt);

  CControllerGamepadAnalysis::SAnalyzedInputData mInput;
  nn::hid::TouchScreenState< 16 > mState;
};
CHECK_SIZEOF(SAnalyzedInputData_NXTouchScreen, 0x2a0);

// What the touch screen said in the last frames. The names of the fields are guesses.
class CNXTouchScreenAnalysis : public CControllerGamepadAnalysis {
public:
  enum { kSamples = 180, kTouches = 16 };
  typedef nn::hid::TouchScreenState< kTouches > TState;

  CNXTouchScreenAnalysis();
  ~CNXTouchScreenAnalysis() override;
  int GetSampleBufferSize() const override;
  SAnalyzedInputData GetAnalyzedInputData(uint index) const override;
  void Update(const TState* states, uint count, float dt);

private:

  ulong x18_;
  rstl::reserved_vector< SAnalyzedInputData_NXTouchScreen, kSamples > mSamples;
};
CHECK_SIZEOF(CNXTouchScreenAnalysis, 0x1d8a8);
