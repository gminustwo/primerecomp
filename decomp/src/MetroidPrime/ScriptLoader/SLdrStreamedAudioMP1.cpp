// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrStreamedAudioMP1.hpp"

SLdrStreamedAudioMP1::SLdrStreamedAudioMP1()
: mFileName(rstl::string_l(""))
, mFadeIn(0.25f)
, mFadeOut(0.25f)
, mVolume(127)
, x2c_(0)
, mNoStopOnDeactivate(false)
, mMusic(true)
, x32_(false) {}

SLdrStreamedAudioMP1::~SLdrStreamedAudioMP1() {}

void SLdrStreamedAudioMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrStreamedAudioMP1::Load(SLdrStreamedAudioMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0974b594:
      to.mFileName = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x5c11a4ae:
      to.mFadeIn = in.ReadReal32();
      break;
    case 0xc2a5da2a:
      to.mFadeOut = in.ReadReal32();
      break;
    case 0x7438d648:
      to.mVolume = in.ReadInt32();
      break;
    case 0x7b263cf6:
      to.x2c_ = in.ReadInt32();
      break;
    case 0x1efd488e:
      to.mNoStopOnDeactivate = in.ReadBool();
      break;
    case 0x88bffbee:
      to.mMusic = in.ReadBool();
      break;
    case 0x2b8db09a:
      to.x32_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrStreamedAudioMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrStreamedAudioMP1::DeepCopyTo(const SLdrStreamedAudioMP1& from, SLdrStreamedAudioMP1& to) {
  NScriptLoader::DeepCopy(from.mFileName, to.mFileName);
  to.mFadeIn = from.mFadeIn;
  to.mFadeOut = from.mFadeOut;
  to.mVolume = from.mVolume;
  to.x2c_ = from.x2c_;
  to.mNoStopOnDeactivate = from.mNoStopOnDeactivate;
  to.mMusic = from.mMusic;
  to.x32_ = from.x32_;
}

SLdrStreamedAudioMP1 SLdrStreamedAudioMP1::MakeCopy(const SLdrStreamedAudioMP1& from) {
  SLdrStreamedAudioMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrStreamedAudioMP1);
