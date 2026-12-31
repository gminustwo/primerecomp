#pragma once

#include "types.h"

// Where something that plays is: forward or backward, once or in a loop. The names of the values are guesses.
class CTimePlaybackManager {
public:
  enum EPlaying { kP_No, kP_Yes };
  enum EDirection { kD_Backward, kD_Forward };
  enum ELoop { kL_No, kL_Yes };
  enum EResult {
    kR_None,
    kR_ReachedBeginning,
    kR_ReachedEnd,
    kR_LoopedAtEnd,
    kR_LoopedAtBeginning,
  };

  CTimePlaybackManager();
  CTimePlaybackManager(EPlaying playing, EDirection direction, ELoop loop, float minTime, float maxTime);
  ~CTimePlaybackManager();

  EResult Update(float dt);
  EResult SetTime(float time);
  float CalculateTimeForPhase(float phase) const;
  EResult SetPhase(float phase);

  // The game inlines these; the names are guesses.
  inline float GetTime() const { return mTime; }
  inline float GetMinTime() const { return mMinTime; }
  inline float GetMaxTime() const { return mMaxTime; }
  inline EDirection GetDirection() const { return EDirection(mDirection); }
  inline bool IsPlaying() const { return mPlaying; }
  inline bool IsLooping() const { return mLooping; }
  inline void ResetTime() { mTime = 0.f; }
  inline void SetMaxTime(float time) { mMaxTime = time; }
  inline void SetDirection(EDirection direction) { mDirection = direction; }
  inline void SetLooping(bool looping) { mLooping = looping; }
  inline void SetPlaying(bool playing) { mPlaying = playing; }

private:
  float mTime;
  float mMinTime;
  float mMaxTime;
  signed char mDirection : 6;
  bool mPlaying : 1;
  bool mLooping : 1;
};
CHECK_SIZEOF(CTimePlaybackManager, 0x10);
