#include "Kyoto/Audio/CAudioMIDI.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

static const char sKeyNames[][3] = {"Cb", "Gb", "Db", "Ab", "Eb", "Bb", "F",  "C",  "G",
                                    "D",  "A",  "E",  "B",  "F#", "C#", "G#", "D#", "A#"};

CAudioMIDI::CChannelMessage::CChannelMessage(CInputStream& in)
: mTime(in.ReadUint32()), mStatus(in.ReadUint8()), mData1(in.ReadUint8()), mData2(in.ReadUint16()) {}

CAudioMIDI::CSystemCommonMessage::CSystemCommonMessage(CInputStream& in)
: mPulse(in.ReadUint32()), mStatus(in.ReadUint8()), mData(in.ReadUint16()) {}

CAudioMIDI::CMetaMessage::CMetaMessage(CInputStream& in)
: mPulse(in.ReadUint32()), mType(in.ReadUint8()), mText(in) {}

CAudioMIDI::CPerformanceMessage::CPerformanceMessage()
: mType(kT_None), mPulse(0), mPulseLength(0.f), mTimeSignature(4, 4) {}

CAudioMIDI::CPerformanceMessage::CPerformanceMessage(CInputStream& in)
: mType(EType(in.ReadUint8())), mPulse(in.ReadUint32()), mPulseLength(0.f), mTimeSignature(4, 4) {
  switch (mType) {
  case kT_PulseLength:
    mPulseLength = in.ReadReal32();
    break;
  case kT_TimeSignature:
    mTimeSignature = CTimeSignature(in);
    break;
  case kT_KeySignature:
    mKeySignature = CKeySignature(uint(in.ReadUint16()));
    break;
  default:
    break;
  }
}

CAudioMIDI::CPerformanceMessage::CPerformanceMessage(EType type, uint data)
: mType(type), mPulse(0), mPulseLength(0.f), mTimeSignature(4, 4) {
  switch (type) {
  case kT_PulseLength:
    mPulseLength = __builtin_bit_cast(float, data);
    break;
  case kT_TimeSignature:
    mTimeSignature = CTimeSignature(data);
    break;
  case kT_KeySignature:
    mKeySignature = CKeySignature(data);
    break;
  default:
    break;
  }
}

uint CAudioMIDI::CPerformanceMessage::Encode() const {
  switch (mType) {
  case kT_PulseLength:
    return __builtin_bit_cast(uint, mPulseLength);
  case kT_TimeSignature:
    return mTimeSignature.Encode();
  case kT_KeySignature:
    return mKeySignature.Encode();
  default:
    return 0;
  }
}

uint CAudioMIDI::CTimeSignature::Encode() const { return __builtin_bit_cast(uint, *this); }

uint CAudioMIDI::CKeySignature::Encode() const {
  return uint(mMinor) << 8 | uint(mDefault) << 9 | uint(mSharps + 7);
}

CAudioMIDI::CPerformanceMessage CAudioMIDI::CPerformanceMessage::FromPulseLength(float length) {
  return CPerformanceMessage(kT_PulseLength, __builtin_bit_cast(uint, length));
}

CAudioMIDI::CPerformanceMessage
CAudioMIDI::CPerformanceMessage::FromKeySignature(const CKeySignature& signature) {
  return CPerformanceMessage(kT_KeySignature, signature.Encode());
}

CAudioMIDI::CPerformanceMessage
CAudioMIDI::CPerformanceMessage::FromTimeSignature(const CTimeSignature& signature) {
  return CPerformanceMessage(kT_TimeSignature, signature.Encode());
}

CAudioMIDI::CTimeSignature::CTimeSignature(uchar beats, uchar unit)
: mBeats(beats), mUnit(unit), mClocksPerClick(96), mNotesPerQuarter(8) {}

CAudioMIDI::CTimeSignature::CTimeSignature(CInputStream& in)
: mBeats(in.ReadUint8()), mUnit(in.ReadUint8()), mClocksPerClick(in.ReadUint8()), mNotesPerQuarter(in.ReadUint8()) {
  mUnit = 1 << mUnit;
}

CAudioMIDI::CTimeSignature::CTimeSignature(uint encoded) {
  *this = __builtin_bit_cast(CTimeSignature, encoded);
}

bool CAudioMIDI::CTimeSignature::operator==(const CTimeSignature& other) const {
  return mBeats == other.mBeats && mUnit == other.mUnit && mClocksPerClick == other.mClocksPerClick &&
         mNotesPerQuarter == other.mNotesPerQuarter;
}

CAudioMIDI::CKeySignature::CKeySignature() : mDefault(true), mMinor(false), mSharps(0) {}

CAudioMIDI::CKeySignature::CKeySignature(CInputStream& in) {
  const uint encoded = in.ReadUint16();
  mDefault = (encoded >> 9) & 1;
  mMinor = (encoded >> 8) & 1;
  mSharps = encoded - 7;
}

CAudioMIDI::CKeySignature::CKeySignature(uint encoded)
: mDefault((encoded >> 9) & 1), mMinor((encoded >> 8) & 1), mSharps(encoded - 7) {}

CAudioMIDI::CKeySignature::EKey CAudioMIDI::CKeySignature::GetKey() const {
  return EKey((mMinor ? kK_A : kK_C) + mSharps);
}

bool CAudioMIDI::CKeySignature::operator==(const CKeySignature& other) const {
  return mDefault == other.mDefault && mMinor == other.mMinor && mSharps == other.mSharps;
}

