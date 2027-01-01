#include "Kyoto/CMovieList.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Reprimed.hpp"

CMovieList::CMovieList() : mAllocator(sizeof(SMovie), 1, 0, 1), mPlay(false), mSkips(0), mNextMovie(0) {}

CMovieList::~CMovieList() {
  while (PumpQueues(0, NMovie::kFC_Yes)) {
  }
}

bool CMovieList::PumpQueues(long dt, NMovie::EForceComplete force) {
  const bool received = PumpReceived(force);
  const bool pending = PumpPending(dt, force);
  const bool playing = PumpPlaying(dt, force);
  const bool complete = PumpComplete();
  return received || pending || playing || complete;
}

uint CMovieList::Append(const CObjectId& id, int storeId, float volume, NMovie::ELoop loop) {
  const uint number = mNextMovie++;
  SMovie* const movie = AllocMovie(id, storeId, volume, loop, number);
  if (movie == nullptr) {
    return kNoMovie;
  }
  mReceived.push_back(*movie);
  return number;
}

CMovieList::SMovie* CMovieList::AllocMovie(const CObjectId& id, int storeId, float volume, NMovie::ELoop loop, uint movie) {
  void* const memory = mAllocator.Alloc();
  return memory != nullptr ? ::new (memory) SMovie(id, storeId, volume, loop, movie) : nullptr;
}

uint CMovieList::Append(const rstl::string& name, float volume, NMovie::ELoop loop) {
  const uint number = mNextMovie++;
  SMovie* const movie = AllocMovie(name, volume, loop, number);
  if (movie == nullptr) {
    return kNoMovie;
  }
  mReceived.push_back(*movie);
  return number;
}

CMovieList::SMovie* CMovieList::AllocMovie(const rstl::string& name, float volume, NMovie::ELoop loop, uint movie) {
  void* const memory = mAllocator.Alloc();
  return memory != nullptr ? ::new (memory) SMovie(name, volume, loop, movie) : nullptr;
}

void CMovieList::Remove(uint movie) {
  SMovie* const found = FindMovie(movie);
  if (found != nullptr) {
    found->mForceComplete = NMovie::kFC_Yes;
  }
}

CMovieList::SMovie* CMovieList::FindMovie(uint movie) const {
  SMovie* found = FindPlayingMovie(movie);
  if (found == nullptr) {
    found = FindPendingMovie(movie);
  }
  return found != nullptr ? found : FindReceivedMovie(movie);
}

bool CMovieList::IsOver(uint movie) const { return FindMovie(movie) == nullptr; }

bool CMovieList::IsCurrent(uint movie) const { return FindPlayingMovie(movie) != nullptr; }

CMovieList::SMovie* CMovieList::FindPlayingMovie(uint movie) const {
  SMovie* const first = mPlaying.first();
  return first != nullptr && first->mMovie == movie ? first : nullptr;
}

bool CMovieList::IsNext(uint movie) const { return FindPendingMovie(movie) != nullptr; }

CMovieList::SMovie* CMovieList::FindPendingMovie(uint movie) const {
  SMovie* const first = mPending.first();
  return first != nullptr && first->mMovie == movie ? first : nullptr;
}

bool CMovieList::IsLater(uint movie) const { return FindReceivedMovie(movie) != nullptr; }

CMovieList::SMovie* CMovieList::FindReceivedMovie(uint movie) const {
  SMovie* found = mReceived.first();
  if (found != nullptr && movie < found->mMovie) {
    return nullptr; // the numbers only grow
  }
  while (found != nullptr && found->mMovie != movie) {
    found = TMovies::next(*found);
  }
  return found;
}

void CMovieList::Play() {
  mPlay = true;
  if (!mPlaying.empty()) {
    mPlaying.first()->mPlayer.Play();
  }
}

void CMovieList::Pause() {
  mPlay = false;
  if (!mPlaying.empty()) {
    mPlaying.first()->mPlayer.Pause();
  }
}

void CMovieList::Skip() { ++mSkips; }

void CMovieList::Stop() {
  mPlay = false;
  mSkips = 0;
  if (!mPlaying.empty()) {
    mPlaying.first()->mPlayer.Stop();
  }
  while (PumpQueues(0, NMovie::kFC_Yes)) {
  }
}

bool CMovieList::IsLoading() const {
  if (!mPlaying.empty()) {
    return false;
  }
  return !mPending.empty() ? mPending.first()->mPlayer.IsLoading() : !mReceived.empty();
}

bool CMovieList::IsIdle() const {
  return mPlaying.empty() && !mPending.empty() && mPending.first()->mPlayer.IsIdle() && !mPlay;
}

bool CMovieList::IsPlaying() const {
  const bool playing = !mPlaying.empty() && mPlaying.first()->mPlayer.IsPlaying();
  const bool starting = !mPending.empty() && mPending.first()->mPlayer.IsIdle() && mPlay;
  return playing || starting;
}

bool CMovieList::IsPaused() const { return !mPlaying.empty() && mPlaying.first()->mPlayer.IsPaused(); }

bool CMovieList::IsEmpty() const { return mReceived.empty() && mPending.empty() && mPlaying.empty(); }

bool CMovieList::IsNearBeginning(long time) const {
  return !mPlaying.empty() ? mPlaying.first()->mPlayer.IsNearBeginning(time) : !mPending.empty() || !mReceived.empty();
}

bool CMovieList::IsNearEnding(long time) const {
  return !mPlaying.empty() ? mPlaying.first()->mPlayer.IsNearEnding(time) : mPending.empty() && mReceived.empty();
}

