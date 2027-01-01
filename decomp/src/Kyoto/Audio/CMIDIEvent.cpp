#include "Kyoto/Audio/CMIDIEvent.hpp"

#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"

CMIDIEvent::CMIDIEvent(EType type, uchar channel, uint pulse, uint data, float time)
: mType(type), mChannel(channel), mPulse(pulse), mData(data), mTime(time) {}

CMIDIEvent CMIDIEvent::FromNoteOn(uint pulse, const CAudioMIDI::SNote& note, float time) {
  return CMIDIEvent(kT_NoteOn, note.mChannel, pulse, PackedNote(note), time);
}

CMIDIEvent CMIDIEvent::FromNoteOff(uint pulse, const CAudioMIDI::SNote& note, float time) {
  return CMIDIEvent(kT_NoteOff, note.mChannel, pulse, PackedNote(note), time);
}

CMIDIEvent CMIDIEvent::FromCC(uint pulse, uchar channel, uchar controller, uint value, float time) {
  return CMIDIEvent(kT_CC, channel, pulse, controller << 24 | value, time);
}

CMIDIEvent CMIDIEvent::FromPitch(uint pulse, uchar channel, uint value, float time) {
  return CMIDIEvent(kT_Pitch, channel, pulse, value, time);
}

CMIDIEvent CMIDIEvent::FromProgramChange(uint pulse, uchar channel, uchar program, float time) {
  return CMIDIEvent(kT_ProgramChange, channel, pulse, program, time);
}

CMIDIEvent CMIDIEvent::FromAfterTouch(uint pulse, uchar channel, uchar key, uint value, float time) {
  return CMIDIEvent(kT_AfterTouch, channel, pulse, key << 24 | (value & 0xffffff), time);
}

CMIDIEvent CMIDIEvent::FromPressure(uint pulse, uchar channel, uchar value, float time) {
  return CMIDIEvent(kT_Pressure, channel, pulse, value, time);
}

CMIDIEvent CMIDIEvent::FromSystemEvent(uint pulse, ESequenceSystemEvent event, float time, uint data) {
  return CMIDIEvent(kT_System, event, pulse, data, time);
}

CMIDIEvent CMIDIEvent::FromRhythm(uint pulse, TRhythm rhythm, float time) {
  return CMIDIEvent(kT_System, kSSE_Rhythm, pulse, rhythm.GetBits(), time);
}

ESequenceSystemEvent CMIDIEvent::GetSystemEvent() const {
  return mType == kT_System ? ESequenceSystemEvent(mChannel) : kSSE_None;
}

CMIDIEvent::TRhythm CMIDIEvent::GetRhythm() const {
  return mType == kT_System && mChannel == kSSE_Rhythm ? TRhythm(mData) : TRhythm();
}

CAudioMIDI::SNote CMIDIEvent::GetNote() const {
  CAudioMIDI::SNote note;
  note.mKey = mData >> 24;
  note.mVelocity = mData >> 16;
  note.mChannel = mData >> 8;
  note.mTrack = mData;
  return note;
}

// -1 to 1.
float CMIDIEvent::GetPitchWheelRange() const {
  return float(int(mData - 0x2000)) * (1.f / 8192.f);
}

CMIDIEvent CMIDIEvent::FromChannelMessage(uint pulse, const CAudioMIDI::CChannelMessage& message, float time) {
  switch (message.mStatus >> 4) {
  case 0x8:
    return FromNoteOff(pulse, CAudioMIDI::SNote(message), time);
  case 0x9:
    return FromNoteOn(pulse, CAudioMIDI::SNote(message), time);
  case 0xa:
    return FromAfterTouch(pulse, message.GetChannel(), message.mData1, uchar(message.mData2), time);
  case 0xb:
    return FromCC(pulse, message.GetChannel(), message.mData1, uchar(message.mData2), time);
  case 0xc:
    return FromProgramChange(pulse, message.GetChannel(), uchar(message.mData2), time);
  case 0xd:
    return FromPressure(pulse, message.GetChannel(), uchar(message.mData2), time);
  case 0xe:
    return FromPitch(pulse, message.GetChannel(), message.mData2, time);
  default:
    return CMIDIEvent();
  }
}

CMIDIEvent::CMIDIEvent(CInputBitStream& in)
: mType(EType(in.ReadBits(4))), mChannel(in.ReadBits(8)), mPulse(in.ReadBits(24)), mData(in.ReadBits(14)) {}

void CMIDIEvent::Put(COutputBitStream& out) const {
  out.WriteBits(GetType(), 4);
  out.WriteBits(mChannel, 8);
  out.WriteBits(mPulse, 24);
  out.WriteBits(mData, 14);
}

CAudioMIDI::CPerformanceMessage CMIDIEvent::GetPerformance() const {
  if (mType == kT_System) {
    switch (mChannel) {
    case kSSE_PulseLength:
      return CAudioMIDI::CPerformanceMessage(CAudioMIDI::CPerformanceMessage::kT_PulseLength, mData);
    case kSSE_TimeSignature:
      return CAudioMIDI::CPerformanceMessage(CAudioMIDI::CPerformanceMessage::kT_TimeSignature, mData);
    case kSSE_KeySignature:
      return CAudioMIDI::CPerformanceMessage(CAudioMIDI::CPerformanceMessage::kT_KeySignature, mData);
    default:
      break;
    }
  }
  return CAudioMIDI::CPerformanceMessage();
}
