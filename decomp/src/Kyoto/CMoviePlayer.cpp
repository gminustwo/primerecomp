#include "Kyoto/CMoviePlayer.hpp"

#include "Kyoto/CMovieLoader.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"
#include "Reprimed.hpp"

CMoviePlayer::CMoviePlayer(const CObjectId& id, int storeId, float volume, NMovie::ELoop loop)
: mId(id)
, mStoreId(storeId)
, mVolume(volume)
, mLoop(loop)
, mState(kS_Stopped)
, mLoadEnd(0)
, mLoaded(0)
, mEnd(0)
, mTime(0)
, mHalfFrame(0)
, mPlay(false) {}

CMoviePlayer::CMoviePlayer(const rstl::string& name, float volume, NMovie::ELoop loop)
: mId(gkInvalidAssetId)
, mStoreId(0)
, mName(name)
, mVolume(volume)
, mLoop(loop)
, mState(kS_Stopped)
, mLoadEnd(0)
, mLoaded(0)
, mEnd(0)
, mTime(0)
, mHalfFrame(0)
, mPlay(false) {}

void CMoviePlayer::Load() {
  mLoadEnd = 100000;
  mLoaded = 0;
  mEnd = mLoop != NMovie::kL_No ? 0x7fffffffffffffff : 5000000;
  mTime = 0;
  mHalfFrame = -1;
  mExtractor.reset();
  mAudioDecoder.reset();
  mAudioPlayer.reset();
  mVideoDecoder.reset();
  mVideoPlayer.reset();
  if (mId != gkInvalidAssetId && mStoreId != 0) {
    mExtractor = NMovie::make_extractor(mId, mStoreId);
  } else if (!mName.empty()) {
    mExtractor = NMovie::make_extractor(mName);
  }
  SwitchState(kS_Preloading);
}

void CMoviePlayer::SwitchState(EState state) { mState = state; }

void CMoviePlayer::Play() { mPlay = true; }

void CMoviePlayer::Pause() {
  mPlay = false;
  if (mState == kS_Playing) {
    DontUpdate();
    SwitchState(mTime > 0 ? kS_Paused : kS_Ready);
  }
}

void CMoviePlayer::Stop() {
  mPlay = false;
  DontUpdate();
  mLoaded = mLoadEnd;
  mTime = mEnd;
  SwitchState(kS_Stopped);
}

bool CMoviePlayer::IsLoading() const { return mState == kS_Preloading || mState == kS_Loading; }

bool CMoviePlayer::IsIdle() const { return mState == kS_Ready && !mPlay; }

bool CMoviePlayer::IsPlaying() const {
  return mState == kS_Playing || ((mState == kS_Ready || mState == kS_Paused) && mPlay);
}

bool CMoviePlayer::IsPaused() const { return mState == kS_Paused && !mPlay; }

bool CMoviePlayer::IsNearBeginning(long time) const { return mTime <= time; }

bool CMoviePlayer::IsNearEnding(long time) const { return mTime >= mEnd - time; }

bool CMoviePlayer::HasLooping() const { return mLoop == NMovie::kL_Yes; }

bool CMoviePlayer::HasAudio() const { return mAudioPlayer.get() != nullptr; }

bool CMoviePlayer::HasVideo() const { return mVideoPlayer.get() != nullptr; }

void CMoviePlayer::Update(long dt) {
  switch (mState) {
  case kS_Preloading:
    if (!ContinuePreloading(dt)) {
      SwitchState(kS_Loading);
    }
    break;
  case kS_Loading:
    if (!ContinueLoading(dt)) {
      SwitchState(kS_Ready);
    }
    break;
  case kS_Ready:
  case kS_Paused:
    if (mPlay) {
      SwitchState(kS_Playing);
    }
    break;
  case kS_Playing:
    if (!ContinuePlaying(dt)) {
      SwitchState(kS_Stopped);
    }
    break;
  default:
    break;
  }
}

bool CMoviePlayer::ContinuePreloading(long) {
  if (mExtractor.get() == nullptr) {
    return false;
  }
  if (!mExtractor->IsInitialized()) {
    return true;
  }
  const int count = mExtractor->GetTrackCount();
  long duration = 0;
  int channels = 0;
  int sampleRate = 0;
  int frameRate = 0;
  for (int i = 0; i < count; ++i) {
    switch (mExtractor->GetTrackType(i)) {
    case NMovie::IExtractor::kTT_Audio:
      mAudioDecoder = NMovie::make_audio_decoder(mExtractor->GetTrackConfig(i));
      break;
    case NMovie::IExtractor::kTT_Video:
      mVideoDecoder = NMovie::make_video_decoder(mExtractor->GetTrackConfig(i));
      break;
    default:
      break;
    }
    duration = rstl::max_val(duration, mExtractor->GetTrackDuration(i));
    channels = rstl::max_val(channels, mExtractor->GetTrackChannelCount(i));
    sampleRate = rstl::max_val(sampleRate, mExtractor->GetTrackSampleRate(i));
    frameRate = rstl::max_val(frameRate, mExtractor->GetTrackFrameRate(i));
  }
  if (mAudioDecoder.get() != nullptr) {
    const int size = mAudioDecoder->GetOutputSize();
    const int alignment = mAudioDecoder->GetOutputAlignment();
    mAudioPlayer = NMovie::make_audio_player(size, alignment, channels, sampleRate, mVolume, mLoadEnd);
  }
  if (mVideoDecoder.get() != nullptr) {
    const int size = mVideoDecoder->GetOutputSize();
    const int alignment = mVideoDecoder->GetOutputAlignment();
    mVideoPlayer = NMovie::make_video_player(size, alignment, frameRate);
  }
  if (duration != 0 && mLoop == NMovie::kL_No) {
    mEnd = duration;
  }
  if (frameRate != 0) {
    mHalfFrame = 500000 / frameRate;
  }
  return false;
}

