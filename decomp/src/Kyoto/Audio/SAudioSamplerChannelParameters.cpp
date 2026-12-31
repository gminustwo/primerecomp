#include "Kyoto/Audio/SAudioSamplerChannelParameters.hpp"

#include "Kyoto/Audio/NAxal.hpp"
#include "rstl/algorithm.hpp"

SAudioSamplerChannelParameters::SAudioSamplerChannelParameters()
: mVolume(1.f)
, mPan(0.f)
, mSurroundPan(0.f)
, mPitchWheel(0.f)
, mNoteCount(0)
, mSustain(false)
, mMuted(false)
, mPortamento(false)
, mPortamentoControl(false)
, mMono(false)
, mMonoByDefault(false)
, mPortamentoStep(kP_None)
, mControllers()
, mNoteControllers() {
  mControllers[kCM_Expression] = 127;
}

float SAudioSamplerChannelParameters::GetChannelVolume() const { return mVolume; }

void SAudioSamplerChannelParameters::Reset() {
  mVolume = 1.f;
  mPan = 0.f;
  mSurroundPan = 0.f;
  mPitchWheel = 0.f;
  mNoteCount = 0;
  mPortamentoStep = kP_None;
  mSustain = false;
  mMuted = false;
  mPortamento = false;
  mPortamentoControl = false;
  mMono = mMonoByDefault;
  mLastNote = CAudioMIDI::SNote();
  __builtin_memset(mControllers, 0, sizeof(mControllers));
  __builtin_memset(mNoteControllers, 0, sizeof(mNoteControllers));
  mControllers[kCM_Expression] = 127;
}

void SAudioSamplerChannelParameters::ComputePortamento(const CAudioMIDI::SNote& note) {
  const int step = int(note.mKey) - int(mLastNote.mKey);
  if (step >= 12) {
    mPortamentoStep = kP_OctaveUp;
  } else if (step >= 5) {
    mPortamentoStep = kP_LeapUp;
  } else if (step >= 2) {
    mPortamentoStep = kP_StepUp;
  } else if (step <= -12) {
    mPortamentoStep = kP_OctaveDown;
  } else if (step <= -5) {
    mPortamentoStep = kP_LeapDown;
  } else if (step <= -2) {
    mPortamentoStep = kP_StepDown;
  } else {
    mPortamentoStep = kP_Same;
  }
}

bool SAudioSamplerChannelParameters::CanPortamento() const { return mLastNote.mChannel != 0xff; }

void SAudioSamplerChannelParameters::RecordNoteOn(const CAudioMIDI::SNote& note) {
  if (CanPortamento() && (mPortamento || mPortamentoControl)) {
    ComputePortamento(note);
  } else {
    mPortamentoStep = kP_None;
  }
  mPortamentoControl = false;
  mLastNote = note;
  __builtin_memcpy(mNoteControllers, mControllers, sizeof(mNoteControllers));
  ++mNoteCount;
}

void SAudioSamplerChannelParameters::RecordNoteOff(const CAudioMIDI::SNote&) {
  mNoteCount = rstl::max_val(mNoteCount - 1, 0);
}

void SAudioSamplerChannelParameters::RecordControllerChange(EControllerMessage controller, uint value) {
  const uchar scale = value < 127 ? value : 127;
  mControllers[controller] = scale;
  switch (controller) {
  case kCM_Muted:
    mMuted = value > 63;
    break;
  case kCM_Volume:
    mVolume = NAxal::ConvertMIDICCToScale(scale);
    break;
  case kCM_Pan:
    mPan = float(value) / 127.f * 2.f + -1.f;
    break;
  case kCM_SurroundPan:
    mSurroundPan = float(value) / -127.f * 2.f + 1.f;
    break;
  case kCM_Sustain:
    mSustain = value > 63;
    break;
  // Only a channel that plays one note at a time slides from one to the next.
  case kCM_Portamento:
    mPortamento = mMono && value > 63;
    break;
  case kCM_PortamentoControl:
    mPortamentoControl = mMono && value > 63;
    break;
  case kCM_ResetControllers:
    Reset();
    break;
  case kCM_MonoMode:
    mMono = true;
    break;
  case kCM_PolyMode:
    mMono = false;
    break;
  default:
    break;
  }
}
