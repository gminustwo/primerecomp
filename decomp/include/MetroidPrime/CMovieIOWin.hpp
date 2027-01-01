#pragma once

#include "MetroidPrime/CIOWin.hpp"
#include "rstl/single_ptr.hpp"

class CMovieList;
class CObjectId;

// Shows the movies; everybody can ask for one. Without the window nothing is done.
class CMovieIOWin : public CIOWin {
public:
  CMovieIOWin();
  ~CMovieIOWin() override;

  static uint Append(const CObjectId& id, float volume, bool loop);
  static uint Append(const rstl::string& name, float volume, bool loop);
  static void Remove(uint movie);
  static bool IsOver(uint movie);
  static bool IsCurrent(uint movie);
  static bool IsNext(uint movie);
  static bool IsLater(uint movie);

  static void Play();
  static void Pause();
  static void Skip();
  static void Stop();

  static bool IsLoading();
  static bool IsIdle();
  static bool IsPlaying();
  static bool IsPaused();
  static bool IsEmpty();
  static bool IsNearBeginning(long time);
  static bool IsNearEnding(long time);
  static bool HasLooping();
  static bool HasAudio();
  static bool HasVideo();

  static bool IsMovieLoading(uint movie);
  static bool IsMovieIdle(uint movie);
  static bool IsMoviePlaying(uint movie);
  static bool IsMoviePaused(uint movie);
  static bool IsMovieNearBeginning(uint movie, long time);
  static bool IsMovieNearEnding(uint movie, long time);
  static bool DoesMovieHaveLooping(uint movie);
  static bool DoesMovieHaveAudio(uint movie);
  static bool DoesMovieHaveVideo(uint movie);

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                           CIOWinUtils& utils) override;
  bool DoesDrawCoverScreen(const CGameDrawState& state) const override;
  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;

  static void Validate();

private:
  static rstl::single_ptr< CMovieList > spMovieList;

  bool mUpdated; // in this frame; the name is a guess
};
CHECK_SIZEOF(CMovieIOWin, 0x28);
