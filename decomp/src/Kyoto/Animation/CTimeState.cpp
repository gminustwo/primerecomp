#include "Kyoto/Animation/CTimeState.hpp"

#include "Kyoto/Animation/CTimeMath.hpp"

CTimeState::CTimeState(float rate, float duration, bool looping)
: mTime(0.f), mRate(rate), mDuration(duration), mLoopCount(0), mLooping(looping) {}

CTimeState::CTimeState(float duration, float length, float per, bool looping)
: mTime(0.f), mRate(length / per * duration), mDuration(length), mLoopCount(0), mLooping(looping) {}

void CTimeState::AdvancePhase(float dt) {
  mTime += mRate * dt;
  if (__builtin_fabsf(mTime - mDuration) < 0.00001f) {
    mTime = mDuration;
  } else if (mTime < mDuration) {
    return;
  }
  if (!mLooping) {
    mTime = mDuration;
    return;
  }
  const float passes = mTime / mDuration;
  const float whole = __builtin_floorf(passes);
  mLoopCount += int(whole);
  mTime = CTimeMath::Round(mDuration * (passes - whole));
  if (__builtin_fabsf(mTime - mDuration) < 0.00001f) {
    mTime = 0.f;
  }
}

void CTimeState::Advance(float dt) {
  mTime = CTimeMath::Round(mTime + mRate * dt);
  if (mTime < mDuration) {
    return;
  }
  if (!mLooping) {
    mTime = mDuration;
    return;
  }
  const float passes = mTime / mDuration;
  const float whole = __builtin_floorf(passes);
  mLoopCount += int(whole);
  mTime = CTimeMath::Round(mDuration * (passes - whole));
  if (__builtin_fabsf(mTime - mDuration) < 0.00001f) {
    mTime = 0.f;
  }
}
