#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "types.h"

// The controllers of a MIDI channel by their numbers. Only those the sampler knows.
enum EControllerMessage : int {
  kCM_ModWheel = 1,
  kCM_Muted = 3, // no such controller in the MIDI standard
  kCM_Volume = 7,
  kCM_Pan = 10,
  kCM_Expression = 11,
  kCM_SurroundPan = 19,
  kCM_Sustain = 64,
  kCM_Portamento = 65,
  kCM_PortamentoControl = 84,
  kCM_AllSoundOff = 120,
  kCM_ResetControllers = 121,
  kCM_AllNotesOff = 123,
  kCM_MonoMode = 126,
  kCM_PolyMode = 127,
};

// How far a note is from the one before it. The names are guesses.
enum EPortamento : uchar {
  kP_None,
  kP_StepUp,
  kP_LeapUp,
  kP_OctaveUp,
  kP_StepDown,
  kP_LeapDown,
  kP_OctaveDown,
  kP_Same,
};

// What the sampler knows about one of its channels.
struct SAudioSamplerChannelParameters {
  float mVolume;
  float mPan;
  float mSurroundPan;
  float mPitchWheel;
  int mNoteCount;
  bool mSustain : 1;
  bool mMuted : 1;
  bool mPortamento : 1;
  bool mPortamentoControl : 1; // for the next note only
  bool mMono : 1;
  bool mMonoByDefault : 1; // what a reset gives back
  EPortamento mPortamentoStep;
  uchar mControllers[128];
  uchar mNoteControllers[128]; // as they were when the last note began
  CAudioMIDI::SNote mLastNote;

  SAudioSamplerChannelParameters();

  float GetChannelVolume() const;
  void Reset();
  void ComputePortamento(const CAudioMIDI::SNote& note);
  bool CanPortamento() const;
  void RecordNoteOn(const CAudioMIDI::SNote& note);
  void RecordNoteOff(const CAudioMIDI::SNote& note);
  void RecordControllerChange(EControllerMessage controller, uint value);
};
CHECK_SIZEOF(SAudioSamplerChannelParameters, 0x11c);
CHECK_OFFSETOF(SAudioSamplerChannelParameters, mPortamentoStep, 0x15);
CHECK_OFFSETOF(SAudioSamplerChannelParameters, mLastNote, 0x116);
