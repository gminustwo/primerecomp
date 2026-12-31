// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrToneSelectorMIDI.hpp"

SLdrToneSelectorMIDI::SLdrToneSelectorMIDI()
: x8_(0)
, xc_(0)
, mAudioSamplerPositionSource(ELdrAudioSamplerPositionSource(0))
, x14_(-1.0f) {}

SLdrToneSelectorMIDI::~SLdrToneSelectorMIDI() {}

void SLdrToneSelectorMIDI::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrToneSelectorMIDI::Load(SLdrToneSelectorMIDI& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa393c8ad:
      to.x8_ = in.ReadUint32();
      break;
    case 0xbe37b750:
      to.xc_ = in.ReadUint32();
      break;
    case 0x4fa20624:
      to.mAudioSamplerPositionSource = LdrToEnum_AudioSamplerPositionSource(in);
      break;
    case 0xee767385:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrToneSelectorMIDI::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrToneSelectorMIDI::DeepCopyTo(const SLdrToneSelectorMIDI& from, SLdrToneSelectorMIDI& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.mAudioSamplerPositionSource = from.mAudioSamplerPositionSource;
  to.x14_ = from.x14_;
}

SLdrToneSelectorMIDI SLdrToneSelectorMIDI::MakeCopy(const SLdrToneSelectorMIDI& from) {
  SLdrToneSelectorMIDI copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrToneSelectorMIDI);
