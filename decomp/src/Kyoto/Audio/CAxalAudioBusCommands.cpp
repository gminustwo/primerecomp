#include "Kyoto/Audio/CAxalAudioBusCommands.hpp"

#include "Kyoto/Audio/CAxalSystem.hpp"
#include "Kyoto/Audio/CAxalVoice.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/algorithm.hpp"

static const int kNumCommands = 32;

static inline bool IsNear(float a, float b) { return __builtin_fabsf(a - b) < 0.00001f; }
static inline bool IsNearZero(float v) { return __builtin_fabsf(v) < 0.00001f; }

CAxalAudioBusCommands::CAxalAudioBusCommands() : mCommands(kNumCommands) {}

CAxalAudioBusCommands::~CAxalAudioBusCommands() {}

void CAxalAudioBusCommands::RegisterHierarchyBits(const NAxal::TAudioBusses& busses) { mBusses = busses; }

void CAxalAudioBusCommands::UnregisterHierarchyBits() { mBusses.clear(); }

void CAxalAudioBusCommands::Update(float dt, CAxalSystem& system) {
  for (rstl::optional_object< SActiveCommand >& slot : mCommands) {
    if (!slot.valid()) {
      continue;
    }
    SActiveCommand& command = *slot;
    const float last = command.mFade;
    float fade;
    if (command.mActive) {
      fade = 1.f;
      if (last < 1.f && command.mCommand.mFadeInTime > 0.f) {
        fade = CMath::NeonMin(last + dt * FastReciprocalF(command.mCommand.mFadeInTime), 1.f);
      }
    } else {
      if (IsNearZero(last)) {
        slot.clear();
        continue;
      }
      fade = 0.f;
      if (last > 0.f && command.mCommand.mFadeOutTime > 0.f) {
        fade = CMath::NeonMax(last - dt * FastReciprocalF(command.mCommand.mFadeOutTime), 0.f);
      }
    }
    if (fade != last) {
      command.mFade = fade;
      mChangedBusses |= command.mBusses;
    }
    if (IsNearZero(last) && !IsNearZero(command.mFade) && command.mCommand.mVoiceEffect != uint(-1)) {
      system.MarkVoiceEffectAsChanged(command.mCommand.mVoiceEffect);
    }
  }
}

bool CAxalAudioBusCommands::AddCommand(uint id, const NAxal::TAudioBusses& busses,
                                       const NAxal::SAudioBusCommand& command, const CGuid& bus,
                                       const CGuid& owner) {
  NAxal::TAudioBusses known = command.mBusses;
  known &= mBusses;
  if (!(known == command.mBusses) || !busses.any() || command.IsNothing()) {
    return false;
  }

  // Before the first that matters less, best into a gap in front of it.
  TCommands::iterator free = mCommands.end();
  TCommands::iterator at = mCommands.begin();
  bool last = true;
  for (; at != mCommands.end(); ++at) {
    if (!at->valid()) {
      free = at;
      continue;
    }
    const uint priority = (*at)->mCommand.mPriority;
    if (command.mPriority == priority ? free != mCommands.end() : priority <= command.mPriority) {
      last = false;
      break;
    }
    free = mCommands.end();
  }

  if (free == mCommands.end()) {
    if (at != mCommands.begin()) {
      // Move those before it up, if there is a gap further on.
      TCommands::iterator gap = at - 1;
      while (gap != mCommands.begin() && gap->valid()) {
        --gap;
      }
      if (!gap->valid()) {
        for (; gap + 1 != at; ++gap) {
          *gap = gap[1];
        }
        free = gap;
      }
    }
    if (free == mCommands.end() && !last) {
      // Or the others down.
      TCommands::iterator gap = at + 1;
      for (; gap != mCommands.end(); ++gap) {
        if (!gap->valid()) {
          break;
        }
      }
      if (gap == mCommands.end()) {
        return false;
      }
      for (; gap != at; --gap) {
        *gap = gap[-1];
      }
      free = at;
    }
    if (free == mCommands.end()) {
      return false;
    }
  }
  free->emplace(command, busses, id);
  return true;
}

bool CAxalAudioBusCommands::RemoveCommand(uint id) {
  for (TCommands::iterator it = mCommands.end(); it != mCommands.begin();) {
    --it;
    if (it->valid() && (*it)->mActive && (*it)->mId == id) {
      (*it)->mActive = false;
      return true;
    }
  }
  return false;
}

