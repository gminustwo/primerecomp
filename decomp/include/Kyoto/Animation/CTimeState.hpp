#pragma once

#include "types.h"

// Where a repeating or single stretch of time is. The names of the fields are guesses.
class CTimeState {
public:
  inline CTimeState() : mTime(0.f), mRate(0.f), mDuration(0.f), mLoopCount(0), mLooping(false) {}
  CTimeState(float rate, float duration, bool looping);
  CTimeState(float duration, float length, float per, bool looping);

  // Both keep the time within the duration; how often it started over is counted.
  void AdvancePhase(float dt);
  void Advance(float dt);

  inline float GetTime() const { return mTime; }
  inline float GetRate() const { return mRate; }
  inline float GetDuration() const { return mDuration; }
  inline int GetLoopCount() const { return mLoopCount; }
  inline bool GetLooping() const { return mLooping; }
  inline float* Time() { return &mTime; }
  inline float* Rate() { return &mRate; }
  inline bool* Looping() { return &mLooping; }

private:
  float mTime;
  float mRate;
  float mDuration;
  int mLoopCount;
  bool mLooping;
};
CHECK_SIZEOF(CTimeState, 0x14);
