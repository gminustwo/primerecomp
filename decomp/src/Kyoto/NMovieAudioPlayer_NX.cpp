#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/NMovie_NX.hpp"
#include "nn/audio.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/reserved_vector.hpp"

using nn::audio::VoiceType;

// The game has no names for these classes.
namespace {

IMappedMemory* alloc_audio_memory(ulong size) {
  if (IAllocator* const pool = CAudioManager::mpAxalSystem->GetSystemPoolAllocator()) {
    IAllocatorMappedMemory* mapped = nullptr;
    if (pool->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
      return mapped->AllocMappedMemory(size, 0x40, IAllocator::EHint(IAllocator::kHI_Aligned | 0x2000), IMappedMemory::kMT_Audio, nullptr);
    }
  }
  return nullptr;
}

void free_audio_memory(IMappedMemory* memory) {
  if (IAllocator* const pool = CAudioManager::mpAxalSystem->GetSystemPoolAllocator()) {
    IAllocatorMappedMemory* mapped = nullptr;
    if (pool->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
      mapped->FreeMappedMemory(memory);
    }
  }
}

// Some of the sound in memory that the console's audio reads.
class CWave {
public:
  enum EState { kS_Free = -1, kS_Queued };

  inline CWave(const VoiceType& voice, float seconds)
  : mWave()
  , mSampleSize(GetSampleSize(voice))
  , mMinSize(ulong(seconds * (float(GetSampleSize(voice)) * float(nn::audio::GetVoiceSampleRate(&voice)))))
  , mMemory(alloc_audio_memory(rstl::max_val(mMinSize, 1ul)))
  , mState(kS_Free) {
    const uchar zero = 0;
    mMemory->Write(0, &zero, 1);
    mWave.buffer = mMemory->GetAddress();
    mWave.size = mMemory->GetSize();
    mWave.startSampleOffset = 0;
    mWave.endSampleOffset = 0;
    mWave.loop = false;
    mWave.isEndOfStream = false;
    mWave.pContext = nullptr;
    mWave.contextSize = 0;
  }
  inline ~CWave() {
    if (mMemory != nullptr) {
      free_audio_memory(mMemory);
      mMemory = nullptr;
    }
  }

  // True when there is enough to play it.
  bool Append(const void* data, ulong size, bool isLast);
  inline void Queue(VoiceType& voice) {
    if (nn::audio::AppendWaveBuffer(&voice, &mWave)) {
      mState = kS_Queued;
    }
  }
  inline bool IsFree() const { return mState == kS_Free; }
  inline void Reset() {
    mWave.endSampleOffset = 0;
    mWave.buffer = nullptr;
    mWave.size = 0;
    mState = kS_Free;
  }

private:
  static inline ulong GetSampleSize(const VoiceType& voice) { return nn::audio::GetVoiceChannelCount(&voice) * sizeof(short); }

  nn::audio::WaveBuffer mWave;
  ulong mSampleSize; // of all channels
  ulong mMinSize;
  IMappedMemory* mMemory;
  int mState;
};
CHECK_SIZEOF(CWave, 0x60);

class CAudioPlayer : public NMovie::IPlayer {
public:
  CAudioPlayer(int bufferSize, int alignment, int channels, int sampleRate, float volume, long preload);
  ~CAudioPlayer() override;

  NMovie::SBuffer* GetBuffer() override;
  void QueueBuffer(NMovie::SBuffer* buffer) override;
  bool Play(long time, long& played) override;
  void Pause() override;
  void Render() override {}
  bool IsFinished() const override { return nn::audio::GetWaveBufferCount(&mVoice) == 0; }

private:
  enum EFlush { kF_No, kF_Yes };

  // At the end of the memory it stands for.
  struct SPiece : NMovie::SBuffer, rstl::intrusive_list_hook< SPiece, 0, true > {
    inline SPiece(void* memory, ulong size) : NMovie::SBuffer(memory, size) {}
  };
  typedef rstl::intrusive_list< rstl::intrusive_inheritance_hook_accessor< rstl::intrusive_list_hook< SPiece, 0, true > > > TPieces;

  static const int skWaves = 4;

