#include "Kyoto/Audio/CAudioSampleBank.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSamplerVoice.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Audio/SAudioSamplerChannelParameters.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/reserve_by_doubling.hpp"

uint CAudioSampleBank::ResType() { return 'CBNK'; }

const CFactoryFnReturn FAudioSampleBankFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                               IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CAudioSampleBank* const object = NEW CAudioSampleBank(data, size, tag, *store);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CAudioSampleBank >(object));
}

extern const SFactoryDefinition FAudioSampleBankFactoryDef;
const SFactoryDefinition FAudioSampleBankFactoryDef = {&FAudioSampleBankFactory, 0, 'CBNK'};

CAudioSampleBank::CAudioSampleBank(const rstl::auto_ptr< uchar >& data, int size, const CObjectTag& tag,
                                   IObjectStore& store)
: mPitch(0.f), mVolume(0.f), mAdjustsNotes(true) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  mPitch = in.Get< float >();
  mVolume = in.Get< float >();
  mAdjustsNotes = in.Get< bool >();
  const uint count = in.Get< uint >();
  mEntries.reserve(count);
  for (uint i = 0; i < count; ++i) {
    mEntries.emplace_back(in, tag.GetRequester(), store);
  }
}

CAudioSampleBank::CAudioSampleBank(CMemoryInStream& in, IObjectStore& store)
: mPitch(0.f), mVolume(0.f), mAdjustsNotes(true) {
  mPitch = in.Get< float >();
  mVolume = in.Get< float >();
  mAdjustsNotes = in.Get< bool >();
  const uint count = in.Get< uint >();
  mEntries.reserve(count);
  for (uint i = 0; i < count; ++i) {
    mEntries.emplace_back(in, CObjectId::Invalid(), store);
  }
}

CAudioSampleBank::~CAudioSampleBank() { mEntries.clear(); }

rstl::pair< uchar, uchar > CAudioSampleBank::GetNoteRange() const {
  if (mEntries.empty()) {
    return rstl::pair< uchar, uchar >(0, 0);
  }
  rstl::pair< uchar, uchar > range(0x7f, 0);
  for (const CAudioSampleBankEntry& entry : mEntries) {
    range.first = rstl::min_val(range.first, entry.GetFirstKey());
    range.second = rstl::max_val(range.second, entry.GetLastKey());
  }
  return range;
}

CAudioMIDI::SNote CAudioSampleBank::AdjustNote(const CAudioMIDI::SNote& note,
                                               const SAudioSamplerChannelParameters&) const {
  return mAdjustsNotes ? ForceAdjustNote(note) : note;
}

// The same tone in the octave nearest to it that has a sound.
CAudioMIDI::SNote CAudioSampleBank::ForceAdjustNote(const CAudioMIDI::SNote& note) const {
  CAudioMIDI::SNote result = note;
  const int key = note.mKey;
  signed char best = -1; // a key has seven bits
  for (const CAudioSampleBankEntry& entry : mEntries) {
    for (int k = key % 12 + entry.GetFirstKey() / 12 * 12; k <= entry.GetLastKey(); k += 12) {
      if (k >= entry.GetFirstKey()) {
        if (k == key) {
          return note;
        }
        if (__builtin_abs(k - key) < __builtin_abs(int(uchar(best)) - key)) {
          best = static_cast< signed char >(k);
        }
      }
    }
  }
  if (best >= 0) {
    result.mKey = uchar(best);
  }
  return result;
}

bool CAudioSampleBank::IsPolyphonic() const { return true; }

uint CAudioSampleBank::Play2D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
                              const SAudioSamplerChannelParameters& parameters, float volume, float startTime,
                              const CObjectId& area, uint x4, uint owner) const {
  const float channelVolume = parameters.GetChannelVolume();
  const float bankVolume = NAxal::ConvertDbToScale(mVolume + volume);
  const float time = parameters.mPortamentoStep == kP_Same ? startTime : 0.f;
  uint count = 0;
  for (const CAudioSampleBankEntry& entry : mEntries) {
    if (note.mKey > entry.GetLastKey()) {
      continue;
    }
    if (note.mKey < entry.GetFirstKey()) {
      break;
    }
    if (entry.ContainsVelocity(note)) {
      if (const CAudioSoundEffect* const sound = entry.GetSoundEffect()) {
        NAudioManager::SSoundParameters parms;
        parms.mAreaAssetId = area;
        parms.mRoutingMode = NAudioManager::ERoutingMode(0);
        parms.mOwnerId = owner;
        parms.mStartTime = time;
        parms.x24_ = channelVolume * bankVolume * entry.GetVolume(note);
        parms.x30_ = parameters.mPan;
        parms.x28_ = entry.GetPitchShift(note, mPitch + parameters.mPitchWheel);
        CAudioHandle handle = sound->Play(parms);
        if (handle.IsValid()) {
          rstl::reserve_by_doubling(voices, ulong(long(voices.size()) + 1), 1);
          voices.emplace_back(handle, note, entry, mPitch, x4, owner);
          ++count;
        }
      }
    }
  }
  return count;
}

uint CAudioSampleBank::Play3D(rstl::vector< CAudioSamplerVoice >& voices, const CAudioMIDI::SNote& note,
                              const SAudioSamplerChannelParameters& parameters, float volume, float startTime,
                              const CVector3f& position, const CObjectId& area, uint x4, uint owner) const {
  const float channelVolume = parameters.GetChannelVolume();
  const float bankVolume = NAxal::ConvertDbToScale(mVolume + volume);
  const float time = parameters.mPortamentoStep == kP_Same ? startTime : 0.f;
  uint count = 0;
  for (const CAudioSampleBankEntry& entry : mEntries) {
    if (note.mKey > entry.GetLastKey()) {
      continue;
    }
    if (note.mKey < entry.GetFirstKey()) {
      break;
    }
    if (entry.ContainsVelocity(note)) {
      if (const CAudioSoundEffect* const sound = entry.GetSoundEffect()) {
        NAudioManager::SSoundParameters parms;
        parms.mAreaAssetId = area;
        parms.mRoutingMode = NAudioManager::ERoutingMode(4);
        parms.mOwnerId = owner;
        parms.mStartTime = time;
        parms.x24_ = channelVolume * bankVolume * entry.GetVolume(note);
        parms.x28_ = entry.GetPitchShift(note, mPitch + parameters.mPitchWheel);
        parms.mTransform = CTransform4f::Translate(position);
        CAudioHandle handle = sound->Play(parms);
        if (handle.IsValid()) {
          rstl::reserve_by_doubling(voices, ulong(long(voices.size()) + 1), 1);
          voices.emplace_back(handle, note, entry, mPitch, x4, owner);
          ++count;
        }
      }
    }
  }
  return count;
}
