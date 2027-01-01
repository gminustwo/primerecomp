#pragma once

#include "Kyoto/Audio/CAudioSampleTokenProvider.hpp"
#include "types.h"

// For a sound that is in memory as a whole. The renderer gets it in up to three parts: to the loop, the loop, and what
// comes after it.
class CAudioSampleProvider : public CAudioSampleTokenProvider {
public:
  explicit CAudioSampleProvider(TLockedToken< CAudioSample >& sample);
  ~CAudioSampleProvider() override;
  uint GetWrappedSample(long sample) const override;
  void PlayOnVoice(CAxalVoice& voice, float startTime, bool loop) override;
  void SetPlayTime(float time) override;
  bool HasMoreData() const override;
  bool IsSoundOver() const override;
  bool IsProviderBusy() const override;
  uint GetCommands(NAxal::SPlayCommand* out) override;
  void StopLooping() override;
  void StopSound() override;

private:
  // Which part is next. The names are guesses.
  enum EPart : int {
    kP_None,
    kP_ToLoop,     // from mStart
    kP_RestOfLoop, // from mStart
    kP_Loop,
    kP_AfterLoop,
    kP_ToEnd, // from mStart
    kP_Over,
  };

  EPart mNextPart;
  bool mRepeatsLoop; // gives the loop again and again instead of telling the renderer to; never set
  bool mLoop;
  uint mStart; // in samples
};
CHECK_SIZEOF(CAudioSampleProvider, 0x30);
