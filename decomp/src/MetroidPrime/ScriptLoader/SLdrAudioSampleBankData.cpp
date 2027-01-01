// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioSampleBankData.hpp"

SLdrAudioSampleBankData::SLdrAudioSampleBankData()
: x0_(CObjectId::Invalid())
, x10_(0) {}

SLdrAudioSampleBankData::~SLdrAudioSampleBankData() {}

void SLdrAudioSampleBankData::Load(SLdrAudioSampleBankData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46616f2b:
      to.x0_ = CObjectId(in);
      break;
    case 0x537f0708:
      to.x10_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioSampleBankData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioSampleBankData::DeepCopyTo(const SLdrAudioSampleBankData& from, SLdrAudioSampleBankData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
}

SLdrAudioSampleBankData SLdrAudioSampleBankData::MakeCopy(const SLdrAudioSampleBankData& from) {
  SLdrAudioSampleBankData copy;
  DeepCopyTo(from, copy);
  return copy;
}
