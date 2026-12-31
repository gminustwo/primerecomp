// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioSampler.hpp"

SLdrAudioSampler::SLdrAudioSampler()
: mAudioSamplerPositionSource(ELdrAudioSamplerPositionSource(0))
, x34_(0)
, x38_(-1)
, x3c_(-1)
, x40_(-1)
, x44_(2.0f)
, x48_(0)
, x4c_(false)
, x4d_(false) {}

SLdrAudioSampler::~SLdrAudioSampler() {}

void SLdrAudioSampler::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioSampler::Load(SLdrAudioSampler& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x10f80119:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x813442ed:
      to.mAudioSamplerPositionSource = LdrToEnum_AudioSamplerPositionSource(in);
      break;
    case 0x02f861dd:
      to.x34_ = in.ReadUint32();
      break;
    case 0xc3e7a209:
      to.x38_ = in.ReadInt32();
      break;
    case 0x33763246:
      to.x3c_ = in.ReadInt32();
      break;
    case 0x60b62a62:
      to.x40_ = in.ReadInt32();
      break;
    case 0xe179bb1f:
      to.x44_ = in.ReadReal32();
      break;
    case 0x18e5c5a2:
      to.x48_ = in.ReadUint32();
      break;
    case 0xce4946fb:
      to.x4c_ = in.ReadBool();
      break;
    case 0x6e3d6706:
      to.x4d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioSampler::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x10f80119:
      NScriptLoader::AddListSize< SLdrAudioSampleBankData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioSampler::DeepCopyTo(const SLdrAudioSampler& from, SLdrAudioSampler& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.mAudioSamplerPositionSource = from.mAudioSamplerPositionSource;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x4d_ = from.x4d_;
}

SLdrAudioSampler SLdrAudioSampler::MakeCopy(const SLdrAudioSampler& from) {
  SLdrAudioSampler copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioSampler);
