#include "Kyoto/Audio/CSamplerVoiceBank.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioSampleBank.hpp"
#include "Kyoto/Audio/CAudioSamplerVoice.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

uint CSamplerVoiceBank::ResType() { return 'VBNK'; }

const CFactoryFnReturn FSamplerVoiceBankFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                IObjectStore* store) {
  CSamplerVoiceBank* const object = NEW CSamplerVoiceBank(data, size, tag, store);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CSamplerVoiceBank >(object));
}

extern const SFactoryDefinition FSamplerVoiceBankFactoryDef;
const SFactoryDefinition FSamplerVoiceBankFactoryDef = {&FSamplerVoiceBankFactory, 0, 'VBNK'};

CSamplerVoiceBank::CSamplerVoiceBank(const rstl::auto_ptr< uchar >& data, int size, const CObjectTag& tag,
                                     IObjectStore* store)
: mVolume(0.f) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  Initialize(in, tag.GetRequester(), store);
}

CSamplerVoiceBank::CSamplerVoiceBank(CMemoryInStream& in, IObjectStore* store) : mVolume(0.f) {
  Initialize(in, CObjectId::Invalid(), store);
}

void CSamplerVoiceBank::Initialize(CMemoryInStream& in, CObjectId requester, IObjectStore* store) {
  mVolume = in.Get< float >();
  const uint count = in.Get< uint >();
  mEntries.clear();
  mEntries.reserve(count * 2);
  for (uint i = 0; i < count; ++i) {
    mEntries.emplace_back(in, requester, store);
  }
  // What plays without portamento plays with any, too.
  const CSamplerVoiceBankEntry* const end = mEntries.data() + mEntries.size();
  for (const CSamplerVoiceBankEntry* it = mEntries.data(); it != end; ++it) {
    if (it->GetPortamento() == kP_None) {
      mEntries.push_back(*it);
      mEntries.back().SetPortamento(CSamplerVoiceBankEntry::kAnyPortamento);
    }
  }
}

CSamplerVoiceBank::~CSamplerVoiceBank() { mEntries.clear(); }

bool CSamplerVoiceBank::IsPolyphonic() const { return false; }

void CSamplerVoiceBank::PostPlayCondition(rstl::vector< CAudioSamplerVoice >& voices,
                                          const SAudioSamplerChannelParameters& parameters, uint count,
                                          const CSamplerVoiceBankEntry& entry) const {
  for (int i = int(voices.size() - count); i < voices.size(); ++i) {
    CAudioSamplerVoice& voice = voices[i];
    if (parameters.mPortamentoStep != kP_None) {
      voice.Handle().SetFadeInTime(entry.GetFadeInTime(), entry.GetFadeInCurve());
    }
    voice.SetFadeOut(entry.GetFadeOutTime(), entry.GetFadeOutCurve());
  }
}

uint CSamplerVoiceBank::Play2D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
                               const SAudioSamplerChannelParameters& parameters, float volume, float startTime,
                               const CObjectId& area, uint x4, uint owner) const {
  for (const CSamplerVoiceBankEntry& entry : mEntries) {
    if (entry.MatchParameters(parameters)) {
      if (const CAudioSampleBank* const bank = entry.GetSampleBank()) {
        const uint count = bank->Play2D(voices, note, parameters, mVolume + volume, entry.GetStartTime() + startTime,
                                        area, x4, owner);
        if (count != 0) {
          PostPlayCondition(voices, parameters, count, entry);
          return count;
        }
      }
    }
  }
  return 0;
}

uint CSamplerVoiceBank::Play3D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
                               const SAudioSamplerChannelParameters& parameters, float volume, float startTime,
                               const CVector3f& position, const CObjectId& area, uint x4, uint owner) const {
  for (const CSamplerVoiceBankEntry& entry : mEntries) {
    if (entry.MatchParameters(parameters)) {
      if (const CAudioSampleBank* const bank = entry.GetSampleBank()) {
        const uint count = bank->Play3D(voices, note, parameters, mVolume + volume, entry.GetStartTime() + startTime,
                                        position, area, x4, owner);
        if (count != 0) {
          PostPlayCondition(voices, parameters, count, entry);
          return count;
        }
      }
    }
  }
  return 0;
}

