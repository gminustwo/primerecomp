#pragma once

#include "rstl/auto_ptr.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CObjectTag;

// How far to go at once: a pulse, a whole beat, a half, a quarter... The names are guesses.
enum EMIDIStepSize : int { kMSS_Pulse, kMSS_Beat, kMSS_HalfBeat, kMSS_QuarterBeat };

// A song as notes and controller changes, from a MIDI file.
class CAudioMIDI {
public:
  class CChannelMessage;
  class CPerformanceMessage;
  class CSystemCommonMessage;

  struct SNote {
    uchar mKey;
    uchar mVelocity;
    uchar mChannel; // from 1
    uchar mTrack;

    SNote();
    explicit SNote(const CChannelMessage& message);
    // Whether it is the same key; how hard it was hit doesn't matter.
    bool operator==(const SNote& other) const;
  };

  // A text: lyrics, a marker, a name.
  class CMetaMessage {
  public:
    // As in the MIDI standard.
    enum EType : uchar {
      kT_SequenceNumber,
      kT_Text,
      kT_Copyright,
      kT_TrackName,
      kT_InstrumentName,
      kT_Lyric,
      kT_Marker,
      kT_CuePoint,
    };

    explicit CMetaMessage(CInputStream& in);

    inline uint GetPulse() const { return mPulse; }
    inline EType GetType() const { return EType(mType); }
    inline const rstl::string& GetText() const { return mText; }

  private:
    uint mPulse;
    uchar mType;
    rstl::string mText;
  };

  // How many notes of which length make a bar.
  class CTimeSignature {
  public:
    CTimeSignature(uchar beats, uchar unit);
    explicit CTimeSignature(uint encoded);
    explicit CTimeSignature(CInputStream& in);

    uint Encode() const;
    bool operator==(const CTimeSignature& other) const;

    uchar mBeats;
    uchar mUnit;
    uchar mClocksPerClick; // of the metronome; there are 24 clocks in a quarter note
    uchar mNotesPerQuarter; // 32nd notes
  };

  class CKeySignature {
  public:
    // By the circle of fifths, from C flat to A sharp.
    enum EKey : int { kK_CFlat, kK_C = 7, kK_A = 10, kK_ASharp = 17 };

    CKeySignature();
    explicit CKeySignature(uint encoded);
    explicit CKeySignature(CInputStream& in);

    uint Encode() const;
    EKey GetKey() const;
    bool operator==(const CKeySignature& other) const;
    const char* GetKeyName() const;
    static const char* GetKeyName(EKey key);

    bool mDefault : 1;
    bool mMinor : 1;
    signed char mSharps; // flats are below 0
  };

  class CFileHeader {
  public:
    inline CFileHeader()
    : mFormat(1), mTimeUnit(0), mTrackCount(0), mPulsesPerBeat(96), mPulseDuration(1.f / 96.f) {}
    explicit CFileHeader(CInputStream& in);

    // In seconds, at that length of a beat.
    float GetPulseDuration(float beatDuration) const;

    uchar mFormat;
    uchar mTimeUnit; // 0: a part of a beat, 1: a time of its own
    int mTrackCount;
    int mPulsesPerBeat;
    float mPulseDuration;
  };

  typedef rstl::memory_array< const CPerformanceMessage > TPerformanceMessages;
  typedef rstl::memory_array< const CMetaMessage > TMetaMessages;
  typedef rstl::memory_array< const CChannelMessage > TChannelMessages;

  CAudioMIDI(const rstl::auto_ptr< uchar >& data, int size, const CObjectTag& tag);
  ~CAudioMIDI();

  static uint ResType();

  int GetPulsesPerStep(EMIDIStepSize step) const;
  // The messages from the first pulse on, up to the last and without it.
  TPerformanceMessages GetPerformanceMessagesBetween(uint first, uint last) const;
  TMetaMessages GetMetaMessagesBetween(uint first, uint last) const;
  TChannelMessages GetChannelMessagesBetween(uint first, uint last) const;

  inline const CFileHeader& GetHeader() const { return mHeader; }
  inline uint GetPulseCount() const { return mPulseCount; }
  inline const rstl::vector< CPerformanceMessage >& GetPerformanceMessages() const { return mPerformanceMessages; }
  inline const rstl::vector< CMetaMessage >& GetMetaMessages() const { return mMetaMessages; }
  inline const rstl::vector< CChannelMessage >& GetChannelMessages() const { return mChannelMessages; }

private:
  CFileHeader mHeader;
  uint mPulseCount;
  rstl::vector< rstl::string > mTrackNames;
  rstl::vector< CPerformanceMessage > mPerformanceMessages;
  rstl::vector< CMetaMessage > mMetaMessages;
  rstl::vector< CChannelMessage > mChannelMessages;
  // For each pulse the first message after it.
  rstl::vector< uint > mPerformanceIndex;
  rstl::vector< uint > mMetaIndex;
  rstl::vector< uint > mChannelIndex;
};
CHECK_SIZEOF(CAudioMIDI, 0x88);
CHECK_SIZEOF(CAudioMIDI::CMetaMessage, 0x20);
CHECK_SIZEOF(CAudioMIDI::SNote, 0x4);
CHECK_SIZEOF(CAudioMIDI::CTimeSignature, 0x4);
CHECK_SIZEOF(CAudioMIDI::CKeySignature, 0x2);
CHECK_SIZEOF(CAudioMIDI::CFileHeader, 0x10);

// One message about a channel: a key pressed, a controller moved...
class CAudioMIDI::CChannelMessage {
public:
  explicit CChannelMessage(CInputStream& in);

  inline int GetChannel() const { return (mStatus & 0xf) + 1; }
  inline uint GetPulse() const { return mTime & 0xffffff; }
  inline uchar GetTrack() const { return mTime >> 24; }

  uint mTime;    // the pulse, and in the upper eight bits the track
  uchar mStatus; // what it is in the upper four bits, the channel in the others
  uchar mData1;
  ushort mData2;
};
CHECK_SIZEOF(CAudioMIDI::CChannelMessage, 0x8);

class CAudioMIDI::CSystemCommonMessage {
public:
  explicit CSystemCommonMessage(CInputStream& in);

  uint mPulse;
  uchar mStatus;
  ushort mData;
};
CHECK_SIZEOF(CAudioMIDI::CSystemCommonMessage, 0x8);

// A change of the tempo, the time signature or the key.
class CAudioMIDI::CPerformanceMessage {
public:
  enum EType { kT_None = -1, kT_PulseLength, kT_TimeSignature, kT_KeySignature };

  CPerformanceMessage();
  CPerformanceMessage(EType type, uint data);
  explicit CPerformanceMessage(CInputStream& in);

  static CPerformanceMessage FromPulseLength(float length);
  static CPerformanceMessage FromTimeSignature(const CTimeSignature& signature);
  static CPerformanceMessage FromKeySignature(const CKeySignature& signature);

  uint Encode() const;

  inline EType GetType() const { return mType; }
  inline uint GetPulse() const { return mPulse; }
  inline float GetPulseLength() const { return mPulseLength; }
  inline const CKeySignature& GetKeySignature() const { return mKeySignature; }
  inline const CTimeSignature& GetTimeSignature() const { return mTimeSignature; }

private:
  EType mType;
  uint mPulse;
  float mPulseLength;
  CKeySignature mKeySignature;
  CTimeSignature mTimeSignature;
};
CHECK_SIZEOF(CAudioMIDI::CPerformanceMessage, 0x14);
