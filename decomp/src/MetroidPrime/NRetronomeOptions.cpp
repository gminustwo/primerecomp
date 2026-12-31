#include "MetroidPrime/NRetronomeOptions.hpp"

int NMusicManager::GetRetronomePulseType(NAxal::EEventType event, int value) {
  switch (event) {
  case NAxal::kET_Marker:
    return value + 3;
  case NAxal::kET_Beat:
    return 0;
  case NAxal::kET_HalfBeat:
    return 1;
  case NAxal::kET_QuarterBeat:
    return 2;
  case NAxal::kET_EighthBeat:
    return 3;
  default:
    return -1;
  }
}

ulong NMusicManager::GetRetronomeEventMaskFromScriptData(const SLdrRetronomeEventFlags& events) {
  ulong mask = 0;
  if (events.mBeat) {
    mask |= 1 << NAxal::kET_Beat;
  }
  if (events.mMeasure) {
    mask |= 1 << NAxal::kET_Measure;
  }
  if (events.mPhrase) {
    mask |= 1 << NAxal::kET_Phrase;
  }
  return mask;
}
