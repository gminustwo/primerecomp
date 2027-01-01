#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CMovieReader.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/NMovie_NX.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"

// The game has no names for these classes.
namespace {

// Gives the console's library a movie from the game's files.
class CStreamReader : public movie::ClientStreamReader {
public:
  inline CStreamReader(const CObjectId& id, int storeId) : mId(id), mStoreId(storeId) {}
  inline explicit CStreamReader(const rstl::string& name) : mId(gkInvalidAssetId), mStoreId(0), mName(name) {}
  ~CStreamReader() override {}

  bool Open(const char* path, void** handle) override;
  ulong ReadAt(void* handle, long offset, void* to, ulong size) override;
  bool Close(void* handle) override;
  void GetSize(void* handle, long* size) override;

private:
  CObjectId mId;
  int mStoreId;
  rstl::string mName; // when it has no id
};
CHECK_SIZEOF(CStreamReader, 0x38);

struct STrack {
  inline STrack()
  : mType(-1), mDuration(0), mBitRate(0), mWidth(0), mHeight(0), mFrameRate(0), mChannelCount(0), mSampleRate(0) {}

  int mType; // NMovie::IExtractor::ETrackType; -1: not one that can be played
  rstl::string mName;
  long mDuration;
  int mBitRate;
  int mWidth;
  int mHeight;
  int mFrameRate;
  int mChannelCount;
  int mSampleRate;
};
CHECK_SIZEOF(STrack, 0x40);

const rstl::string skDummyFileName = rstl::string_l("DummyFileName");
const STrack skNoTrack;

class CExtractor : public NMovie::IExtractor {
public:
  template < typename... Args >
  inline explicit CExtractor(const Args&... source)
  : mReader(source...), mExtractor(movie::kContainer_Mpeg4, movie::kCacheSize_2), mInitialized(false), mLoops(0), mDuration(0) {
    mThread.Run(rstl::string_l("Movie Init Thread"), Initialize, this, CThread::kRH_Core2);
    mThread.SetPriority(CThread::kP_Normal);
  }
  ~CExtractor() override { mThread.Join(); }

  bool IsInitialized() const override { return mInitialized; }
  int GetTrackCount() const override { return mTracks.size(); }
  const NMovie::SConfig& GetTrackConfig(int track) const override { return mConfigs[uint(track)]; }
  ETrackType GetTrackType(int track) const override { return ETrackType(GetTrack(track).mType); }
  const rstl::string& GetTrackName(int track) const override { return GetTrack(track).mName; }
  long GetTrackDuration(int track) const override { return GetTrack(track).mDuration; }
  int GetTrackBitRate(int track) const override { return GetTrack(track).mBitRate; }
  int GetTrackWidth(int track) const override { return GetTrack(track).mWidth; }
  int GetTrackHeight(int track) const override { return GetTrack(track).mHeight; }
  int GetTrackFrameRate(int track) const override { return GetTrack(track).mFrameRate; }
  int GetTrackChannelCount(int track) const override { return GetTrack(track).mChannelCount; }
  int GetTrackSampleRate(int track) const override { return GetTrack(track).mSampleRate; }
  int GetSampleTrack() override;
  bool IsSampleDue(long time) override;
  void ReadSample(NMovie::SBuffer* buffer) override;
  void Advance(NMovie::ELoop loop) override;
  bool IsAtEnd() override;

private:
  static int Initialize(void* extractor);

  inline const STrack& GetTrack(int track) const {
    return uint(track) < uint(mTracks.size()) ? mTracks[track] : skNoTrack;
  }
  // Times go on when the movie starts again.
  inline long GetLoopTime() { return CExtractor::GetSampleTrack() >= 0 ? mLoops * mDuration : 0; }

