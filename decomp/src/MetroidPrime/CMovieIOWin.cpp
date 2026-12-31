#include "MetroidPrime/CMovieIOWin.hpp"

#include "Kyoto/CMovieList.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/NArchMsg.hpp"

rstl::single_ptr< CMovieList > CMovieIOWin::spMovieList;

static const uint skNoMovie = 0x7fffffff; // the name is a guess

CMovieIOWin::CMovieIOWin() : CIOWin(rstl::string_l("CMovieIOWin")), mUpdated(false) {
  spMovieList.reset(NEW CMovieList());
}

CMovieIOWin::~CMovieIOWin() { spMovieList.reset(); }

uint CMovieIOWin::Append(const CObjectId& id, float volume, bool loop) {
  if (spMovieList.get() == nullptr) {
    return skNoMovie;
  }
  const int storeId = gpResourceStore != nullptr ? gpResourceStore->GetStoreId() : 0;
  return spMovieList->Append(id, storeId, volume, NMovie::ELoop(loop));
}

uint CMovieIOWin::Append(const rstl::string& name, float volume, bool loop) {
  return spMovieList.get() != nullptr ? spMovieList->Append(name, volume, NMovie::ELoop(loop)) : skNoMovie;
}

void CMovieIOWin::Remove(uint movie) {
  if (spMovieList.get() != nullptr) {
    spMovieList->Remove(movie);
  }
}

bool CMovieIOWin::IsOver(uint movie) { return spMovieList.get() != nullptr && spMovieList->IsOver(movie); }

bool CMovieIOWin::IsCurrent(uint movie) { return spMovieList.get() != nullptr && spMovieList->IsCurrent(movie); }

bool CMovieIOWin::IsNext(uint movie) { return spMovieList.get() != nullptr && spMovieList->IsNext(movie); }

bool CMovieIOWin::IsLater(uint movie) { return spMovieList.get() != nullptr && spMovieList->IsLater(movie); }

void CMovieIOWin::Play() {
  if (spMovieList.get() != nullptr) {
    spMovieList->Play();
  }
}

void CMovieIOWin::Pause() {
  if (spMovieList.get() != nullptr) {
    spMovieList->Pause();
  }
}

void CMovieIOWin::Skip() {
  if (spMovieList.get() != nullptr) {
    spMovieList->Skip();
  }
}

void CMovieIOWin::Stop() {
  if (spMovieList.get() != nullptr) {
    spMovieList->Stop();
  }
}

bool CMovieIOWin::IsLoading() { return spMovieList.get() != nullptr && spMovieList->IsLoading(); }

bool CMovieIOWin::IsIdle() { return spMovieList.get() != nullptr && spMovieList->IsIdle(); }

bool CMovieIOWin::IsPlaying() { return spMovieList.get() != nullptr && spMovieList->IsPlaying(); }

bool CMovieIOWin::IsPaused() { return spMovieList.get() != nullptr && spMovieList->IsPaused(); }

bool CMovieIOWin::IsEmpty() { return spMovieList.get() != nullptr && spMovieList->IsEmpty(); }

bool CMovieIOWin::IsNearBeginning(long time) { return spMovieList.get() != nullptr && spMovieList->IsNearBeginning(time); }

bool CMovieIOWin::IsNearEnding(long time) { return spMovieList.get() != nullptr && spMovieList->IsNearEnding(time); }

bool CMovieIOWin::HasLooping() { return spMovieList.get() != nullptr && spMovieList->HasLooping(); }

bool CMovieIOWin::HasAudio() { return spMovieList.get() != nullptr && spMovieList->HasAudio(); }

bool CMovieIOWin::HasVideo() { return spMovieList.get() != nullptr && spMovieList->HasVideo(); }

bool CMovieIOWin::IsMovieLoading(uint movie) { return spMovieList.get() != nullptr && spMovieList->IsMovieLoading(movie); }

bool CMovieIOWin::IsMovieIdle(uint movie) { return spMovieList.get() != nullptr && spMovieList->IsMovieIdle(movie); }

bool CMovieIOWin::IsMoviePlaying(uint movie) { return spMovieList.get() != nullptr && spMovieList->IsMoviePlaying(movie); }

bool CMovieIOWin::IsMoviePaused(uint movie) { return spMovieList.get() != nullptr && spMovieList->IsMoviePaused(movie); }

bool CMovieIOWin::IsMovieNearBeginning(uint movie, long time) { return spMovieList.get() != nullptr && spMovieList->IsMovieNearBeginning(movie, time); }

bool CMovieIOWin::IsMovieNearEnding(uint movie, long time) { return spMovieList.get() != nullptr && spMovieList->IsMovieNearEnding(movie, time); }

bool CMovieIOWin::DoesMovieHaveLooping(uint movie) { return spMovieList.get() != nullptr && spMovieList->DoesMovieHaveLooping(movie); }

bool CMovieIOWin::DoesMovieHaveAudio(uint movie) { return spMovieList.get() != nullptr && spMovieList->DoesMovieHaveAudio(movie); }

bool CMovieIOWin::DoesMovieHaveVideo(uint movie) { return spMovieList.get() != nullptr && spMovieList->DoesMovieHaveVideo(movie); }

CIOWin::EMessageResult CMovieIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                              CIOWinUtils& utils) {
  switch (message.GetType()) {
  case kAM_FrameBegin:
    mUpdated = false;
    break;
  case kAM_TimerTick:
    mUpdated = true;
    if (spMovieList.get() != nullptr) {
      spMovieList->Update(NArchMsg::GetParm_TimerTick(message).mDeltaTime);
    }
    break;
  case kAM_FrontEndTimerTick:
    mUpdated = true;
    if (spMovieList.get() != nullptr) {
      spMovieList->Update(NArchMsg::GetParm_FrontEndTimerTick(message).mDeltaTime);
    }
    break;
  case kAM_FrameEnd:
    if (spMovieList.get() != nullptr && !mUpdated) {
      spMovieList->DontUpdate();
    }
    break;
  case kAM_QuitGameplay:
    return kMR_RemoveIOWin;
  default:
    break;
  }
  return CIOWin::OnMessage(message, queue, utils);
}

bool CMovieIOWin::DoesDrawCoverScreen(const CGameDrawState&) const {
  return spMovieList.get() != nullptr && (spMovieList->IsPlaying() || spMovieList->IsPaused()) && spMovieList->HasVideo();
}

bool CMovieIOWin::RequiresDraw(const CGameDrawState&) const {
  return spMovieList.get() != nullptr && (spMovieList->IsPlaying() || spMovieList->IsPaused());
}

void CMovieIOWin::Draw(const CGameDrawState&, const CIOWinUtils&) const {
  if (spMovieList.get() != nullptr) {
    spMovieList->Render();
  }
}

// Once it compared what these say.
void CMovieIOWin::Validate() {
  if (spMovieList.get() != nullptr) {
    spMovieList->IsLoading();
    spMovieList->IsIdle();
    spMovieList->IsPlaying();
    spMovieList->IsPaused();
    spMovieList->IsEmpty();
  }
}
