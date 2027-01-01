// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioSampleBank.hpp"

SLdrAudioSampleBank::SLdrAudioSampleBank()
: x8_(CObjectId::Invalid())
, x18_(0) {}

SLdrAudioSampleBank::~SLdrAudioSampleBank() {}

void SLdrAudioSampleBank::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioSampleBank::Load(SLdrAudioSampleBank& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6b7be92a:
      to.x8_ = CObjectId(in);
      break;
    case 0x802a754e:
      to.x18_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioSampleBank::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioSampleBank::DeepCopyTo(const SLdrAudioSampleBank& from, SLdrAudioSampleBank& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
}

SLdrAudioSampleBank SLdrAudioSampleBank::MakeCopy(const SLdrAudioSampleBank& from) {
  SLdrAudioSampleBank copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioSampleBank);