  static inline SPiece* TakeFirst(TPieces& pieces) {
    SPiece* const piece = pieces.first();
    if (piece != nullptr) {
      pieces.remove(*piece);
    }
    return piece;
  }
  inline int GetNext(int wave) const { return wave + 1 >= int(mWaves.size()) ? 0 : wave + 1; }
  inline void SetMix(int source, int output, float volume) {
    nn::audio::SetVoiceMixVolume(&mVoice, CAudioManager::mpAxalSystem->GetFinalMix(), volume, source, output);
  }
  inline void ClearMix(int channels, int outputs) {
    for (int source = 0; source < channels; ++source) {
      for (int output = 0; output < outputs; ++output) {
        SetMix(source, output, 0.f);
      }
    }
  }
  // False when it is still being played.
  inline bool Release(CWave& wave) {
    if (!wave.IsFree()) {
      if (nn::audio::GetReleasedWaveBuffer(&mVoice) == nullptr) {
        return false;
      }
      wave.Reset();
    }
    return true;
  }
  static inline void WaitForAudioFrame() {
    CAudioManager::mpAxalSystem->WaitForAudioFrame();
    CAudioManager::mpAxalSystem->UpdateAudioRenderer();
  }
  // Hands the pieces on, one of each kind. False when there was nothing to do.
  bool Update(EFlush flush, long& played);