bool CMoviePlayer::ContinueLoading(long dt) {
  const long epsilon = CalcPresentationEpsilon(dt);
  mLoaded += dt;
  while (PumpExtractor(mLoaded + epsilon)) {
  }
  while (PumpAudioDecoder()) {
  }
  while (PumpVideoDecoder()) {
  }
  return mLoaded < mLoadEnd;
}

bool CMoviePlayer::ContinuePlaying(long dt) {
  const long epsilon = CalcPresentationEpsilon(dt);
  mTime += dt;
  while (PumpExtractor(mLoaded + epsilon + mTime)) {
  }
  long played = -1;
  while (PumpAudioDecoder()) {
  }
  while (PumpAudioPlayer(mTime + epsilon, played)) {
  }
  while (PumpVideoDecoder()) {
  }
  while (PumpVideoPlayer(played)) {
  }
  return mTime < mEnd;
}

void CMoviePlayer::DontUpdate() {
  if (mAudioPlayer.get() != nullptr) {
    mAudioPlayer->Pause();
  }
  if (mVideoPlayer.get() != nullptr) {
    mVideoPlayer->Pause();
  }
}

void CMoviePlayer::Render() {
  if (mAudioPlayer.get() != nullptr) {
    mAudioPlayer->Render();
  }
  if (mVideoPlayer.get() != nullptr) {
    mVideoPlayer->Render();
  }
}

long CMoviePlayer::CalcPresentationEpsilon(long dt) const {
  const long half = dt >> 1;
  return mHalfFrame > 0 && mHalfFrame <= half ? mHalfFrame : half;
}

bool CMoviePlayer::PumpExtractor(long time) {
  if (mExtractor.get() == nullptr) {
    return false;
  }
  if (mExtractor->IsSampleDue(time)) {
    NMovie::IDecoder* const decoder = GetDecoder(mExtractor->GetTrackType(mExtractor->GetSampleTrack()));
    NMovie::SBuffer* const buffer = decoder != nullptr ? decoder->GetInputBuffer() : nullptr;
    if (buffer != nullptr) {
      mExtractor->ReadSample(buffer);
#ifdef REPRIMED
      reprimed_movie_player(this);
#endif
      decoder->QueueInputBuffer(buffer);
    }
    if (decoder == nullptr || buffer != nullptr) {
      mExtractor->Advance(mLoop);
      return true;
    }
  }
  if (mExtractor->IsAtEnd()) {
    // Every decoder has to hear of it.
    const int count = mExtractor->GetTrackCount();
    for (int i = 0; i < count; ++i) {
      NMovie::IDecoder* const decoder = GetDecoder(mExtractor->GetTrackType(i));
      if (decoder != nullptr) {
        NMovie::SBuffer* const buffer = decoder->GetInputBuffer();
        if (buffer != nullptr) {
          mExtractor->ReadSample(buffer);
          decoder->QueueInputBuffer(buffer);
        }
      }
    }
  }
  return false;
}

static inline bool pump_decoder(const rstl::single_ptr< NMovie::IDecoder >& decoder,
                                const rstl::single_ptr< NMovie::IPlayer >& player) {
  if (decoder.get() == nullptr || player.get() == nullptr) {
    return false;
  }
  NMovie::SBuffer* const buffer = player->GetBuffer();
  if (buffer == nullptr) {
    return false;
  }
  const bool decoded = decoder->Decode(buffer);
  player->QueueBuffer(buffer);
  return decoded;
}

bool CMoviePlayer::PumpAudioDecoder() { return pump_decoder(mAudioDecoder, mAudioPlayer); }

bool CMoviePlayer::PumpVideoDecoder() { return pump_decoder(mVideoDecoder, mVideoPlayer); }

bool CMoviePlayer::PumpAudioPlayer(long time, long& played) {
  if (mAudioPlayer.get() != nullptr && mAudioPlayer->Play(time, played)) {
    return true;
  }
  played = time;
  return false;
}

bool CMoviePlayer::PumpVideoPlayer(long time) {
  long played = -1;
  return mVideoPlayer.get() != nullptr && mVideoPlayer->Play(time, played);
}

NMovie::IDecoder* CMoviePlayer::GetDecoder(NMovie::IExtractor::ETrackType type) {
  switch (type) {
  case NMovie::IExtractor::kTT_Audio:
    return mAudioDecoder.get();
  case NMovie::IExtractor::kTT_Video:
    return mVideoDecoder.get();
  default:
    return nullptr;
  }
}

bool CMoviePlayer::IsAudioFinished() const { return mAudioPlayer.get() == nullptr || mAudioPlayer->IsFinished(); }

bool CMoviePlayer::IsVideoFinished() const { return mVideoPlayer.get() == nullptr || mVideoPlayer->IsFinished(); }

CMovieLoader::CMovieLoader() {}

CMovieLoader::~CMovieLoader() {}

CFactoryFnReturn CMovieLoader::LoadObject(const CObjectTag& tag, IResourceReader&, IObjectStore* store,
                                          rstl::optional_object< float >) {
  CMoviePlayer* const movie = NEW CMoviePlayer(tag.GetId(), store->GetStoreId(), 1.0f, NMovie::kL_No);
  return CFactoryFnReturn(rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CMoviePlayer >(movie)));
}

bool CMovieLoader::UnloadObject(IObj* object, rstl::optional_object< float >) {
  delete object;
  return true;
}

CMoviePlayer::~CMoviePlayer() {}
