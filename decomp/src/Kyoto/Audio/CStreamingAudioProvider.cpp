#include "Kyoto/Audio/CStreamingAudioProvider.hpp"

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "rstl/algorithm.hpp"

static const uint kHeaderSize = 0x80; // before the samples in memory, for each channel

CStreamingAudioProvider::CStreamingAudioProvider(TLockedToken< CAudioSample >& sample)
: CAudioSampleTokenProvider(sample)
, mState(kS_NotPlaying)
, mLoop(false)
, mChunk(0)
, mNextChunk(0)
, mStart(0)
, mFirstLoopEnd(0)
, mLoopLength(0)
, mReader(AllocResourceReader())
, mLoading(nullptr)
, mLoaded(nullptr)
, mPlaying(nullptr)
, mFree(nullptr) {
  const uint size = GetStream().mChunkSize;
  IAllocator* const allocator = GetAllocator();
  IAllocatorMappedMemory* mapped = nullptr;
  if (allocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    const IAllocator::EHint hint = IAllocator::EHint(0x2400 | IAllocator::kHI_Aligned);
    for (SChunkDataMemory& memory : mMemory) {
      memory.mMemory = mapped->AllocMappedMemory(size, 0x40, hint, IMappedMemory::kMT_Audio, nullptr);
    }
  }
}

CStreamingAudioProvider::~CStreamingAudioProvider() {
  if (mRequest.get() != nullptr) {
    mRequest->PostCancelRequest();
    if (!mRequest->IsComplete()) {
      mRequest->WaitUntilComplete();
    }
    mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
  }
  IAllocator* const allocator = GetAllocator();
  IAllocatorMappedMemory* mapped = nullptr;
  if (allocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    for (SChunkDataMemory& memory : mMemory) {
      if (memory.mMemory != nullptr) {
        mapped->FreeMappedMemory(memory.mMemory);
        memory.mMemory = nullptr;
      }
    }
  }
}

bool CStreamingAudioProvider::HasMoreData() const { return mLoaded != nullptr; }

bool CStreamingAudioProvider::IsSoundOver() const {
  return mState == kS_ToEnd && mNextChunk >= GetStream().mChunkCount;
}

bool CStreamingAudioProvider::IsProviderBusy() const { return mRequest.get() != nullptr && !mRequest->IsComplete(); }

uint CStreamingAudioProvider::GetWrappedSample(long sample) const {
  const long loopEnd = mFirstLoopEnd;
  if (mState == kS_Looping && sample > loopEnd) {
    sample = (sample - loopEnd) % long(ulong(mLoopLength)) + loopEnd;
  }
  return uint(sample);
}

void CStreamingAudioProvider::PlayOnVoice(CAxalVoice& voice, float startTime, bool loop) {
  mLoop = loop;
  const CAudioSample* const sample = GetAudioSample();
  mStart = sample->GetSampleAtTime(startTime);
  mFirstLoopEnd = rstl::max_val(int(mStart), 0) + sample->GetLoopStart();
  mLoopLength = sample->GetLoopEnd() - sample->GetLoopStart();
  voice.mSampleRate = sample->GetSampleRate();
  voice.mLabels = sample->GetLabels();
  voice.mEnvelope = sample->GetEnvelope();
  voice.mStartSample = mStart;
  voice.mLooping = mLoop;
  voice.mLoopStart = voice.CalculateTime(sample->GetLoopStart());
  voice.mLoopEnd = voice.CalculateTime(sample->GetLoopEnd());
  voice.mDuration = sample->GetDuration();
  voice.mStreaming = true;
  for (const NAxal::SSampleDataDescriptor& channel : sample->GetDescriptors()) {
    voice.mDecoderParameters.push_back(channel.mHeader);
  }
}

void CStreamingAudioProvider::SetPlayTime(float time) {
  const CAudioSample* const sample = GetAudioSample();
  mStart = rstl::max_val(int(sample->GetSampleAtTime(time)), 0);
  mFirstLoopEnd = mStart + sample->GetLoopStart();
  mChunk = 0;
  mNextChunk = 0;
  mState = mLoop ? kS_FirstLoop : kS_ToEnd;
  mLoaded = &mMemory[0];
  mLoading = &mMemory[1];
  mPlaying = &mMemory[2];
  mFree = nullptr;
  LoadChunkZero(mMemory[0]);
  AdvanceChunks();
}

