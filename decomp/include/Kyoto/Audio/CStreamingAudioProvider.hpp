#pragma once

#include "Kyoto/Audio/CAudioSampleTokenProvider.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class IMappedMemory;

// For a sound of which only the beginning is in memory. It has room for three chunks: the one the renderer plays, the
// next one, and one that is being read.
class CStreamingAudioProvider : public CAudioSampleTokenProvider {
public:
  explicit CStreamingAudioProvider(TLockedToken< CAudioSample >& sample);
  ~CStreamingAudioProvider() override;
  void Update() override;
  uint GetWrappedSample(long sample) const override;
  void PlayOnVoice(CAxalVoice& voice, float startTime, bool loop) override; // always from the beginning
  void SetPlayTime(float time) override;
  bool HasMoreData() const override;
  bool IsSoundOver() const override;
  bool IsProviderBusy() const override;
  uint GetCommands(NAxal::SPlayCommand* out) override;
  void StopLooping() override;
  void StopSound() override;

private:
  // The names of the fields and values are guesses.
  struct SChunkDataMemory {
    inline SChunkDataMemory() : mMemory(nullptr), mChunk(0) {}

    IMappedMemory* mMemory;
    uint mChunk; // which one is in it
  };
  enum EState {
    kS_NotPlaying = -1,
    kS_FirstLoop, // or before it
    kS_Looping,
    kS_ToEnd,
  };

  void LoadChunkZero(SChunkDataMemory& memory); // the one that is in memory all the time
  void AdvanceChunks();
  void StartAsyncLoad();

  inline const NAxal::SRASHeader3& GetStream() const { return *GetAudioSample()->GetHeader().GetStream(); }

  EState mState;
  bool mLoop;
  uint mChunk; // the last one given to the renderer
  uint mNextChunk;
  uint mStart; // in samples; these three are only for where the sound is said to be
  uint mFirstLoopEnd;
  uint mLoopLength;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  rstl::single_ptr< IResourceReader > mReader;
  SChunkDataMemory mMemory[3];
  SChunkDataMemory* mLoading;
  SChunkDataMemory* mLoaded;
  SChunkDataMemory* mPlaying;
  SChunkDataMemory* mFree;
};
CHECK_SIZEOF(CStreamingAudioProvider, 0xa8);