bool CAxalAudioBusCommands::SalvageCommand(uint id) {
  for (TCommands::iterator it = mCommands.end(); it != mCommands.begin();) {
    --it;
    if (it->valid() && !(*it)->mActive && (*it)->mId == id) {
      (*it)->mActive = true;
      return true;
    }
  }
  return false;
}

const CAxalAudioBusCommands::SActiveCommand* CAxalAudioBusCommands::GetCommandForId(uint id) const {
  for (const rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid() && command->mId == id) {
      return &*command;
    }
  }
  return nullptr;
}

CAxalAudioBusCommands::SActiveCommand* CAxalAudioBusCommands::CommandForId(uint id) {
  for (rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid() && command->mId == id) {
      mChangedBusses |= command->mBusses;
      return &*command;
    }
  }
  return nullptr;
}

void CAxalAudioBusCommands::GetAudioBusVolume(uchar bus, float& volume, float& separateVolume) const {
  float sum = 0.f;
  float separateSum = 0.f;
  for (const rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid() && command->mBusses.test(bus)) {
      const float faded = command->mCommand.mVolume * command->mFade;
      if (command->mCommand.mSeparateVolume) {
        separateSum += faded;
      } else {
        sum += faded;
      }
    }
  }
  volume = sum;
  separateVolume = separateSum;
}

bool CAxalAudioBusCommands::GetAudioBusMute(uchar bus) const {
  for (const rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid() && command->mBusses.test(bus) && command->mCommand.mMute) {
      return true;
    }
  }
  return false;
}

float CAxalAudioBusCommands::GetAudioBusPitchRatio(uchar bus) const {
  float pitch = 1.f;
  for (const rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid() && command->mBusses.test(bus)) {
      pitch *= (command->mCommand.mPitch - 1.f) * command->mFade + 1.f;
    }
  }
  return pitch;
}

bool CAxalAudioBusCommands::MergeAudioBusFilters(uchar bus,
                                                 rstl::reserved_vector< NAxal::SFilterSettings, 4 >& bank) const {
  rstl::reserved_vector< NAxal::SFilterSettings, 4 > shared;
  for (const rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid() && command->mBusses.test(bus) && command->mFade > 0.f) {
      if (command->mCommand.mFilter.mType != NAxal::kFT_None) {
        NAxal::MergeFilterIntoBank(
            bank, command->mCommand.mFilter.ComputeFade(command->mFade, NAxal::GetSampleRate()));
      }
      if (command->mCommand.mSharedFilter.mType != NAxal::kFT_None) {
        NAxal::MergeFilterIntoBank(
            shared, command->mCommand.mSharedFilter.ComputeFade(command->mFade, NAxal::GetSampleRate()));
      }
    }
  }
  return NAxal::MergeFilterBankIntoBank(bank, shared);
}

float CAxalAudioBusCommands::GetVoiceEffectUsage(uint effect, uchar bus) const {
  if (bus == 0) {
    return 0.f;
  }
  float usage = 0.f;
  for (const rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid() && command->mCommand.mVoiceEffect == effect && command->mBusses.test(bus)) {
      usage = rstl::max_val(command->mFade, usage);
      if (IsNear(usage, 1.f)) {
        return 1.f;
      }
    }
  }
  return usage;
}

rstl::optional_object< CAxalAcousticFade > CAxalAudioBusCommands::GetAcousticEffectFade(uint effect,
                                                                                        uchar bus) const {
  float wet = -96.f;
  float dry = 0.f;
  bool found = false;
  for (const rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid() && command->mCommand.mAcousticEffect == effect && command->mBusses.test(bus)) {
      wet = CMath::FastMax(wet, NAxal::LogFadeDb(command->mCommand.mWet, command->mFade));
      dry = CMath::FastMin(dry, NAxal::LogFadeRelativeDb(command->mCommand.mDry, command->mFade));
      found = true;
    }
  }
  if (!found) {
    return rstl::optional_object< CAxalAcousticFade >();
  }
  return CAxalAcousticFade(effect, wet, dry);
}

void CAxalAudioBusCommands::ClearAllCommands() {
  for (rstl::optional_object< SActiveCommand >& command : mCommands) {
    if (command.valid()) {
      if (command->mFade > 0.f) {
        mChangedBusses |= command->mBusses;
      }
      command.clear();
    }
  }
}
