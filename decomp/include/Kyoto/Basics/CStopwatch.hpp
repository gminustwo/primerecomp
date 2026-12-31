#pragma once

#include "nn/os.hpp"
#include "types.h"

class CStopwatch {
public:
  // How fast the console's clock counts. The names of the fields are guesses.
  class CSWData {
  public:
    bool Initialize();
    void Wait(float seconds) const;

    inline long GetFrequency() const { return mFrequency; }
    inline long GetTicksPerMicrosecond() const { return mTicksPerMicrosecond; }
    inline float GetSecondsPerTick() const { return mSecondsPerTick; }

  private:
    long mFrequency;
    long mTicksPerMicrosecond;
    float mSecondsPerTick;
  };

  CStopwatch();
  inline explicit CStopwatch(long start) : mStart(start) {} // the game inlines it

  float GetElapsedTime() const;
  // Inlined; the name is the older games'.
  inline void Reset() {
    if (mData.GetFrequency() == 0) {
      mData.Initialize();
    }
    mStart = Now();
  }

  static bool InitGlobalTimer();
  static CStopwatch& GetGlobalTimerObj();
  static void Wait(float seconds);

  // The game inlines these; the names are guesses.
  inline long GetStart() const { return mStart; }
  static inline long Now() { return nn::os::GetSystemTick().GetInt64Value(); }
  static inline float ToSeconds(long ticks) { return mData.GetSecondsPerTick() * float(ticks); }
  static inline long ToMicroseconds(long ticks) { return ticks / mData.GetTicksPerMicrosecond(); }
  static inline long GetGlobalMicroseconds() { return ToMicroseconds(Now() - mGlobalTimer.mStart); }
  static inline float GetGlobalTime() { return ToSeconds(Now() - mGlobalTimer.mStart); }

private:
  long mStart;

  static CSWData mData;
  static CStopwatch mGlobalTimer;
};