inline CMovieList::SMovie* CMovieList::GetFirstMovie() const {
  if (!mPlaying.empty()) {
    return mPlaying.first();
  }
  return !mPending.empty() ? mPending.first() : mReceived.first();
}

bool CMovieList::HasLooping() const {
  const SMovie* const movie = GetFirstMovie();
  return movie != nullptr && movie->mPlayer.HasLooping();
}

bool CMovieList::HasAudio() const {
  const SMovie* const movie = GetFirstMovie();
  return movie != nullptr && movie->mPlayer.HasAudio();
}

bool CMovieList::HasVideo() const {
  const SMovie* const movie = GetFirstMovie();
  return movie != nullptr && movie->mPlayer.HasVideo();
}

bool CMovieList::IsMovieLoading(uint movie) const {
  const SMovie* const found = movie != kNoMovie ? FindMovie(movie) : nullptr;
  return found != nullptr && found->mPlayer.IsLoading();
}

bool CMovieList::IsMovieIdle(uint movie) const {
  const SMovie* const found = movie != kNoMovie ? FindMovie(movie) : nullptr;
  return found != nullptr && found->mPlayer.IsIdle();
}

bool CMovieList::IsMoviePlaying(uint movie) const {
  const SMovie* const found = movie != kNoMovie ? FindMovie(movie) : nullptr;
  return found != nullptr && found->mPlayer.IsPlaying();
}

bool CMovieList::IsMoviePaused(uint movie) const {
  const SMovie* const found = movie != kNoMovie ? FindMovie(movie) : nullptr;
  return found != nullptr && found->mPlayer.IsPaused();
}

bool CMovieList::IsMovieNearBeginning(uint movie, long time) const {
  const SMovie* const found = movie != kNoMovie ? FindMovie(movie) : nullptr;
  return found != nullptr && found->mPlayer.IsNearBeginning(time);
}

bool CMovieList::IsMovieNearEnding(uint movie, long time) const {
  if (movie == kNoMovie) {
    return false;
  }
  const SMovie* const found = FindMovie(movie);
  return found == nullptr || found->mPlayer.IsNearEnding(time);
}

bool CMovieList::DoesMovieHaveLooping(uint movie) const {
  const SMovie* const found = movie != kNoMovie ? FindMovie(movie) : nullptr;
  return found != nullptr && found->mPlayer.HasLooping();
}

bool CMovieList::DoesMovieHaveAudio(uint movie) const {
  const SMovie* const found = movie != kNoMovie ? FindMovie(movie) : nullptr;
  return found != nullptr && found->mPlayer.HasAudio();
}

bool CMovieList::DoesMovieHaveVideo(uint movie) const {
  const SMovie* const found = movie != kNoMovie ? FindMovie(movie) : nullptr;
  return found != nullptr && found->mPlayer.HasVideo();
}

void CMovieList::Update(float dt) {
#ifdef REPRIMED
  reprimed_movie_time(dt);
#endif
  const long microseconds = long(__builtin_floor(double(dt) * 1000000.0 + 0.5));
  while (PumpQueues(microseconds, NMovie::kFC_No)) {
  }
}

void CMovieList::DontUpdate() {
  if (!mPlaying.empty()) {
    mPlaying.first()->mPlayer.DontUpdate();
  }
}

void CMovieList::Render() {
  if (!mPlaying.empty()) {
    mPlaying.first()->mPlayer.Render();
  }
}

bool CMovieList::PumpReceived(NMovie::EForceComplete force) {
  if (mReceived.empty()) {
    return false;
  }
  SMovie& movie = *mReceived.first();
  mReceived.remove(movie);
  if (force == NMovie::kFC_Yes || movie.mForceComplete == NMovie::kFC_Yes) {
    mComplete.push_back(movie);
    return true;
  }
  if (!mPending.empty()) {
    mReceived.push_front(movie);
    return false;
  }
  movie.mPlayer.Load();
  mPending.push_back(movie);
  return true;
}

bool CMovieList::PumpPending(long dt, NMovie::EForceComplete force) {
  if (mPending.empty()) {
    return false;
  }
  SMovie& movie = *mPending.first();
  mPending.remove(movie);
  if (force == NMovie::kFC_Yes || movie.mForceComplete == NMovie::kFC_Yes) {
    mComplete.push_back(movie);
    return true;
  }
  movie.mPlayer.Update(dt);
  if (movie.mPlayer.IsLoading() || !mPlaying.empty() || !mPlay) {
    mPending.push_front(movie);
    return false;
  }
  movie.mPlayer.Play();
  mPlaying.push_back(movie);
  return true;
}

bool CMovieList::PumpPlaying(long dt, NMovie::EForceComplete force) {
  if (mPlaying.empty()) {
    return false;
  }
  SMovie& movie = *mPlaying.first();
  mPlaying.remove(movie);
  if (mSkips != 0) {
    --mSkips;
  } else if (force != NMovie::kFC_Yes && movie.mForceComplete != NMovie::kFC_Yes) {
    movie.mPlayer.Update(dt);
    if (movie.mPlayer.IsPlaying() || movie.mPlayer.IsPaused()) {
      mPlaying.push_front(movie);
      return false;
    }
  }
  mComplete.push_back(movie);
  return true;
}

bool CMovieList::PumpComplete() {
  if (mComplete.empty()) {
    return false;
  }
  SMovie& movie = *mComplete.first();
  mComplete.remove(movie);
  FreeMovie(&movie);
  return true;
}

bool CMovieList::FreeMovie(SMovie* movie) {
  if (movie == nullptr) {
    return false;
  }
  movie->~SMovie();
  return mAllocator.Free(movie);
}
