#include "Kyoto/NMovie_NX.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"

// The game has no names for these classes.
namespace {

class CDecoder : public NMovie::IDecoder {
public:
  CDecoder(movie::DecoderType type, movie::DecoderOutputFormat format, const NMovie::SConfig& config);
  ~CDecoder() override { mDecoder.Stop(); }

  int GetOutputSize() const override { return mOutputSize; }
  int GetOutputAlignment() const override { return mOutputAlignment; }
  NMovie::SBuffer* GetInputBuffer() override;
  void QueueInputBuffer(NMovie::SBuffer* buffer) override;
  bool Decode(NMovie::SBuffer* output) override;
  bool IsAtEnd() const override { return mAtEnd; }

private:
  static const int skMinOutputSize = 0x8000;

  movie::Decoder mDecoder;
  movie::MediaData mConfig;
  movie::DecoderEvents mEvents;
  int mOutputSize;
  int mOutputAlignment;
  rstl::vector< rstl::single_ptr< NMovie::SBuffer > > mInputBuffers;
  bool mAtEnd;
};
CHECK_SIZEOF(CDecoder, 0x60);

CDecoder::CDecoder(movie::DecoderType type, movie::DecoderOutputFormat format, const NMovie::SConfig& config)
: mDecoder(type, format, movie::kMode_1, movie::GetThreadPriority()), mConfig(config.mData), mOutputSize(0), mOutputAlignment(0), mAtEnd(false) {
  mDecoder.RegisterClientEvents(&mEvents);
  mDecoder.Configure(&mConfig);
  mDecoder.GetOutputBufferSize(&mOutputSize, &mOutputAlignment);
  if (mOutputSize < skMinOutputSize) {
    mOutputSize = skMinOutputSize;
  }
  mDecoder.Start();
}

NMovie::SBuffer* CDecoder::GetInputBuffer() {
  if (mAtEnd) {
    return nullptr;
  }
  int index = -1;
  int available = -1;
  if (mDecoder.AcquireInputBufferIndex(&index, &available) != movie::kStatus_Ok) {
    CThread::YieldCurrentThread();
    return nullptr;
  }
  mInputBuffers.reserve(rstl::max_val(index, available) + 1);
  for (int i = mInputBuffers.size(); i <= index; ++i) {
    mInputBuffers.push_back(rstl::single_ptr< NMovie::SBuffer >(new ("NA", nullptr) NMovie::SBuffer()));
  }
  NMovie::SBuffer* const buffer = mInputBuffers[index].get();
  mDecoder.GetInputBuffer(index, &buffer->mData);
  buffer->mTime = 0;
  buffer->mFlags = 0;
  buffer->mIndex = index;
  return buffer;
}

void CDecoder::QueueInputBuffer(NMovie::SBuffer* buffer) {
  mDecoder.SendInputBufferForDecode(buffer->mIndex, buffer->mData.Offset(), int(buffer->mData.Size()), buffer->mTime, buffer->mFlags);
  if ((buffer->mFlags & NMovie::SBuffer::kF_EndOfStream) != 0) {
    CThread::YieldCurrentThread();
    mAtEnd = true;
  }
}

bool CDecoder::Decode(NMovie::SBuffer* output) {
  int left = 0;
  if (mDecoder.AcquireOutputBufferIndex(&output->mIndex, &output->mTime, &output->mFlags, &left) != movie::kStatus_Ok) {
    return false;
  }
  mDecoder.GetOutputBuffer(output->mIndex, &output->mData, &output->mInfo);
  mDecoder.GetOutputFormat(&output->mFormat);
  mDecoder.ReleaseOutputBufferIndex(output->mIndex);
  return true;
}

class CAudioDecoder : public CDecoder {
public:
  inline explicit CAudioDecoder(const NMovie::SConfig& config) : CDecoder(movie::kDecoder_AudioAac, movie::kOutput_Audio, config) {}
};

class CVideoDecoder : public CDecoder {
public:
  inline explicit CVideoDecoder(const NMovie::SConfig& config) : CDecoder(movie::kDecoder_VideoAvc, movie::kOutput_Video, config) {}
};

} // namespace

rstl::single_ptr< NMovie::IDecoder > NMovie::make_audio_decoder(const SConfig& config) {
  return rstl::single_ptr< IDecoder >(new ("NA", nullptr) CAudioDecoder(config));
}

rstl::single_ptr< NMovie::IDecoder > NMovie::make_video_decoder(const SConfig& config) {
  return rstl::single_ptr< IDecoder >(new ("NA", nullptr) CVideoDecoder(config));
}
