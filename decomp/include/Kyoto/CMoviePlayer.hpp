#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/NMovie.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

// Plays one movie. The times are microseconds; the names of the fields are guesses.
class CMoviePlayer {
public:
  CMoviePlayer(const CObjectId& id, int storeId, float volume, NMovie::ELoop loop);
  CMoviePlayer(const rstl::string& name, float volume, NMovie::ELoop loop);
  ~CMoviePlayer();

  void Load();
  void Play();
  void Pause();
  void Stop();
  bool IsLoading() const;
  bool IsIdle() const;
  bool IsPlaying() const;
  bool IsPaused() const;
  bool IsNearBeginning(long time) const;
  bool IsNearEnding(long time) const;
  bool HasLooping() const;
  bool HasAudio() const;
  bool HasVideo() const;
  void Update(long dt);
  void DontUpdate();
  void Render();
  bool IsAudioFinished() const;
  bool IsVideoFinished() const;

private:
  enum EState { kS_Stopped = -1, kS_Preloading, kS_Loading, kS_Ready, kS_Playing, kS_Paused }; // the names are guesses

  void SwitchState(EState state);
  // Whether there is more to do.
  bool ContinuePreloading(long dt);
  bool ContinueLoading(long dt);
  bool ContinuePlaying(long dt);
  long CalcPresentationEpsilon(long dt) const;
  bool PumpExtractor(long time);
  bool PumpAudioDecoder();
  bool PumpVideoDecoder();
  bool PumpAudioPlayer(long time, long& played);
  bool PumpVideoPlayer(long time);
  NMovie::IDecoder* GetDecoder(NMovie::IExtractor::ETrackType type);

  CObjectId mId;
  int mStoreId;
  rstl::string mName; // for a file of its own
  float mVolume;
  NMovie::ELoop mLoop;
  EState mState;
  long mLoadEnd; // that much is there before it plays
  long mLoaded;
  long mEnd;
  long mTime;
  long mHalfFrame; // 0 or less: not known
  bool mPlay;
  rstl::single_ptr< NMovie::IExtractor > mExtractor;
  rstl::single_ptr< NMovie::IDecoder > mAudioDecoder;
  rstl::single_ptr< NMovie::IPlayer > mAudioPlayer;
  rstl::single_ptr< NMovie::IDecoder > mVideoDecoder;
  rstl::single_ptr< NMovie::IPlayer > mVideoPlayer;
};
CHECK_SIZEOF(CMoviePlayer, 0x98);