CAudioMIDI::SNote CSamplerVoiceBank::AdjustNote(const CAudioMIDI::SNote& note,
                                                const SAudioSamplerChannelParameters& parameters) const {
  for (const CSamplerVoiceBankEntry& entry : mEntries) {
    if (entry.MatchParameters(parameters)) {
      const CAudioSampleBank* const bank = entry.GetSampleBank();
      if (bank != nullptr && bank->AdjustsNotes()) {
        return bank->AdjustNote(note, parameters);
      }
    }
  }
  return note;
}

inline void CSamplerVoiceBankEntry::AddRange(int controller, uchar first, uchar last) {
  if (first != 0 || last < 127) {
    mRanges.emplace_back(controller, first, last);
  }
}

static inline uchar PortamentoOf(uchar mode, int step) {
  switch (mode) {
  case 0:
    return kP_None;
  case 2:
    return kP_Same;
  default:
    return step <= -12  ? kP_OctaveDown
           : step <= -5 ? kP_LeapDown
           : step <= -2 ? kP_StepDown
           : step >= 12 ? kP_OctaveUp
           : step >= 5  ? kP_LeapUp
           : step >= 2  ? kP_StepUp
                        : kP_None;
  }
}

CSamplerVoiceBankEntry::CSamplerVoiceBankEntry(CInputStream& in, CObjectId requester, IObjectStore* store)
: mPortamento(kP_None), mFadeInTime(0.f), mFadeInCurve(0.f), mFadeOutTime(0.f), mFadeOutCurve(0.f), mStartTime(0.f) {
  const CObjectId id(in);
  mBank = TCachedToken< CAudioSampleBank >(
      store->GetObj(CObjectTag(CAudioSampleBank::ResType(), id, requester, nullptr)));
  const uchar firstModWheel = in.Get< uchar >();
  const uchar lastModWheel = in.Get< uchar >();
  const uchar firstExpression = in.Get< uchar >();
  const uchar lastExpression = in.Get< uchar >();
  mFadeInTime = in.Get< float >();
  mFadeInCurve = in.Get< float >();
  mFadeOutTime = in.Get< float >();
  mFadeOutCurve = in.Get< float >();
  const uchar firstBreath = in.Get< uchar >();
  const uchar lastBreath = in.Get< uchar >();
  const uchar firstPurpose2 = in.Get< uchar >();
  const uchar lastPurpose2 = in.Get< uchar >();
  const uchar firstPurpose1 = in.Get< uchar >();
  const uchar lastPurpose1 = in.Get< uchar >();
  const uchar mode = in.Get< uchar >();
  mStartTime = in.Get< float >();
  const int step = in.Get< int >();
  // Four values the game doesn't use.
  in.Get< uchar >();
  in.Get< uchar >();
  in.Get< uchar >();
  in.Get< uint >();
  mPortamento = PortamentoOf(mode, step);
  AddRange(kCM_ModWheel, firstModWheel, lastModWheel);
  AddRange(kCM_Expression, firstExpression, lastExpression);
  AddRange(17, firstPurpose2, lastPurpose2);
  AddRange(2, firstBreath, lastBreath);
  AddRange(16, firstPurpose1, lastPurpose1);
  mBank->Lock();
  mBank->TryCache();
}

CSamplerVoiceBankEntry::CSamplerVoiceBankEntry()
: mFadeInTime(0.075f), mFadeInCurve(-0.3f), mFadeOutTime(0.075f), mFadeOutCurve(-0.3f), mStartTime(250.f) {}

CAudioSampleBank* CSamplerVoiceBankEntry::GetSampleBank() const {
  if (!mBank.valid()) {
    return nullptr;
  }
  return const_cast< TCachedToken< CAudioSampleBank >& >(*mBank).TryCache();
}

bool CSamplerVoiceBankEntry::MatchParameters(const SAudioSamplerChannelParameters& parameters) const {
  if (mPortamento != kAnyPortamento && mPortamento != parameters.mPortamentoStep) {
    return false;
  }
  for (const SControllerRange& range : mRanges) {
    const uchar value = parameters.mControllers[range.mController];
    if (value < range.mFirst || value > range.mLast) {
      return false;
    }
  }
  return true;
}
