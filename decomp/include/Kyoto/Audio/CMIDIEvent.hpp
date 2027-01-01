#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CInputBitStream;
class COutputBitStream;

// What happened to the song itself. The names are guesses.
enum ESequenceSystemEvent {
  kSSE_None = -1,
  kSSE_Loading = 0,
  kSSE_Loaded = 1,
  kSSE_Released = 2,
  kSSE_Stopped = 3,
  kSSE_Started = 4,
  kSSE_Paused = 5,
  kSSE_Rhythm = 6,
  kSSE_Looped = 7,
  kSSE_PulseLength = 8,
  kSSE_KeySignature = 9,
  kSSE_TimeSignature = 10,
  kSSE_TransitionStarted = 11, // these two are the music manager's
  kSSE_TransitionFinished = 12,
  kSSE_NoteSelected = 13,
  kSSE_NoteReleased = 14,
};

// How often something comes. The names are guesses.
enum ESequenceRhythm : int {
  kSR_Pulse,
  kSR_ThirtySecond,
  kSR_Sixteenth,
  kSR_Eighth,
  kSR_Quarter,
  kSR_Half,
  kSR_Whole,
  kSR_FirstBeat, // of a bar: it makes those who count start again
  kSR_None,
  kSR_Last,
};

// Something a playing song tells: a note, a controller, a beat.
class CMIDIEvent {
public:
  enum EType : signed char {
    kT_NoteOn,
    kT_NoteOff,
    kT_CC,
    kT_Pitch,
    kT_ProgramChange,
    kT_AfterTouch,
    kT_Pressure,
    kT_System,
    kT_None = -1,
  };
  typedef rstl::enum_bit_field< ESequenceRhythm, uint, kSR_Last > TRhythm;

  // What it is about stays unset.
  inline CMIDIEvent() : mType(kT_None), mChannel(0), mPulse(0) {}
  inline explicit CMIDIEvent(EType type) : mType(type) {}
  CMIDIEvent(EType type, uchar channel, uint pulse, uint data, float time);

  static CMIDIEvent FromNoteOn(uint pulse, const CAudioMIDI::SNote& note, float time);
  static CMIDIEvent FromNoteOff(uint pulse, const CAudioMIDI::SNote& note, float time);
  static CMIDIEvent FromCC(uint pulse, uchar channel, uchar controller, uint value, float time);
  static CMIDIEvent FromPitch(uint pulse, uchar channel, uint value, float time);
  static CMIDIEvent FromProgramChange(uint pulse, uchar channel, uchar program, float time);
  static CMIDIEvent FromAfterTouch(uint pulse, uchar channel, uchar key, uint value, float time);
  static CMIDIEvent FromPressure(uint pulse, uchar channel, uchar value, float time);
  static CMIDIEvent FromSystemEvent(uint pulse, ESequenceSystemEvent event, float time, uint data);
  static CMIDIEvent FromRhythm(uint pulse, TRhythm rhythm, float time);

  static CMIDIEvent FromChannelMessage(uint pulse, const CAudioMIDI::CChannelMessage& message, float time);

  explicit CMIDIEvent(CInputBitStream& in);
  void Put(COutputBitStream& out) const;

  ESequenceSystemEvent GetSystemEvent() const;
  TRhythm GetRhythm() const;
  CAudioMIDI::SNote GetNote() const;
  CAudioMIDI::CPerformanceMessage GetPerformance() const;
  float GetPitchWheelRange() const;

  // The game inlines these; the names are guesses.
  inline EType GetType() const { return EType(mType); }
  inline uchar GetChannel() const { return mChannel; }
  inline uint GetPulse() const { return mPulse; }
  inline uint GetSequence() const { return mPulse; } // the same: its old name
  inline uchar GetController() const { return mData >> 24; }
  inline uint GetData() const { return mData; }
  inline float GetTime() const { return mTime; }

private:
  static inline uint PackedNote(const CAudioMIDI::SNote& note) {
    return note.mKey << 24 | note.mVelocity << 16 | note.mChannel << 8 | note.mTrack;
  }

  uchar mType;
  uchar mChannel; // or the system's event
  uint mPulse;    // when it is in the song
  uint mData;
  float mTime; // in seconds from where the update that sent it began
};
CHECK_SIZEOF(CMIDIEvent, 0x10);