  CStreamReader mReader;
  movie::Extractor mExtractor;
  CThread mThread;
  rstl::vector< NMovie::SConfig > mConfigs;
  rstl::vector< STrack > mTracks;
  bool mInitialized;
  long mLoops;
  long mDuration; // the longest track's
};
CHECK_SIZEOF(CExtractor, 0xe0);

int CExtractor::Initialize(void* extractor) {
  CExtractor& self = *static_cast< CExtractor* >(extractor);
  self.mExtractor.SetDataSource(&self.mReader, skDummyFileName.c_str());
  int count = 0;
  self.mExtractor.GetTrackCount(&count);
  self.mTracks.resize(count);
  self.mConfigs.resize(count);
  for (int i = 0; i < count; ++i) {
    STrack track;
    self.mExtractor.GetTrackConfiguration(i, &self.mConfigs[i].mData);
    movie::StringValue mime = nullptr;
    if (self.mConfigs[i].mData.FindString("mime", &mime)) {
      const rstl::string type = rstl::string_l(mime);
      const rstl::string avc = rstl::string_l("video/avc");
      const rstl::string vp8 = rstl::string_l("video/x-vnd.on2.vp8");
      const rstl::string vp9 = rstl::string_l("video/x-vnd.on2.vp9");
      const rstl::string aac = rstl::string_l("audio/mp4a-latm");
      const rstl::string vorbis = rstl::string_l("audio/vorbis");
      if (CStringExtras::CompareCaseInsensitive(avc, type) == 0) {
        track.mType = kTT_Video;
      } else if (CStringExtras::CompareCaseInsensitive(vp8, type) == 0) {
        track.mType = -1;
      } else if (CStringExtras::CompareCaseInsensitive(vp9, type) == 0) {
        track.mType = -1;
      } else if (CStringExtras::CompareCaseInsensitive(aac, type) == 0) {
        track.mType = kTT_Audio;
      } else if (CStringExtras::CompareCaseInsensitive(vorbis, type) == 0) {
        track.mType = -1;
      }
      track.mName = rstl::string_l(mime);
    }
    const movie::MediaData& data = self.mConfigs[i].mData;
    data.FindInt64("durationUs", &track.mDuration);
    data.FindInt32("bit-rate", &track.mBitRate);
    data.FindInt32("width", &track.mWidth);
    data.FindInt32("height", &track.mHeight);
    data.FindInt32("frame-rate", &track.mFrameRate);
    data.FindInt32("channel-count", &track.mChannelCount);
    data.FindInt32("sample-rate", &track.mSampleRate);
    if (track.mDuration > self.mDuration) {
      self.mDuration = track.mDuration;
    }
    self.mTracks[i] = track;
    self.mExtractor.SelectTrack(i);
  }
  self.mInitialized = true;
  return 0;
}

int CExtractor::GetSampleTrack() {
  ulong track = ulong(-1);
  mExtractor.GetTrackIndexForAvailableData(&track);
  return track < ulong(mTracks.size()) ? int(track) : -1;
}

bool CExtractor::IsSampleDue(long time) {
  long sampleTime = 0;
  if (mExtractor.GetSampleTime(&sampleTime) == movie::kStatus_EndOfStream) {
    return false;
  }
  return sampleTime + GetLoopTime() <= time;
}

void CExtractor::ReadSample(NMovie::SBuffer* buffer) {
  if (mExtractor.Read(&buffer->mData) == movie::kStatus_EndOfStream) {
    buffer->mFlags = NMovie::SBuffer::kF_EndOfStream;
  }
  mExtractor.GetSampleTime(&buffer->mTime);
  buffer->mTime += GetLoopTime();
}

void CExtractor::Advance(NMovie::ELoop loop) {
  mExtractor.Advance();
  if (loop == NMovie::kL_Yes && CExtractor::IsAtEnd()) {
    mExtractor.SeekTo(0);
    ++mLoops;
  }
}

bool CExtractor::IsAtEnd() {
  long time = 0;
  return mExtractor.GetSampleTime(&time) == movie::kStatus_EndOfStream;
}

bool CStreamReader::Open(const char*, void** handle) {
  if (mId != gkInvalidAssetId && mStoreId != 0) {
    *handle = new ("NA", nullptr) CMovieReader(mId, mStoreId);
  } else {
    *handle = new ("NA", nullptr) CMovieReader(mName);
  }
  return true;
}

ulong CStreamReader::ReadAt(void* handle, long offset, void* to, ulong size) {
  if (offset < 0 || handle == nullptr) {
    return 0;
  }
  CMovieReader* const reader = static_cast< CMovieReader* >(handle);
  const ulong fileSize = reader->GetFileSize();
  if (ulong(offset) >= fileSize) {
    return 0;
  }
  reader->Read(to, size, offset);
  return rstl::min_val(fileSize - offset, size);
}

bool CStreamReader::Close(void* handle) {
  delete static_cast< CMovieReader* >(handle);
  return true;
}

void CStreamReader::GetSize(void* handle, long* size) {
  if (handle != nullptr) {
    *size = static_cast< CMovieReader* >(handle)->GetFileSize();
  }
}

} // namespace

rstl::single_ptr< NMovie::IExtractor > NMovie::make_extractor(const CObjectId& id, int storeId) {
  return rstl::single_ptr< IExtractor >(new ("NA", nullptr) CExtractor(id, storeId));
}

rstl::single_ptr< NMovie::IExtractor > NMovie::make_extractor(const rstl::string& name) {
  return rstl::single_ptr< IExtractor >(new ("NA", nullptr) CExtractor(name));
}
