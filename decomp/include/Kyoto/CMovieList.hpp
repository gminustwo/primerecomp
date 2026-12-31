#pragma once

#include "Kyoto/CMoviePlayer.hpp"
#include "Kyoto/NMovie.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CObjectId;

// Plays movies one after another. Each gets a number when it's added. The names of the fields are guesses.
class CMovieList {
public:
  CMovieList();
  ~CMovieList();

  uint Append(const CObjectId& id, int storeId, float volume, NMovie::ELoop loop);
  uint Append(const rstl::string& name, float volume, NMovie::ELoop loop);
  void Remove(uint movie);
  bool IsOver(uint movie) const;
  bool IsCurrent(uint movie) const;
  bool IsNext(uint movie) const;
  bool IsLater(uint movie) const;

  void Play();
  void Pause();
  void Skip();
  void Stop();

  // Of the movie that comes now.
  bool IsLoading() const;
  bool IsIdle() const;
  bool IsPlaying() const;
  bool IsPaused() const;
  bool IsEmpty() const;
  bool IsNearBeginning(long time) const;
  bool IsNearEnding(long time) const;
  bool HasLooping() const;
  bool HasAudio() const;
  bool HasVideo() const;

  bool IsMovieLoading(uint movie) const;
  bool IsMovieIdle(uint movie) const;
  bool IsMoviePlaying(uint movie) const;
  bool IsMoviePaused(uint movie) const;
  bool IsMovieNearBeginning(uint movie, long time) const;
  bool IsMovieNearEnding(uint movie, long time) const;
  bool DoesMovieHaveLooping(uint movie) const;
  bool DoesMovieHaveAudio(uint movie) const;
  bool DoesMovieHaveVideo(uint movie) const;

  void Update(float dt);
  void DontUpdate();
  void Render();

private:
  enum { kNoMovie = 0x7fffffff }; // the name is a guess

  struct SMovie : rstl::intrusive_list_hook< SMovie, 0, true > {
    inline SMovie(const CObjectId& id, int storeId, float volume, NMovie::ELoop loop, uint movie)
    : mPlayer(id, storeId, volume, loop), mMovie(movie), mForceComplete(NMovie::kFC_No) {}
    inline SMovie(const rstl::string& name, float volume, NMovie::ELoop loop, uint movie)
    : mPlayer(name, volume, loop), mMovie(movie), mForceComplete(NMovie::kFC_No) {}

    CMoviePlayer mPlayer;
    uint mMovie;
    NMovie::EForceComplete mForceComplete;
  };
  CHECK_SIZEOF(SMovie, 0xb0);
  typedef rstl::intrusive_list< rstl::intrusive_inheritance_hook_accessor< rstl::intrusive_list_hook< SMovie, 0, true > > >
      TMovies;

  // Each moves one movie on, and says whether it did.
  bool PumpQueues(long dt, NMovie::EForceComplete force);
  bool PumpReceived(NMovie::EForceComplete force);
  bool PumpPending(long dt, NMovie::EForceComplete force);
  bool PumpPlaying(long dt, NMovie::EForceComplete force);
  bool PumpComplete();

  SMovie* AllocMovie(const CObjectId& id, int storeId, float volume, NMovie::ELoop loop, uint movie);
  SMovie* AllocMovie(const rstl::string& name, float volume, NMovie::ELoop loop, uint movie);
  bool FreeMovie(SMovie* movie);

  // Null when it isn't there.
  SMovie* FindMovie(uint movie) const;
  SMovie* FindPlayingMovie(uint movie) const;
  SMovie* FindPendingMovie(uint movie) const;
  SMovie* FindReceivedMovie(uint movie) const;
  inline SMovie* GetFirstMovie() const;

  NMovie::CBlockAllocator mAllocator;
  // One after the other for each movie; only one at a time is pending or playing.
  TMovies mReceived;
  TMovies mPending;
  TMovies mPlaying;
  TMovies mComplete;
  bool mPlay;
  int mSkips;
  uint mNextMovie;
};
CHECK_SIZEOF(CMovieList, 0xb0);