  NMovie::CBlockAllocator mAllocator;
  TPieces mGiven;
  TPieces mQueued;
  TPieces mReady;
  TPieces mDone;
  bool mPlaying;
  bool mEnded;
  VoiceType mVoice;
  rstl::reserved_vector< CWave, skWaves > mWaves;
  int mCurrent; // the wave that is being filled
};
CHECK_SIZEOF(CAudioPlayer, 0x248);

CAudioPlayer::CAudioPlayer(int bufferSize, int alignment, int channels, int sampleRate, float volume, long preload)
: mAllocator(long(bufferSize) + sizeof(SPiece), alignment, 0, 1), mPlaying(false), mEnded(false), mVoice(), mCurrent(0) {
  nn::audio::AcquireVoiceSlot(CAudioManager::mpAxalSystem->GetRendererConfig(), &mVoice, sampleRate, channels,
                              nn::audio::SampleFormat_PcmInt16, 0, nullptr, 0);
  nn::audio::SetVoiceDestination(CAudioManager::mpAxalSystem->GetRendererConfig(), &mVoice,
                                 CAudioManager::mpAxalSystem->GetFinalMix());
  nn::audio::SetVoicePlayState(&mVoice, VoiceType::PlayState_Pause);

  volume = CAudioManager::GetVolumeCategoryVolume(NAudioManager::EVolumeCategory(0)) * volume;
  const int outputs = NAxal::GetOutputChannels();
  if (outputs == channels) {
    for (int source = 0; source < channels; ++source) {
      for (int output = 0; output < channels; ++output) {
        SetMix(source, output, source == output ? volume : 0.f);
      }
    }
  } else if (channels == 6 && outputs == 2) {
    ClearMix(6, 2);
    const float shared = volume * 0.707f;
    SetMix(0, 0, volume);
    SetMix(2, 0, shared);
    SetMix(4, 0, shared);
    SetMix(1, 1, volume);
    SetMix(2, 1, shared);
    SetMix(5, 1, shared);
  } else if (channels == 6 && outputs == 1) {
    ClearMix(6, 1);
    SetMix(0, 0, volume);
    SetMix(1, 0, volume);
    SetMix(2, 0, volume * 1.414f);
    SetMix(4, 0, volume * 0.707f);
    SetMix(5, 0, volume * 0.707f);
  } else if (channels == 2 && outputs == 6) {
    ClearMix(2, 6);
    SetMix(0, 0, volume);
    SetMix(1, 1, volume);
  } else if (channels == 2 && outputs == 1) {
    ClearMix(2, 1);
    SetMix(0, 0, volume);
    SetMix(1, 0, volume);
  } else if (channels == 1 && outputs == 6) {
    ClearMix(1, 6);
    SetMix(0, 0, volume * 0.5f);
    SetMix(0, 1, volume * 0.5f);
  } else if (channels == 1 && outputs == 2) {
    ClearMix(1, 2);
    SetMix(0, 0, volume * 0.5f);
    SetMix(0, 1, volume * 0.5f);
  } else if (outputs > 1) {
    for (int source = 0; source < channels; ++source) {
      for (int output = 0; output < outputs; ++output) {
        SetMix(source, output, output < 2 ? volume * 0.5f : 0.f);
      }
    }
  } else {
    for (int source = 0; source < channels; ++source) {
      SetMix(source, 0, volume);
    }
  }

  const float seconds = float(preload) / 3000000.f;
  for (int i = 0; i < skWaves; ++i) {
    mWaves.emplace_back(mVoice, seconds);
  }
  for (int i = GetNext(mCurrent); i != mCurrent; i = GetNext(i)) {
    mWaves[i].Queue(mVoice);
  }
}

CAudioPlayer::~CAudioPlayer() {
  long played = -1;
  while (Update(kF_Yes, played)) {
  }

  nn::audio::SetVoicePlayState(&mVoice, VoiceType::PlayState_Stop);
  for (int i = 0; i < 5 && nn::audio::GetVoicePlayState(&mVoice) != VoiceType::PlayState_Stop; ++i) {
    WaitForAudioFrame();
  }

  int wave = GetNext(mCurrent);
  do {
    for (int i = 0; i < 9 && !Release(mWaves[wave]); ++i) {
      nn::audio::FlushWaveBuffers(&mVoice);
      WaitForAudioFrame();
    }
    wave = GetNext(wave);
  } while (wave != GetNext(mCurrent));

  nn::audio::ReleaseVoiceSlot(CAudioManager::mpAxalSystem->GetRendererConfig(), &mVoice);
  for (int i = 0; i < 5 && nn::audio::IsVoiceValid(&mVoice); ++i) {
    WaitForAudioFrame();
  }
}

NMovie::SBuffer* CAudioPlayer::GetBuffer() {
  void* const block = mAllocator.Alloc();
  if (block == nullptr) {
    return nullptr;
  }
  const ulong size = mAllocator.GetBlockSize() - sizeof(SPiece);
  SPiece* const piece = ::new (static_cast< uchar* >(block) + size) SPiece(block, size);
  mGiven.push_back(*piece);
  return piece;
}

void CAudioPlayer::QueueBuffer(NMovie::SBuffer* buffer) {
  SPiece& piece = *static_cast< SPiece* >(buffer);
  mGiven.remove(piece);
  mQueued.push_back(piece);
}

bool CAudioPlayer::Play(long, long& played) {
  if (!mPlaying) {
    nn::audio::SetVoicePlayState(&mVoice, VoiceType::PlayState_Play);
    mPlaying = true;
  }
  return Update(kF_No, played);
}

void CAudioPlayer::Pause() {
  if (mPlaying) {
    nn::audio::SetVoicePlayState(&mVoice, VoiceType::PlayState_Pause);
    mPlaying = false;
  }
}

bool CAudioPlayer::Update(EFlush flush, long& played) {
  bool busy = false;
  if (SPiece* const piece = TakeFirst(mQueued)) {
    if (flush != kF_Yes && piece->mIndex >= 0 && piece->mData.Base() != nullptr && piece->mData.Size() != 0) {
      mReady.push_back(*piece);
    } else {
      mDone.push_back(*piece);
    }
    busy = true;
  }

  if (SPiece* const piece = TakeFirst(mReady)) {
    if (flush != kF_Yes && !mEnded) {
      const void* const data = piece->mData.Base();
      const ulong size = piece->mData.Size();
      if ((piece->mFlags & NMovie::SBuffer::kF_EndOfStream) != 0) {
        mWaves[mCurrent].Append(data, piece->mTime != 0 ? size : 0, true);
        mWaves[mCurrent].Queue(mVoice);
        mEnded = true;
      } else if (mWaves[mCurrent].Append(data, size, false)) {
        const int next = GetNext(mCurrent);
        if (Release(mWaves[next])) {
          mWaves[mCurrent].Queue(mVoice);
          mCurrent = next;
        }
      }
      played = piece->mTime;
    }
    mDone.push_back(*piece);
    busy = true;
  }

  if (mEnded) {
    int wave = GetNext(mCurrent);
    do {
      if (!Release(mWaves[wave])) {
        break;
      }
      wave = GetNext(wave);
    } while (wave != GetNext(mCurrent));
  }

  if (SPiece* const piece = TakeFirst(mDone)) {
    void* const block = reinterpret_cast< uchar* >(piece) - mAllocator.GetBlockSize() + sizeof(SPiece);
    piece->~SPiece();
    mAllocator.Free(block);
    busy = true;
  }
  return busy;
}

bool CWave::Append(const void* data, ulong size, bool isLast) {
  const ulong used = mSampleSize * mWave.endSampleOffset;
  const ulong total = used + size;
  if (mMemory->GetSize() < total) {
    IMappedMemory* const memory = alloc_audio_memory(total);
    memory->Write(0, mMemory->GetAddress(), used);
    free_audio_memory(mMemory);
    mMemory = memory;
  }
  mMemory->Write(used, data, size);
  mWave.buffer = mMemory->GetAddress();
  mWave.size = mMemory->GetSize();
  mWave.isEndOfStream = isLast;
  mWave.endSampleOffset = int(total / mSampleSize);
  return total >= mMinSize;
}

} // namespace

rstl::single_ptr< NMovie::IPlayer > NMovie::make_audio_player(int bufferSize, int alignment, int channels, int sampleRate, float volume,
                                                              long preload) {
  return rstl::single_ptr< IPlayer >(new ("NA", nullptr) CAudioPlayer(bufferSize, alignment, channels, sampleRate, volume, preload));
}
