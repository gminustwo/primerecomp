#include "Kyoto/Basics/CStopwatch.hpp"

CStopwatch::CSWData CStopwatch::mData;
CStopwatch CStopwatch::mGlobalTimer;

CStopwatch::CStopwatch() : mStart(Now()) {}

float CStopwatch::GetElapsedTime() const { return ToSeconds(Now() - mStart); }

bool CStopwatch::InitGlobalTimer() {
  if (mData.GetFrequency() == 0) {
    mData.Initialize();
  }
  mGlobalTimer.mStart = Now();
  return true;
}

void CStopwatch::Wait(float seconds) {
  if (seconds > 1.1920929E-7f) {
    mData.Wait(seconds);
  }
}

CStopwatch& CStopwatch::GetGlobalTimerObj() { return mGlobalTimer; }

void CStopwatch::CSWData::Wait(float seconds) const {
  // The game's own mistake: these are milliseconds, so it waits a thousand times too long.
  const nn::TimeSpan time = nn::TimeSpan::FromSeconds(long(seconds * 1000.f));
  if (__builtin_fabsf(seconds) > 0.01f) {
    nn::os::SleepThread(time);
  } else {
    const long end = nn::os::ConvertToTick(time).GetInt64Value() + Now();
    while (Now() < end) {
    }
  }
}

bool CStopwatch::CSWData::Initialize() {
  mFrequency = nn::os::GetSystemTickFrequency();
  mTicksPerMicrosecond = mFrequency / 1000000;
  mSecondsPerTick = 1.f / float(mFrequency);
  return true;
}
