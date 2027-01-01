#include "Kyoto/Audio/CAudioSample.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "nn/audio.hpp"

static const uint kTypeCode = 0x504d5343; // "CSMP" in the order of the file
static const uint kHeaderSize = 0x80;     // before the samples, for each channel

// The names of the two are guesses.
static inline void MakePCMHeader(nn::audio::AdpcmHeaderInfo& out, const NAxal::SPCMFormatInfo& format, uint size) {
  out.sampleCount = size / uint(format.mBitsPerSample >> 3);
  out.sampleRate = format.mSampleRate;
  out.loop = format.mLooped;
  out.loopStart = format.mLoopStart;
  out.loopEnd = format.mLoopEnd;
}

static inline void MakeHeader(nn::audio::AdpcmHeaderInfo& out, const CAudioSampleHeaderInfo& header,
                              NAxal::EDataFormat format, const uchar* data, uint size) {
  switch (format) {
  case NAxal::kDF_Adpcm:
    nn::audio::ParseAdpcmHeader(&out, data, 0x60);
    break;
  case NAxal::kDF_Pcm16:
    MakePCMHeader(out, *header.GetPCMFormat(), size);
    break;
  default:
    out = nn::audio::AdpcmHeaderInfo();
    break;
  }
}

CAudioSample::CAudioSample(const CAudioSampleHeaderInfo& header, IMappedMemory* data, int size, const CObjectTag& tag,
                           IAllocator* allocator)
: mData(data)
, mDataSize(size)
, mAllocator(allocator != nullptr ? allocator : tag.GetAllocator())
, mHeader(header)
, mNumSamples(0)
, mSampleRate(0)
, mDuration(0.f)
, mLoopStart(0)
, mLoopEnd(0)
, mLooped(false)
, mRequesterId(tag.GetRequester()) {
  const uint channels = mHeader.GetChannelInfo().mCount;
  const NAxal::EDataFormat format = mHeader.GetDataFormat();
  const uchar* const start = static_cast< const uchar* >(mData->GetAddress());
  for (uint i = 0; i < channels; ++i) {
    nn::audio::AdpcmHeaderInfo info;
    MakeHeader(info, header, format, start + i * kHeaderSize, uint(size) / channels - kHeaderSize);
    if (i == 0) {
      mNumSamples = info.sampleCount;
      mSampleRate = info.sampleRate;
      mDuration = float(info.sampleCount) / float(info.sampleRate);
      mLoopStart = info.loopStart;
      mLoopEnd = info.loopEnd;
      mLooped = info.loop;
    }
    // The renderer reads it from there.
    mData->Write(i * kHeaderSize, &info, sizeof(info));
  }
  LoadSampleDataDescriptors();
}

void CAudioSample::LoadSampleDataDescriptors() {
  const uint channels = mHeader.GetChannelInfo().mCount;
  const NAxal::EDataFormat format = mHeader.GetDataFormat();
  const uint size = mDataSize;
  const uchar* header = static_cast< const uchar* >(mData->GetAddress());
  mDescriptors.reserve(channels);
  if (channels != 0) {
    const uint channelSize = size / channels - kHeaderSize;
    const uchar* samples = header + channels * kHeaderSize;
    for (uint i = 0; i < channels; ++i) {
      const NAxal::SSampleDataDescriptor descriptor = {format, header, samples, channelSize};
      mDescriptors.push_back(descriptor);
      header += kHeaderSize;
      samples += channelSize;
    }
  }
}

CAudioSample::~CAudioSample() {
  if (mData != nullptr) {
    IAllocatorMappedMemory* mapped = nullptr;
    if (mAllocator != nullptr &&
        mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
      mapped->FreeMappedMemory(mData);
      mAllocator = nullptr;
    } else {
      CMemory::FreeMappedMemory(mData);
    }
    mData = nullptr;
    mDataSize = 0;
  }
}

const void* CAudioSample::GetSampleDataBuffer() const { return mData != nullptr ? mData->GetAddress() : nullptr; }

uint CAudioSample::GetSampleDataSize() const { return mDataSize; }

uint CAudioSample::GetNumSamples() const { return mData != nullptr ? mNumSamples : 0; }

uint CAudioSample::GetSampleRate() const { return mData != nullptr ? mSampleRate : 0; }

float CAudioSample::GetDuration() const { return mData != nullptr ? mDuration : 0.f; }

uint CAudioSample::GetSampleAtTime(float time) const {
  return mData != nullptr ? int(float(mSampleRate) * time) : 0;
}

bool CAudioSample::GetIsStreamed() const { return mHeader.GetStream() != nullptr; }

bool CAudioSample::HasLoopData() const {
  if (mHeader.GetStream() != nullptr) {
    return mHeader.GetStream()->mLooped;
  }
  return mData != nullptr && mLooped;
}

uint CAudioSample::GetLoopStart() const { return HasLoopData() ? mLoopStart : 0; }

uint CAudioSample::GetLoopEnd() const {
  if (mData == nullptr) {
    return 0;
  }
  return HasLoopData() ? mLoopEnd + 1 : mNumSamples;
}

uint CAudioSample::TypeCode() { return kTypeCode; }

uint CAudioSample::GetType() const { return kTypeCode; }

const CAudioSample* CAudioSample::CastToConstPtr(const IAudioSampleData* data) {
  return data->GetType() == kTypeCode ? static_cast< const CAudioSample* >(data) : nullptr;
}