const char* CAudioMIDI::CKeySignature::GetKeyName() const {
  return mDefault ? "[DEFAULT]" : GetKeyName(GetKey());
}

const char* CAudioMIDI::CKeySignature::GetKeyName(EKey key) { return sKeyNames[key]; }

CAudioMIDI::SNote::SNote() : mKey(0), mVelocity(0), mChannel(0xff), mTrack(0) {}

CAudioMIDI::SNote::SNote(const CChannelMessage& message)
: mKey(message.mData1), mVelocity(message.mData2), mChannel(message.GetChannel()), mTrack(message.GetTrack()) {}

bool CAudioMIDI::SNote::operator==(const SNote& other) const {
  return mKey == other.mKey && mChannel == other.mChannel && mTrack == other.mTrack;
}

CAudioMIDI::CFileHeader::CFileHeader(CInputStream& in)
: mFormat(in.ReadUint8()), mTimeUnit(0), mTrackCount(in.ReadUint8()), mPulsesPerBeat(96), mPulseDuration(1.f / 96.f) {
  const uchar unit = in.ReadUint8();
  if (unit == 1) {
    mTimeUnit = unit;
    mPulsesPerBeat = 1;
    mPulseDuration = in.ReadReal32();
  } else if (unit == 0) {
    mTimeUnit = 0;
    mPulsesPerBeat = in.ReadUint16();
    mPulseDuration = FastReciprocalF(float(uint(mPulsesPerBeat)));
  }
}

float CAudioMIDI::CFileHeader::GetPulseDuration(float beatDuration) const {
  switch (mTimeUnit) {
  case 0:
    return mPulseDuration * beatDuration;
  case 1:
    return mPulseDuration;
  default:
    return 0.f;
  }
}

uint CAudioMIDI::ResType() { return 'CMID'; }

// Finds for each pulse the first message that isn't before it.
template < typename Message >
static inline void IndexMessages(const rstl::vector< Message >& messages, rstl::vector< uint >& index) {
  if (messages.size() > 0) {
    index.reserve(ulong(messages.back().GetPulse() + 1));
    uint pulse = 0;
    for (uint i = 0; i < uint(messages.size()); ++i) {
      for (const uint next = messages[i].GetPulse(); pulse < next; ++pulse) {
        index.push_back(i);
      }
    }
    index.push_back(uint(messages.size()));
  } else {
    index.reserve(1);
    index.push_back(0);
  }
}

const CFactoryFnReturn FAudioMIDIFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                         IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CAudioMIDI* const object = NEW CAudioMIDI(data, size, tag);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CAudioMIDI >(object));
}

extern const SFactoryDefinition FAudioMIDIFactoryDef;
const SFactoryDefinition FAudioMIDIFactoryDef = {&FAudioMIDIFactory, 0, 'CMID'};

CAudioMIDI::CAudioMIDI(const rstl::auto_ptr< uchar >& data, int size, const CObjectTag&) : mPulseCount(0) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const ulong end = in.GetReadPosition() + form.GetSize();
  while (in.GetReadPosition() < end) {
    const CChunkDescriptor chunk(in);
    if (chunk.GetType() == CFourCC('M', 'I', 'D', 'I')) {
      mHeader = CFileHeader(in);
      mPulseCount = in.ReadUint32() + 1;
      mTrackNames.resize(ulong(long(mHeader.mTrackCount)));
      for (int i = 0; i < mHeader.mTrackCount; ++i) {
        const uchar track = in.ReadUint8();
        mTrackNames[track] = rstl::string(in);
      }
      mPerformanceMessages.push_back(in, std::integral_constant< bool, false >());
      mChannelMessages.push_back(in, std::integral_constant< bool, false >());
      mMetaMessages.push_back(in, std::integral_constant< bool, false >());
      IndexMessages(mChannelMessages, mChannelIndex);
      IndexMessages(mPerformanceMessages, mPerformanceIndex);
      IndexMessages(mMetaMessages, mMetaIndex);
    } else {
      in.SkipAhead(chunk.GetSize());
    }
  }
}

int CAudioMIDI::GetPulsesPerStep(EMIDIStepSize step) const {
  if (step == kMSS_Pulse) {
    return 1;
  }
  const int pulses = mHeader.mPulsesPerBeat >> (step - 1);
  return pulses > 1 ? pulses : 1;
}

static inline uint MessageAt(const rstl::vector< uint >& index, uint pulse) {
  return index[pulse < uint(index.size()) ? ulong(pulse) : ulong(long(index.size()) - 1)];
}

template < typename Message >
static inline rstl::memory_array< const Message > MessagesBetween(const rstl::vector< Message >& messages,
                                                                  const rstl::vector< uint >& index, uint first,
                                                                  uint last) {
  const uint from = first == 0 ? 0 : MessageAt(index, first - 1);
  const uint to = MessageAt(index, last);
  return rstl::memory_array< const Message >(messages.data() + from, long(to - from));
}

CAudioMIDI::TPerformanceMessages CAudioMIDI::GetPerformanceMessagesBetween(uint first, uint last) const {
  return MessagesBetween(mPerformanceMessages, mPerformanceIndex, first, last);
}

CAudioMIDI::TMetaMessages CAudioMIDI::GetMetaMessagesBetween(uint first, uint last) const {
  return MessagesBetween(mMetaMessages, mMetaIndex, first, last);
}

CAudioMIDI::TChannelMessages CAudioMIDI::GetChannelMessagesBetween(uint first, uint last) const {
  return MessagesBetween(mChannelMessages, mChannelIndex, first, last);
}

CAudioMIDI::~CAudioMIDI() {}