void CStreamingAudioProvider::LoadChunkZero(SChunkDataMemory& memory) {
  const CAudioSample* const sample = GetAudioSample();
  const NAxal::SRASHeader3& stream = *sample->GetHeader().GetStream();
  const uint channels = sample->GetHeader().GetChannelInfo().mCount;
  const uchar* const data = static_cast< const uchar* >(sample->GetSampleDataBuffer());
  memory.mMemory->Write(0, data + channels * kHeaderSize, stream.mChunkSize);
  memory.mChunk = 0;
}

void CStreamingAudioProvider::AdvanceChunks() {
  const NAxal::SRASHeader3& stream = GetStream();
  switch (mState) {
  case kS_FirstLoop:
  case kS_Looping:
    if (mChunk == stream.mLoopEndChunk) {
      mState = kS_Looping;
      mNextChunk = stream.mLoopStartChunk;
    } else {
      mNextChunk = mChunk + 1;
    }
    break;
  case kS_ToEnd:
    mNextChunk = mChunk + 1;
    break;
  default:
    break;
  }
  if (!IsSoundOver()) {
    StartAsyncLoad();
  }
}

void CStreamingAudioProvider::Update() {
  CAudioSampleTokenProvider::Update();
  if (mState != kS_NotPlaying && mLoaded == nullptr && mRequest.get() != nullptr && mRequest->IsSuccessful()) {
    mLoaded = mLoading;
    mLoading = nullptr;
    mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
  }
}

void CStreamingAudioProvider::StartAsyncLoad() {
  if (mNextChunk == 0) {
    LoadChunkZero(*mLoading);
    mRequest.reset(NEW CDummyFileSystemRequest());
  } else {
    const NAxal::SRASHeader3& stream = GetStream();
    const uint offset = mNextChunk * stream.mChunkSize;
    mRequest = mReader->AsyncSeekReadPrio(mLoading->mMemory->Address(), stream.mChunkSize, IFileBase::kSO_Set,
                                          stream.mDataOffset + offset, IFileBase::kPR_Default);
    mLoading->mChunk = mNextChunk;
  }
}

uint CStreamingAudioProvider::GetCommands(NAxal::SPlayCommand* out) {
  const CAudioSample* const sample = GetAudioSample();
  const NAxal::SRASHeader3& stream = *sample->GetHeader().GetStream();
  const uint channels = sample->GetHeader().GetChannelInfo().mCount;
  mChunk = mNextChunk;
  if (mRequest.get() == nullptr && !IsSoundOver()) {
    mLoading = mFree;
    mFree = nullptr;
    AdvanceChunks();
  }
  SChunkDataMemory* const memory = mLoaded;
  mFree = mPlaying;
  mPlaying = memory;
  mLoaded = nullptr;

  const uint chunkSize = stream.mChunkSize;
  const uint chunk = memory->mChunk;
  uint start = 0;
  uint end = stream.mChunkSamples;
  bool last = false;
  switch (mState) {
  case kS_FirstLoop:
    if (chunk == 0) {
      start = stream.mFirstSample;
    }
    if (chunk == stream.mLoopEndChunk) {
      end = stream.mLoopEndSample + 1;
    }
    break;
  case kS_Looping:
    if (chunk == stream.mLoopStartChunk) {
      start = stream.mLoopStartSample;
    }
    if (chunk == stream.mLoopEndChunk) {
      end = stream.mLoopEndSample + 1;
    }
    break;
  case kS_ToEnd:
    if (chunk == 0) {
      start = stream.mFirstSample;
    }
    if (chunk == stream.mChunkCount - 1) {
      end = stream.mEndSample;
      last = true;
    }
    break;
  default:
    break;
  }

  const uchar* data = static_cast< const uchar* >(memory->mMemory->GetAddress());
  for (uint i = 0; i < channels; ++i) {
    const uint size = chunkSize / channels;
    out[i].mChannel = i;
    out[i].mData = data;
    out[i].mSize = size;
    out[i].mStart = start;
    out[i].mEnd = end;
    out[i].mLoop = false;
    out[i].mEndOfStream = last;
    out[i].mContext = nullptr; // the decoder goes on from the chunk before
    out[i].mContextSize = 0;
    data += size;
  }
  return channels;
}

void CStreamingAudioProvider::StopLooping() { mState = kS_ToEnd; }

void CStreamingAudioProvider::StopSound() {
  if (mRequest.get() != nullptr && !mRequest->IsComplete()) {
    mRequest->PostCancelRequest();
  }
  mState = kS_ToEnd;
  mNextChunk = GetStream().mChunkCount;
}
