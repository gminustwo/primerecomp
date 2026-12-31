#include "Kyoto/Audio/CRetronomeSignalData.hpp"

#include "Kyoto/Audio/CAxalSystem.hpp"

CRetronomeSignalData::~CRetronomeSignalData() {
  if (mSignal.get() != nullptr) {
    mSignal = rstl::auto_ptr< CRetronomeSignal >();
  }
}

void CRetronomeSignalData::Emit(NAxal::EEventType event, uint value) {
  // Frames there have to be between two events of a kind.
  static const uint kBeatDistance = 5;
  static const uint kHalfBeatDistance = 3;
  static const uint kQuarterBeatDistance = 2;

  const uint frame = CAxalSystem::GetRetronomeFrameCount();
  switch (event) {
  case NAxal::kET_Beat:
    if (!(mEvents & (1 << NAxal::kET_Beat)) || frame - mLastFrames[0] < kBeatDistance) {
      return;
    }
    mLastFrames[0] = frame;
    break;
  case NAxal::kET_Measure:
    if (frame - mLastFrames[1] < kBeatDistance) {
      return;
    }
    mLastFrames[1] = frame;
    break;
  case NAxal::kET_Phrase:
    if (frame - mLastFrames[2] < kBeatDistance) {
      return;
    }
    mLastFrames[2] = frame;
    break;
  case NAxal::kET_HalfBeat:
    if (!(mEvents & (1 << NAxal::kET_HalfBeat)) || frame - mLastFrames[3] < kHalfBeatDistance) {
      return;
    }
    mLastFrames[3] = frame;
    break;
  case NAxal::kET_QuarterBeat:
    if (!(mEvents & (1 << NAxal::kET_QuarterBeat)) || frame - mLastFrames[4] < kQuarterBeatDistance) {
      return;
    }
    mLastFrames[4] = frame;
    break;
  case NAxal::kET_EighthBeat:
    if (!(mEvents & (1 << NAxal::kET_EighthBeat)) || frame == mLastFrames[5]) {
      return;
    }
    mLastFrames[5] = frame;
    break;
  case NAxal::kET_Marker:
  case NAxal::kET_TempoEnd:
  case NAxal::kET_MeasureEnd:
  case NAxal::kET_PhraseEnd:
  case NAxal::kET_TempoStart:
  case NAxal::kET_MeasureStart:
  case NAxal::kET_PhraseStart:
  case NAxal::kET_TempoChange:
  case NAxal::kET_MeasureChange:
  case NAxal::kET_PhraseChange:
  case NAxal::kET_Synchronize:
    break;
  default:
    return;
  }
  mSignal->Send(event, value, mBeat);
}
